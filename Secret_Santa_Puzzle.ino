#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);


const int BACKLIGHT_PIN = 6;  // Goes to the NPN Base (through the 1 kΩ resistor)
const int BUTTON_PIN = 7;     // Goes to the push button


const int push = 8;           // The pin used for the button press of the joystick
const int x_dir = A0;         // Pin for x_direction of joystick
const int y_dir = A1;         // Pin for y_direction of joystick

//Initializing our serial monitor variables
// Basically making it so that we have a starting position for our x and y position and button press variables, allowing us to effectively track via serial monitor how the program is progessing.
int push_state = 0;           
int x_pos = 0;
int y_pos = 0;

int cursor_index = 0;

char lcd_string = "A";

bool screenOn = false;        // Set screen on to false, so that we can monitor when the screen is on or off
int lastReading = HIGH;       // We set our last reading to high, so that when we read it during our screenon function, the function can determine whether the screen is on depending on if it meets the criteria 
int buttonState = HIGH;       // 

unsigned long lastDebounceTime = 0;   // Debounce just means we are 
const unsigned long debounceDelay = 50;
bool showingWelcome = false;
unsigned long welcomeStart = 0;
const unsigned long welcomeDuration = 2000;


void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.noDisplay();
  
  pinMode(BACKLIGHT_PIN, OUTPUT);     // Sends HIGH/LOW to turn the transistor on/off
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // Reads HIGH when unpressed, LOW when pressed

  //pinMode(X_Dir,INPUT);
  //pinMode(Y_Dir,INPUT);
  
  digitalWrite(BACKLIGHT_PIN, LOW);   // Start with the backlight turned off

}


/// MAIN LOOP ///
void loop() {
  // put your main code here, to run repeatedly:
  ScreenOn(BUTTON_PIN);
  // Lets make it so the welcome function doesn't change until there is a joystick input
  // I believe this will likely require an if statement
  Use_Controller(x_dir, y_dir);
}



// SETUP FUNCTIONS //
void ScreenOn(const int BUTTON){
  int reading = digitalRead(BUTTON);
  if (reading != lastReading) {
    lastDebounceTime = millis();  // Reset timer if the button bounces
}
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == LOW) {   // Trigger only on the press (HIGH -> LOW)
        screenOn = !screenOn;
        digitalWrite(BACKLIGHT_PIN, screenOn ? HIGH : LOW);
        if (screenOn) {
          lcd.display();
          lcd.clear();
          lcd.print("Hello User");
          showingWelcome = true;
          welcomeStart = millis();
          
      }   else {
          showingWelcome = false;
          lcd.noDisplay();
      }
    }
  }
}

  lastReading = reading;
}


void Use_Controller (const int pin_x, const int pin_y){
  
  push_state = digitalRead(push);
  x_pos = analogRead(pin_x);
  y_pos = analogRead(pin_y);
  
  // track joystick inputs and place them into the serial monitor
  joy_monitor(pin_x, pin_y);

  if(x_pos <= 300 && cursor_index > 0){
    
    cursor_index = cursor_index - 1;
    lcd.setCursor(cursor_index, 0);
    delay(100);
    }  
  if(x_pos >= 700 && cursor_index < 16){
    
    cursor_index = 1 + cursor_index;
    lcd.setCursor(cursor_index, 0);
    delay(100);
    
    }
  if(push_state == 0){
    
    lcd.clear();
    cursor_index = 0;
    
    }
  while (y_pos > 800){
    
    lcd_string = lcd_string - 1;
    lcd.print(lcd_string);
    lcd.setCursor(cursor_index, 0);
    delay(500);
      if (analogRead(pin_y) < 800){
        break;
        
        }
  }
  return x_pos, y_pos;
}  

void joy_monitor(const int conx, const int cony){
  Serial.print("Switch: ");
  Serial.print(push_state);
  Serial.print('\n');
  
  Serial.print("X-axis:  ");
  Serial.print(x_pos);
  Serial.print('\n');

  Serial.print("Y-axis: ");
  Serial.print(y_pos);
  Serial.print("\n\n");
}

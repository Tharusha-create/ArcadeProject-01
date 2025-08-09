
#include <EEPROM.h>

#include <Arduino.h>
#include <TM1637Display.h>

#define CLK 34
#define DIO 35

TM1637Display display(CLK, DIO);

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // (I2C address, columns, rows)

#define sim800 Serial1   
 
String _buffer;
String number = "+94770246978"; //-> change with your number

//| sim800 Pin | Arduino Mega Pin                |
//| ---------- | ------------------------------- |
//| TX         | 19 (RX1)                        |
//| RX         | 18 (TX1) → via voltage divider  |
//| GND        | GND                             |
//| VCC        | 5V (external 5V 2A recommfinished) |

const int Xlim        = 38;    // after X come to the place
const int Ylim        = 39;    // after X & Y come to the place  
const int ButtonPin   = 40;                    
const int permissionB = 41;      
const int ButtonE     = 42;
const int uncountB    = 43;
const int uncountE    = 44;
const int testIn1       = 48;
const int testIn2       = 46;
const int testOut      = 49;

const int signl   = 50 ;  
const int reverse = 32 ;                                       
const int left    = 31; 
const int drag    = 37;
const int down    = 28;
const int up      = 29;
const int arm     = 27;                       
const int relay   = 36;                                                                            

int ButtonNew;
int XlimState = 0;
int YlimState = 0;
int permissionBval = 0;
int ld = 20;
int total_amount=0;
int un_count=0;
int start = 0;
int SMS = 0;
int total_amountPrevious=0;
int hold=0;

boolean buttonOut = true;
boolean State = true;
boolean armSg = true;
boolean endloop = true;
boolean buttonS = false;
boolean permissionBb = false;
boolean test = false;



unsigned long currentMillis2 ;
unsigned long previousMillis ;
//------------------------------------------------------------------------ [Count and arm up]

boolean dragB = false;
int dragval = 0;

int buttonStatePrevious = HIGH;                      // previousstate of the switch

unsigned long minButtonLongPressDuration = 5000;    // Time we wait before we see the press as a long press
unsigned long buttonLongPressMillis;                // Time in ms when we the button was pressed
bool buttonStateLongPress = false;                  // True if it is a long press

const int intervalButton = 50;                      // Time between two readings of the button state
unsigned long previousButtonMillis;                 // Timestamp of the latest reading

unsigned long buttonPressDuration;                  // Time the button is pressed in ms
unsigned long currentMillis;



//------------------------------------------------------------------------------- [drag secret and permission]

  // switch pin - permissionB
int buttonStatePrevious2 = LOW;                      // previousstate of the switch

unsigned long minButtonLongPressDuration2 = 3000;    // Time we wait before we see the press as a long press
unsigned long buttonLongPressMillis2;                // Time in ms when we the button was pressed
bool buttonStateLongPress2 = false;                  // True if it is a long press

const int intervalButton2 = 50;                      // Time between two readings of the button state
unsigned long previousButtonMillis2;                 // Timestamp of the latest reading

unsigned long buttonPressDuration2;                  // Time the button is pressed in ms



//------------------------------------------------------------------------------- [Eeprom clear / Count = 0]

int buttonStatePrevious3 = LOW;                      // previousstate of the switch

unsigned long minButtonLongPressDuration3 = 2000;    // Time we wait before we see the press as a long press
unsigned long buttonLongPressMillis3;                // Time in ms when we the button was pressed
bool buttonStateLongPress3 = false;                  // True if it is a long press

const int intervalButton3 = 50;                      // Time between two readings of the button state
unsigned long previousButtonMillis3;                 // Timestamp of the latest reading

unsigned long buttonPressDuration3;                  // Time the button is pressed in ms



//------------------------------------------------------------------------------- [UN COUNT]

int buttonStatePrevious4 = LOW;                      // previousstate of the switch

unsigned long minButtonLongPressDuration4 = 1500;    // Time we wait before we see the press as a long press
unsigned long buttonLongPressMillis4;                // Time in ms when we the button was pressed
bool buttonStateLongPress4 = false;                  // True if it is a long press

const int intervalButton4 = 50;                      // Time between two readings of the button state
unsigned long previousButtonMillis4;                 // Timestamp of the latest reading

unsigned long buttonPressDuration4;                  // Time the button is pressed in ms


//------------------------------------------------------------------------------- [UN COUNT SHOW]

int buttonStatePrevious4S = LOW;                      // previousstate of the switch

unsigned long minButtonLongPressDuration4S = 8000;    // Time we wait before we see the press as a long press
unsigned long buttonLongPressMillis4S;                // Time in ms when we the button was pressed
bool buttonStateLongPress4S = false;                  // True if it is a long press

const int intervalButton4S = 50;                      // Time between two readings of the button state
unsigned long previousButtonMillis4S;                 // Timestamp of the latest reading

unsigned long buttonPressDuration4S;                  // Time the button is pressed in ms

 //------------------------------------------------------------------------------- [UN COUNT]

int buttonStatePrevious5 = LOW;                      // previousstate of the switch

unsigned long minButtonLongPressDuration5 = 3000;    // Time we wait before we see the press as a long press
unsigned long buttonLongPressMillis5;                // Time in ms when we the button was pressed
bool buttonStateLongPress5 = false;                  // True if it is a long press

const int intervalButton5 = 50;                      // Time between two readings of the button state
unsigned long previousButtonMillis5;                 // Timestamp of the latest reading

unsigned long buttonPressDuration5;                  // Time the button is pressed in ms


 
uint8_t data[] = { 0x0, 0x0, 0x0, 0x0 };
  

  
void setup() {

  sim800.begin(9600);
  
  digitalWrite(relay,LOW);  
  digitalWrite (arm, HIGH);     
  start = 0;
  SMS = 0;
  
  Wire.begin(); 
  lcd.begin(16, 4);
  lcd.backlight(); 
    
  lcd.clear(); // Clear display
  lcd.setCursor(4, 0);
  lcd.print("WELCOME!");
  
  Serial.begin(9600);  
  Serial.println("starting...setup...");
  Serial.println("GSM Module Ready");
  
  display.setBrightness(0x0f);
  uint8_t data[] = { 0x0, 0x0, 0x0, 0x0 };
  display.setSegments(data);

  EEPROM.get(0, total_amount);
  EEPROM.get(1, un_count);
  EEPROM.get(2, total_amountPrevious);
   
  pinMode (signl,OUTPUT);  
  pinMode (down,OUTPUT);                   
  pinMode (up,OUTPUT);
  pinMode (arm,OUTPUT);   
  pinMode (reverse,OUTPUT);
  pinMode (relay,OUTPUT);
  pinMode (left,OUTPUT);     
  pinMode (drag,OUTPUT);             
           

  pinMode (ButtonPin, INPUT);  
  pinMode (Xlim, INPUT);
  pinMode (Ylim, INPUT); 
  pinMode (permissionB, INPUT);
  pinMode (ButtonE,INPUT);  
  pinMode (uncountB,INPUT); 
  pinMode (uncountE,INPUT); 
  pinMode (testIn1,INPUT); 
  pinMode (testIn2,INPUT); 
  pinMode (testOut,INPUT); 

  int hold=0;

}

void waitForOK() {
  unsigned long start = millis();
  while (millis() - start < 5000) { // 5s timeout
    if (sim800.find("OK")) break;
  }
}

void waitForPrompt() {
  unsigned long start = millis();
  while (millis() - start < 5000) {
    if (sim800.find(">")) break;
  }
}

// 📨 Sfinish SMS
void  SendSMSuncount() {  
  
  sim800.println("AT+CMGF=1"); // Set SMS Text mode
  waitForOK();
  sim800.println("AT+CMGS=\"" + number + "\"\r"); // Replace with your number
  waitForPrompt();
  
  sim800.println("WARNING!!! uncounted activity detected "); // Message body
  sim800.write((char)26); // Ctrl+Z (finish of message)
  waitForOK();
  
  Serial.println("SMS Sent.");
}


// 📨 Sfinish SMS
void  SendSMScount() {  
  
  sim800.println("AT+CMGF=1"); // Set SMS Text mode
  waitForOK();
  sim800.println("AT+CMGS=\"" + number + "\"\r"); // Replace with your number
  waitForPrompt();
  
  sim800.print("The number of times players played increased by 25. The new total is "); // Message body
  sim800.print(total_amount); // Message body
  sim800.write((char)26); // Ctrl+Z (finish of message)
  waitForOK();
  
  Serial.println("SMS Sent.");
}

// 📨 Sfinish SMS
void   SendSMSuncountzero() {  
  
  sim800.println("AT+CMGF=1"); // Set SMS Text mode
  waitForOK();
  sim800.println("AT+CMGS=\"" + number + "\"\r"); // Replace with your number
  waitForPrompt(); 
  
  sim800.println("Attention!!! The number of unidentified cases has been deleted . The number of such cases is "); // Message body
  sim800.println(un_count); // Message body
  sim800.write((char)26); // Ctrl+Z (finish of message)
  waitForOK();
  
  Serial.println("SMS Sent.");
}

// 📨 Sfinish SMS
void   SendSMScountzero() {  
  
  sim800.println("AT+CMGF=1"); // Set SMS Text mode
  waitForOK();
  sim800.println("AT+CMGS=\"" + number + "\"\r"); // Replace with your number
  waitForPrompt(); 
  
  sim800.println("Attention!!! The number of times played has been deleted.The number of such cases is"); // Message body
  sim800.println(total_amount); // Message body
  sim800.write((char)26); // Ctrl+Z (finish of message)
  waitForOK();
  
  Serial.println("SMS Sent.");
  }

// 📞 Make a call
//void MakeCall() {
//  sim800.println("ATD+94771234567;"); // Replace with your number
//  Serial.println("Calling...");
//}

// ☎️ Answer incoming call
//void AnswerCall() {
//  sim800.println("ATA"); // Answer call
//  Serial.println("Call Answered.");
//}

// ❌ Hang up call
//void CutCall() {
// sim800.println("ATH"); // Hang up
//  Serial.println("Call finished.");
//}


void readButtonState() {
  


  // If the difference in time between the previous reading is larger than intervalButton
  if(currentMillis - previousButtonMillis > intervalButton) {
    
    // Read the digital value of the button (LOW/HIGH)
    int buttonState = digitalRead(ButtonPin);    

    // If the button has been pushed AND
    // If the button wasn't pressed before AND
    // IF there was not already a measurement running to determine how long the button has been pressed
    if (buttonState == HIGH && buttonStatePrevious == LOW && !buttonStateLongPress) {
      buttonLongPressMillis = currentMillis;
      buttonStatePrevious = HIGH;
       Serial.println("                        Button pressed1");
    }

    // Calculate how long the button has been pressed
    buttonPressDuration = currentMillis - buttonLongPressMillis;

    // If the button is pressed AND
    // If there is no measurement running to determine how long the button is pressed AND
    // If the time the button has been pressed is larger or equal to the time needed for a long press
    if (buttonState == HIGH && !buttonStateLongPress && buttonPressDuration >= minButtonLongPressDuration) {
      buttonStateLongPress = true;
lcd.clear(); // Clear display
lcd.setCursor(0, 0);
lcd.print("  Total Amount");
lcd.setCursor(6, 1);
lcd.print(total_amount);

  delay(3000);
  
lcd.clear(); // Clear display
lcd.setCursor(4, 0);
lcd.print("WELCOME!");



      Serial.println("                       Button long pressed1");

    }
      
    // If the button is released AND
    // If the button was pressed before
    if (buttonState == LOW && buttonStatePrevious == HIGH) {
      buttonStatePrevious = LOW;
      buttonStateLongPress = false;
      Serial.println("                       Button released1");

      // If there is no measurement running to determine how long the button was pressed AND
      // If the time the button has been pressed is smaller than the minimal time needed for a long press
      // Note: The video shows:
      //       if (!buttonStateLongPress && buttonPressDuration < minButtonLongPressDuration) {
      //       since buttonStateLongPress is set to FALSE on line 75, !buttonStateLongPress is always TRUE
      //       and can be removed.
//      if (buttonPressDuration < minButtonLongPressDuration) {
//        Serial.println("Button pressed shortly");
//      }
    }
    
    // store the current timestamp in previousButtonMillis
    previousButtonMillis = currentMillis;

  }

}

// Function for reading the button state
void readButtonState2() {


  // If the difference in time between the previous reading is larger than intervalButton
  if(currentMillis - previousButtonMillis2 > intervalButton2) {
    
    // Read the digital value of the button (LOW/HIGH)
    int buttonState2 = digitalRead(permissionB);    

    // If the button has been pushed AND
    // If the button wasn't pressed before AND
    // IF there was not already a measurement running to determine how long the button has been pressed
    if (buttonState2 == HIGH && buttonStatePrevious2 == LOW && !buttonStateLongPress2) {
      buttonLongPressMillis2 = currentMillis;
      buttonStatePrevious2 = HIGH;
      Serial.println("                           Button pressed2");
    }

    // Calculate how long the button has been pressed
    buttonPressDuration2 = currentMillis - buttonLongPressMillis2;

    // If the button is pressed AND
    // If there is no measurement running to determine how long the button is pressed AND
    // If the time the button has been pressed is larger or equal to the time needed for a long press
    if (buttonState2 == HIGH && !buttonStateLongPress2 && buttonPressDuration2 >= minButtonLongPressDuration2) {
      buttonStateLongPress2 = true;
      dragB = true;
      Serial.println("                                    Button long pressed2");
    }
      
    // If the button is released AND
    // If the button was pressed before
    if (buttonState2 == LOW && buttonStatePrevious2 == HIGH) {
      buttonStatePrevious2 = LOW;
      buttonStateLongPress2 = false;
      Serial.println("                                   Button released2");

      // If there is no measurement running to determine how long the button was pressed AND
      // If the time the button has been pressed is smaller than the minimal time needed for a long press
      // Note: The video shows:
      //       if (!buttonStateLongPress && buttonPressDuration < minButtonLongPressDuration) {
      //       since buttonStateLongPress is set to FALSE on line 75, !buttonStateLongPress is always TRUE
      //       and can be removed.
//      if (buttonPressDuration < minButtonLongPressDuration) {
//        Serial.println("Button pressed shortly");
//      }
    }
    
    // store the current timestamp in previousButtonMillis
    previousButtonMillis2 = currentMillis;

  }

}

void readButtonState3() {


  // If the difference in time between the previous reading is larger than intervalButton
  if(currentMillis - previousButtonMillis3 > intervalButton3) {
    
    // Read the digital value of the button (LOW/HIGH)
    int buttonState3 = digitalRead(ButtonE);    

    // If the button has been pushed AND
    // If the button wasn't pressed before AND
    // IF there was not already a measurement running to determine how long the button has been pressed
    if (buttonState3 == HIGH && buttonStatePrevious3 == LOW && !buttonStateLongPress3) {
      buttonLongPressMillis3 = currentMillis;
      buttonStatePrevious3 = HIGH;
      Serial.println("                                  Button pressed3");
    }

    // Calculate how long the button has been pressed
    buttonPressDuration3 = currentMillis - buttonLongPressMillis3;

    // If the button is pressed AND
    // If there is no measurement running to determine how long the button is pressed AND
    // If the time the button has been pressed is larger or equal to the time needed for a long press
    if (buttonState3 == HIGH && !buttonStateLongPress3 && buttonPressDuration3 >= minButtonLongPressDuration3) {
      buttonStateLongPress3 = true;
      
  SendSMScountzero();
lcd.clear(); // Clear display    
lcd.setCursor(0, 1);
lcd.print("COUNT");
lcd.setCursor(9, 1);
lcd.print(total_amount);
delay (3000);
lcd.clear(); // Clear display
      total_amountPrevious = 0;
      total_amount = 0;
      EEPROM.put(0, 0);
      EEPROM.put(2, 0);
lcd.setCursor(0, 1);
lcd.print("Deleting..."); 
delay (1500);    
lcd.clear(); // Clear display
lcd.setCursor(0, 1);
lcd.print("Deleted");
delay (2000);    
lcd.clear(); // Clear display
lcd.setCursor(0, 1);
lcd.print("COUNT");
lcd.setCursor(9, 1);
lcd.print(total_amount);
delay (3000);
lcd.clear(); // Clear display
lcd.setCursor(4,0);
lcd.print("WELCOME!");
   


    
      Serial.print("                                  Button long press3     ");
      Serial.println("Eeprom cleard ");

 
    }
      
    // If the button is released AND
    // If the button was pressed before
    if (buttonState3 == LOW && buttonStatePrevious3 == HIGH) {
      buttonStatePrevious3 = LOW;
      buttonStateLongPress3 = false;
      Serial.println("                                     Button released3");

      // If there is no measurement running to determine how long the button was pressed AND
      // If the time the button has been pressed is smaller than the minimal time needed for a long press
      // Note: The video shows:
      //       if (!buttonStateLongPress && buttonPressDuration < minButtonLongPressDuration) {
      //       since buttonStateLongPress is set to FALSE on line 75, !buttonStateLongPress is always TRUE
      //       and can be removed.
//      if (buttonPressDuration < minButtonLongPressDuration) {
//        Serial.println("Button pressed shortly");
//      }
    }
    
    // store the current timestamp in previousButtonMillis
    previousButtonMillis3 = currentMillis;

  }

}

// Function for UN COUNT
void readButtonState4() {

  // If the difference in time between the previous reading is larger than intervalButton
  if(currentMillis - previousButtonMillis4 > intervalButton4) {
    
    // Read the digital value of the button (LOW/HIGH)
    int buttonState4 = digitalRead(uncountB);    

    // If the button has been pushed AND
    // If the button wasn't pressed before AND
    // IF there was not already a measurement running to determine how long the button has been pressed
    if (buttonState4 == HIGH && buttonStatePrevious4 == LOW && !buttonStateLongPress4) {
      buttonLongPressMillis4 = currentMillis;
      buttonStatePrevious4 = HIGH;
                

      Serial.print("                      Button pressed4 ");
     
    }

    // Calculate how long the button has been pressed
    buttonPressDuration4 = currentMillis - buttonLongPressMillis4;

    // If the button is pressed AND
    // If there is no measurement running to determine how long the button is pressed AND
    // If the time the button has been pressed is larger or equal to the time needed for a long press
    if (buttonState4 == HIGH && !buttonStateLongPress4 && buttonPressDuration4 >= minButtonLongPressDuration4) {
      buttonStateLongPress4 = true;
      
       SendSMSuncount();      
      un_count++ ;                                                  
      EEPROM.put(1, un_count);            
      Serial.println("                          Button long pressed4");
          
lcd.clear(); // Clear display
lcd.setCursor(0, 1);
lcd.print("Un Counted");
delay (2000); 
lcd.clear(); // Clear display
lcd.setCursor(4,0);
lcd.print("WELCOME!");   
    }
      
    // If the button is released AND
    // If the button was pressed before
    if (buttonState4 == LOW && buttonStatePrevious4 == HIGH) {
      buttonStatePrevious4 = LOW;
      buttonStateLongPress4 = false;
      Serial.println("                                 Button released4");

      // If there is no measurement running to determine how long the button was pressed AND
      // If the time the button has been pressed is smaller than the minimal time needed for a long press
      // Note: The video shows:
      //       if (!buttonStateLongPress && buttonPressDuration < minButtonLongPressDuration) {
      //       since buttonStateLongPress is set to FALSE on line 75, !buttonStateLongPress is always TRUE
      //       and can be removed.
//      if (buttonPressDuration < minButtonLongPressDuration) {
//        Serial.println("Button pressed shortly");
//      }
    }
    
    // store the current timestamp in previousButtonMillis
    previousButtonMillis4 = currentMillis;

  }

}

// Function for UN COUNT
void readButtonState4S() {

  // If the difference in time between the previous reading is larger than intervalButton
  if(currentMillis - previousButtonMillis4S > intervalButton4S) {
    
    // Read the digital value of the button (LOW/HIGH)
    int buttonState4S = digitalRead(uncountB);    

    // If the button has been pushed AND
    // If the button wasn't pressed before AND
    // IF there was not already a measurement running to determine how long the button has been pressed
    if (buttonState4S == HIGH && buttonStatePrevious4S == LOW && !buttonStateLongPress4S) {
      buttonLongPressMillis4S = currentMillis;
      buttonStatePrevious4S = HIGH;
                
     
      
      Serial.println("                          Button pressed4S");
     
    }

    // Calculate how long the button has been pressed
    buttonPressDuration4S = currentMillis - buttonLongPressMillis4S;

    // If the button is pressed AND
    // If there is no measurement running to determine how long the button is pressed AND
    // If the time the button has been pressed is larger or equal to the time needed for a long press
    if (buttonState4S == HIGH && !buttonStateLongPress4S && buttonPressDuration4S >= minButtonLongPressDuration4S) {
      buttonStateLongPress4S = true;
      
  un_count--;    
lcd.clear(); // Clear display
lcd.setCursor(0, 0);
lcd.print("Un Counted Value");
lcd.setCursor(7, 1);
lcd.print(un_count);

  delay(3000);
  
lcd.clear(); // Clear display
lcd.setCursor(4, 0);
lcd.print("WELCOME!");
      
      Serial.println("                          Button long pressed4S");
    }
      
    // If the button is released AND
    // If the button was pressed before
    if (buttonState4S == LOW && buttonStatePrevious4S == HIGH) {
      buttonStatePrevious4S = LOW;
      buttonStateLongPress4S = false;
      Serial.println("Button released4S");

      // If there is no measurement running to determine how long the button was pressed AND
      // If the time the button has been pressed is smaller than the minimal time needed for a long press
      // Note: The video shows:
      //       if (!buttonStateLongPress && buttonPressDuration < minButtonLongPressDuration) {
      //       since buttonStateLongPress is set to FALSE on line 75, !buttonStateLongPress is always TRUE
      //       and can be removed.
//      if (buttonPressDuration < minButtonLongPressDuration) {
//        Serial.println("Button pressed shortly");
//      }
    }
    
    // store the current timestamp in previousButtonMillis
    previousButtonMillis4S = currentMillis;

  }

}


// Function for UN COUNT
void readButtonState5() {

  // If the difference in time between the previous reading is larger than intervalButton
  if(currentMillis - previousButtonMillis5 > intervalButton5) {
    
    // Read the digital value of the button (LOW/HIGH)
    int buttonState5 = digitalRead(uncountE);    

    // If the button has been pushed AND
    // If the button wasn't pressed before AND
    // IF there was not already a measurement running to determine how long the button has been pressed
    if (buttonState5 == HIGH && buttonStatePrevious5 == LOW && !buttonStateLongPress5) {
      buttonLongPressMillis5 = currentMillis;
      buttonStatePrevious5 = HIGH;
                            
      Serial.print( "                       Button pressed5");
     
    }

    // Calculate how long the button has been pressed
    buttonPressDuration5 = currentMillis - buttonLongPressMillis5;

    // If the button is pressed AND
    // If there is no measurement running to determine how long the button is pressed AND
    // If the time the button has been pressed is larger or equal to the time needed for a long press
    if (buttonState5 == HIGH && !buttonStateLongPress5 && buttonPressDuration5 >= minButtonLongPressDuration5) {
      buttonStateLongPress5 = true;
      
        SendSMSuncountzero();
      un_count=0 ;                                                  
      EEPROM.put(1, 0);    
      
lcd.clear(); // Clear display
lcd.setCursor(0, 0);
lcd.print("UN COUNT   0");


  delay(3000);
  
lcd.clear(); // Clear display
lcd.setCursor(4, 0);
lcd.print("WELCOME!");
      
      Serial.println("                              Button long pressed5");
    }
      
    // If the button is released AND
    // If the button was pressed before
    if (buttonState5 == LOW && buttonStatePrevious5 == HIGH) {
      buttonStatePrevious5 = LOW;
      buttonStateLongPress5 = false;
      Serial.println("                              Button released5");

      // If there is no measurement running to determine how long the button was pressed AND
      // If the time the button has been pressed is smaller than the minimal time needed for a long press
      // Note: The video shows:
      //       if (!buttonStateLongPress && buttonPressDuration < minButtonLongPressDuration) {
      //       since buttonStateLongPress is set to FALSE on line 75, !buttonStateLongPress is always TRUE
      //       and can be removed.
//      if (buttonPressDuration < minButtonLongPressDuration) {
//        Serial.println("Button pressed shortly");
//      }
    }
    
    // store the current timestamp in previousButtonMillis
    previousButtonMillis5 = currentMillis;

  }

}
  
void loop() {

  currentMillis = millis();    // store the current time
  readButtonState();           // read the button state (Count / arm up)time
  readButtonState3();          // read the button state (Eeprom clear)
  readButtonState4();          // read the button state (Un count)
  readButtonState4S();          // read the button state (Un count)
  readButtonState5();          // read the button state (Un count = 0)  
  
  if ((total_amount - total_amountPrevious) == 25){
   lcd.clear(); // Clear display
   lcd.setCursor(3, 0);
   lcd.print("wait please"); 
   
      SendSMScount(); 
     total_amountPrevious = total_amount;
     EEPROM.put(2, total_amountPrevious);
     Serial.println(" SMS sfinishing... "); 
    
   lcd.clear(); // Clear display
   lcd.setCursor(4, 0);
   lcd.print("WELCOME!");
    }

   if (dragB == true){
    digitalWrite (drag ,LOW);    
    Serial.println("drag mode on ");   //DRAG MODE ON  - only for controll the power of arm        
} 
 
   if (hold == 10){
    Serial.println("hold = 0 ");       
    hold = 0;
 }  

  
if (dragval == 10){
  dragB = true;  
  digitalWrite (drag ,LOW);
  Serial.println("drag mode on ");     //DRAG MODE ON  - only for controll the power of arm  
  dragval = 0;
  }  

if (buttonOut == false){ 
     buttonpressed();  
  }

if (total_amount == EEPROM.length()) {
     Serial.println("EEPROM is full  - Clearing EEPROM value.");
     total_amount = 0;
     EEPROM.put(0, 0);
     Serial.print ("EEPROM Cleared.");

}
if (un_count == EEPROM.length()) {
     Serial.println("EEPROM is full  - Clearing EEPROM value.");
     un_count = 0;
     EEPROM.put(1, 0);
     Serial.print ("EEPROM Cleared.");

}
if (total_amountPrevious == EEPROM.length()) {
     Serial.println("EEPROM is full - Clearing EEPROM value.");
     total_amountPrevious = 0;
     EEPROM.put(2, 0);
     Serial.print ("EEPROM Cleared.");

}

int testIn1val;
int testIn2val;

testIn1val = digitalRead (testIn1);
testIn2val = digitalRead (testIn2);

if (testIn1val == HIGH){                    // test mode 
  if (testIn2val == HIGH){ 
            
       test = true;
       
   lcd.clear(); // Clear display
   lcd.setCursor(4, 0);
   lcd.print("Test mode");
   lcd.setCursor(3, 1);
   lcd.print("activated!");
   
       while (test == true){
        
            int testOutval;
            testOutval = digitalRead (testOut);
            
            Serial.println (" test mode activated ! ");
            digitalWrite(relay,HIGH);
            
            if (testOutval == HIGH){
              
                test = false;
                digitalWrite(relay,LOW);     
                Serial.println (" test mode deactivated ! "); 
                
                   lcd.clear(); 
                   lcd.setCursor(4, 0);
                   lcd.print("Test mode");
                   lcd.setCursor(1, 1);
                   lcd.print("deactivated!");
                   delay(1000);
                   
                   lcd.clear(); // Clear display
                   lcd.setCursor(4, 0);
                   lcd.print("WELCOME!");
               } 
         
    
      }
   }
}

  
permissionBval = digitalRead (permissionB);
Serial.print (permissionBval);

if (permissionBval==HIGH){
  permissionBb = true;          Serial.print ("  permissionBb = true");
  ld=0;                         Serial.print ("  ld=0");
}
  
if (ld < 10){
  
  ld++;

if (permissionBb == true){
  
   // digitalWrite (drag ,HIGH);      //NORMAL
     
    
  currentMillis = millis();    // store the current time
  readButtonState2();           // read the button state (Drag secret/ permission)

  
   if (start == 0){
     total_amount--;      
     Serial.println(" starting... |trial "); 
     start++;
    }

     dragval++;  
     total_amount++;
     hold++;
    EEPROM.put(0, total_amount);
      

  permissionBb = false;      Serial.println(" permissionBb = false"); 
  fifteenSeconds();          Serial.println("fifteenSeconds()"); 

  }
 }

 else {
  permissionBb = false ;  
  Serial.print(" permissionBb = false");
  digitalWrite(relay,LOW);
  ld = 20;                    Serial.print(" ld == 20   "); 
 Serial.println( total_amount );
  
  }

}


void fifteenSeconds() {
   
   lcd.clear();
   int buttonOut ;
   int signalInVal ;

  float i = 31.0;  // 31 seconds countdown
  unsigned long lastUpdate = millis();
  unsigned long lastUpdate1 = millis();
  
  digitalWrite (arm, HIGH);      Serial.println("arm, HIGH");
  
   while (i>0.5){
    
       if (dragB == true){
         digitalWrite (drag ,LOW); 
         } 
          
    digitalWrite(relay,HIGH);         // read the button state   Serial.print("relay,HIGH  i ");
      ButtonNew = digitalRead (ButtonPin);

  currentMillis = millis();    // store the current time
  readButtonState2();  
  
  if (ButtonNew == HIGH){
   

   lcd.clear(); // Clear display
   lcd.setCursor(4, 0);
   lcd.print("WELCOME!");

   buttonOut = false ; 
   digitalWrite(relay,LOW);
   Serial.println("fifteenSeconds_finish");
   digitalWrite (arm, HIGH); 

   buttonpressed();  
  
   break;  
  
  }

if (i<1){
  
   lcd.clear(); // Clear display
   lcd.setCursor(4, 0);
   lcd.print("TIME OUT!"); 

  buttonOut = false ; 
   digitalWrite(relay,LOW);
   Serial.println("fifteenSeconds_TIME OUT");
   digitalWrite (arm, HIGH); 


   buttonpressed();  
   
   break;
  } 


    if (millis() - lastUpdate >= 10) {
      lastUpdate = millis();
      i -= 0.01;  // ~2.6 per second decrement (per 10ms)
      Serial.println(i );
    }

    if (millis() - lastUpdate1 >= 1000) {    
        lastUpdate1 = millis();

  if (i<10){
  

   lcd.setCursor(6, 1);
   lcd.print(i); //or lcd.print(i);
   lcd.setCursor(7, 1);
   lcd.print("  "); //or lcd.print(i); 
   lcd.setCursor(0, 0);
   lcd.print("TIME:-"); //or lcd.print(i);
   lcd.setCursor(9, 1);
   lcd.print("seconds"); //or lcd.print(i);      //10s ta adu
 
     } 

if (i>10){
  

   lcd.setCursor(6, 1);
   lcd.print(i); 
   lcd.setCursor(8, 1); 
   lcd.print(" "); //or lcd.print(i); 
   lcd.setCursor(0, 0);
   lcd.print("TIME:-"); //or lcd.print(i);
   lcd.setCursor(9, 1);                         //10s ta vadi
   lcd.print("seconds"); //or lcd.print(i);
 
     }    
    }
  }
  
}

  
 void buttonpressed() {

  display.setSegments(data);
Serial.println ("buttonpressed");
  int A=0;
  int B=0;
  int C=0;
  

     armControls();
     digitalWrite(relay,HIGH);
       
 XlimState = digitalRead(Xlim) ;
 while (XlimState == LOW){
  
     XlimState = digitalRead(Xlim) ;
    
     Serial.print("   XlimState    ");           //loop
     Serial.println(XlimState  );
     
     digitalWrite(left,HIGH);

   }  
     digitalWrite(left,LOW);           //EXIT


//-----------------------------------------------------------------------

if (hold == 1 || hold == 3 || hold == 7 ||  hold == 9) {
  digitalWrite(drag, HIGH);
  Serial.println("drag release");
}

if(dragB==true){
            digitalWrite (drag ,LOW);  
            Serial.println("CHANCE");//DRAG MODE ON    
  }
//---------------------------------------------------------------------------

  
 YlimState = digitalRead(Ylim) ;
 while (YlimState == LOW){
  
     YlimState = digitalRead(Ylim) ;
    
     Serial.print("   YlimState    ");           //loop
     Serial.println(YlimState  );
     
     digitalWrite(reverse,HIGH);

   }
     digitalWrite(reverse,LOW);         //EXIT
     endloop=false; 
     digitalWrite(arm, HIGH);          
     digitalWrite(relay,LOW); 
      dragB   = false;
      armSg   = true;
      endloop = true;  

      return;

while (A<10){


Serial.println ("finish_OF_PROGRAM");

    if (endloop == false ){
      
   digitalWrite(arm, HIGH);          
   digitalWrite(relay,LOW);  
     
      
 //  lcd.clear(); 
 //  lcd.setCursor(3, 0);
 //  lcd.print("THANK YOU!"); 
 //     delay (1500);   



   digitalWrite (drag ,HIGH);  
   Serial.println("drag release");//DRAG MODE OFF    
    
      dragB   = false;
      armSg   = true;
      endloop = true;
  //    permissionBb = false;
  //    permissionBval = digitalRead (permissionB);
     break;
     
    }
}
         
  }

    


void armControls(){


const int intervalUp = 5500;
const int intervalDown = 3000;
const int interval = 500;


 Serial.println("armControls");

          
 digitalWrite(relay,LOW);      Serial.print("relay,HIGH  i ");
 digitalWrite (drag ,LOW);     Serial.println("drag mode on");  //DRAG   - only for controll the power of arm 

if (hold == 0 || hold == 2 || hold == 4 || hold == 5 || hold == 6 || hold == 8 || hold == 10) {
  digitalWrite(drag, HIGH);
  Serial.println("drag release");//DRAG MODE OFF  
}

if(dragB==true){
            digitalWrite (drag ,LOW);  
            Serial.println("CHANCE");//DRAG MODE ON    
  }

  
  digitalWrite (arm, HIGH);    Serial.println("arm, HIGH_arm release");
  
currentMillis2 = millis();
previousMillis = millis();

 while ((currentMillis2 - previousMillis) < intervalDown ){
         currentMillis2 = millis();
          
         digitalWrite (down, HIGH);   Serial.println("Down on");         //2900

  }
  
  digitalWrite (down, LOW);    Serial.println("Down off");
  digitalWrite (arm, LOW);     Serial.println("arm, LOW_arm drag");     
  
currentMillis2 = millis();
previousMillis = millis();

  while ((currentMillis2 - previousMillis) < interval ){
         currentMillis2 = millis(); Serial.println("interval");           
  }                     

currentMillis2 = millis();
previousMillis = millis();

 while ((currentMillis2 - previousMillis) < intervalUp ){
         currentMillis2 = millis();
          
         digitalWrite (up, HIGH);     Serial.println("Up on");  
           
  }   
  
  digitalWrite (up, LOW);      Serial.println("Up off");        
 

  armSg = false ;

  }

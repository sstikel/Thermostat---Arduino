#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2); // set the LCD address to 0x27 for a 16 chars and 2 line display

// input pins
int tempPin       = A0;
int upBtnPin      = 2;
int downBtnPin    = 4;
int modeBtnPin    = 6;
int blowerBtnPin  = 7;
int menuBtnPin    = 8;

// output pins
int heatUnitPin   = 10;
int coolUnitPin   = 11;
int blowerUnitPin = 12;

// temperature vars
//  initial/default values in F
// TODO: include logic to update these when changing tempUnitSet (convert to C or K)
int tempSetMax = 90;
int tempSetMin = 50;
int tempSet = 72;
int tempUnitSet = 0; // 0 == F, 1 == C, 2 == K
char tempUnitSetArr[3] = {'F', 'C', 'K'};


// mode vars
int modeSet = 0; // 0 == off, 1 == heat, 2 == cool

// blower vars
int blowerSet = 0; // 0 == auto, 1 == circulate, 2 == on
bool blowerRunning = false;
unsigned long blowerCirculateTime = 2000; // TODO: set to 15 minutes (900000)
unsigned long blowerTimeStart = 0;

// backlight vars
int backlightSet = 0; // 0 == off, 1 == on
unsigned long backlightTimeout = 10000; // 10 seconds
unsigned long backlightTimeStart = 0;


void setup()
{
  // initialize the lcd
  lcd.init(); 

  // initialize input buttons
  pinMode(upBtnPin,     INPUT_PULLUP);
  pinMode(downBtnPin,   INPUT_PULLUP);
  pinMode(modeBtnPin,   INPUT_PULLUP);
  pinMode(blowerBtnPin, INPUT_PULLUP);
  pinMode(menuBtnPin,   INPUT_PULLUP);

  // initialize HVAC outputs
  pinMode(heatUnitPin,   OUTPUT);
  pinMode(coolUnitPin,   OUTPUT);
  pinMode(blowerUnitPin, OUTPUT);

  // debug
  Serial.begin(9600);
}

void loop()
{
  // Check Temp - Working - 4/28/26
  int tempReading = analogRead(tempPin);
  float tempCurrentCalculated = getTempInUnits(tempReading);
  
  // set lcd backlight - Working - 4/29/26
  setLCDBacklight();

  // Display temp - Woring - 4/28/26
  displayTemp(tempReading, tempCurrentCalculated);

  // Debug Display - Working - 4/29/26
  debugSerialDisplay(tempReading);
  
  // check for button input - Working (except menu btn) - 4/29/26
  checkButtonInput();

  // run blower - Working - 4/29/26
  runBlower(tempCurrentCalculated);

  // Run HVAC Unit if within range (start/stop signal) - Working (see about safe unit start/stop, relays) - 4/29/26
  runUnit(tempCurrentCalculated, blowerRunning);  
}

float getTempInUnits(int tempReading) {
  float temp;

  double tempK = log(10000.0 * ((1024.0 / tempReading - 1)));
  tempK = 1 / (0.001129148 + (0.000234125 + (0.0000000876741 * tempK * tempK )) * tempK );       //  Temp Kelvin
  
  // TODO: may want to save temp to single temp var for display depending on menu options
  // float tempC = tempK - 273.15;            // Convert Kelvin to Celcius
  // float tempF = (tempC * 9.0)/ 5.0 + 32.0; // Convert Celcius to Fahrenheit

  // 0 == F, 1 == C, 2 == K
  switch (tempUnitSet) {
    case 0:
      // (0K − 273.15) × 9/5 + 32 = -459.7°F
      temp = (((tempK - 273.15) * 9) / 5) + 32;
      break;
    case 1:
      temp = tempK - 273.15;
      break;
    case 2:
      temp = (float)tempK;
      break;
  }

  return temp;
}

void setLCDBacklight() {
  if (digitalRead(upBtnPin) == LOW || digitalRead(downBtnPin) == LOW || 
      digitalRead(modeBtnPin) == LOW || digitalRead(blowerBtnPin) == LOW || 
      digitalRead(menuBtnPin) == LOW) {
    backlightSet = 1;
    backlightTimeStart = millis();
  } else {
    // timeout
    if ((millis() - backlightTimeStart) > backlightTimeout) {
      backlightSet = 0;
    }
  }

  lcd.setBacklight(backlightSet);
}

void displayTemp(int tempReading, float tempCurrentCalculated) {

  lcd.setCursor(0, 0);
  lcd.print("Temp            ");
  lcd.setCursor(6, 0); 
  lcd.print(tempCurrentCalculated);
  lcd.setCursor(13, 0); 
  lcd.print(tempUnitSetArr[tempUnitSet]);

  lcd.setCursor(0, 1);
  lcd.print("Read            ");
  lcd.setCursor(6, 1); 
  lcd.print(tempReading);

  delay(1000);
}

// TODO: remove
// void displayTemp(int tempReading) {

//   // OLD
//   // // Display Temperature in C
//   // lcd.setCursor(0, 0);
//   // lcd.print("Temp         C  ");
//   // lcd.setCursor(6, 0); 
//   // lcd.print(tempC);

//   // // display temp in K
//   // lcd.setCursor(0, 1);
//   // lcd.print("Temp         K  ");
//   // lcd.setCursor(6, 1); 
//   // lcd.print(tempK);
  
//   // delay(500);

//   // Display Temperature in F
//   // lcd.setCursor(0, 0);
//   // lcd.print("Temp         F  ");
//   // lcd.setCursor(6, 0); 
//   // lcd.print(tempF);
//   // OLD - end


//   lcd.setCursor(0, 0);
//   lcd.print("Temp            ");
//   lcd.setCursor(6, 0); 
//   lcd.print(getTempInUnits(tempReading));
//   lcd.setCursor(13, 0); 
//   lcd.print(tempUnitSetArr[tempUnitSet]);

//   lcd.setCursor(0, 1);
//   lcd.print("Read            ");
//   lcd.setCursor(6, 1); 
//   lcd.print(tempReading);

//   delay(1000);
// }

void debugSerialDisplay(int tempReading) {
  // Serial.print("Status - ");
  // tempReading
  Serial.print("tempReading ");
  Serial.print(tempReading);
  Serial.print(", ");
  // temp - calculated
  Serial.print("temp (and unit): ");
  Serial.print(getTempInUnits(tempReading));
  Serial.print(tempUnitSetArr[tempUnitSet]);
  Serial.print(", ");
  // tempSet
  Serial.print("tempSet: ");
  Serial.print(tempSet);
  Serial.print(tempUnitSetArr[tempUnitSet]);
  Serial.print(", ");
  // mode
  Serial.print("modeSet: ");
  Serial.print(modeSet);
  Serial.print(", ");
  // blower
  Serial.print("blowerSet: ");
  Serial.print(blowerSet);
  // empty line
  Serial.println();
}

// TODO: menu btn
void checkButtonInput() {
  // NOTE: What about multiple buttons pushed together?
  // How to single one button out
  // Alternate menu?

  // check for first button press / LCD backlight on
  if (backlightSet == 1) {

    // up button
    if (digitalRead(upBtnPin) == LOW) {
      if(tempSet < tempSetMax) {
        tempSet++;
      }
      backlightTimeStart = 0;
    }

    // down button
    if (digitalRead(downBtnPin) == LOW) {
      if (tempSet > tempSetMin) {
        tempSet--;
      }
      backlightTimeStart = 0;
    }

    // mode button
      // Cycle to next mode (system: off, heat, cool)
    if (digitalRead(modeBtnPin) == LOW) {
      backlightTimeStart = 0;

      // 0 == off, 1 == heat, 2 == cool
      switch (modeSet) {
        case 0:
          modeSet = 1;
          break;
        case 1:
          modeSet = 2;
          break;
        case 2:
        default:
          modeSet = 0;
          break;
      }
    }

    // blower button
    if (digitalRead(blowerBtnPin) == LOW) {
      backlightTimeStart = 0;

      // 0 == auto, 1 == circulate, 2 == on
      switch (blowerSet) {
        case 0:
          blowerSet = 1;
          break;
        case 1:
          blowerSet = 2;
          break;
        case 2:
        default:
          blowerSet = 0;
          break;
      }
    }

    // TODO
    // if menu button
    // if (digitalRead(menuBtnPin) == HIGH) {}
      // backlightTimeStart = 0;
      // set date/time
      // set schedule(s)
        // TODO
  }
}

void runBlower(float tempCurrentCalculated) {

  // 0 == auto, 1 == circulate, 2 == on
  switch (blowerSet) {
    case 0: // auto - runs when heat/cool is running
      blowerTimeStart = 0;
      
      if (tempSet >= tempCurrentCalculated && modeSet == 1) {
        // heat
        blowerRunning = true;
      } else if (tempSet <= tempCurrentCalculated && modeSet == 2) {
        // cool
        blowerRunning = true;
      } else {
        blowerRunning = false;
      }

      digitalWrite(blowerUnitPin, blowerRunning);
      break;
    case 1: // circulate - cycles blower on/off on a time interval
      if (blowerTimeStart == 0) {
        blowerTimeStart = millis();
        blowerRunning = true;
        digitalWrite(blowerUnitPin, HIGH);
      } else {
        if((millis() - blowerTimeStart) > blowerCirculateTime) {
          blowerTimeStart = millis(); // reset
          blowerRunning = !blowerRunning;
          digitalWrite(blowerUnitPin, blowerRunning);
        }
      }
      
      break;
    case 2: // on - blower on
      blowerTimeStart = 0;
      blowerRunning = true;
      digitalWrite(blowerUnitPin, HIGH);
      break;
  }
}

// TODO: start/stop unit, likely using relays..
// TODO: logic to safely switch between mode while system is running
void runUnit(float tempCurrentCalculated, bool blowerRunning) {

  // check mode (off, heat, cool)
  switch (modeSet) {
    case 0: // off
      digitalWrite(heatUnitPin, LOW);
      digitalWrite(coolUnitPin, LOW);
      break;
    case 1: // heat -> run if temp < tempSet
      digitalWrite(coolUnitPin, LOW);

      if (tempSet >= tempCurrentCalculated && blowerRunning) {
        // TEMP: turn on red LED
        digitalWrite(heatUnitPin, HIGH);
      } else {
        digitalWrite(heatUnitPin, LOW);
      }
      break;
    case 2: // cool -> run if temp > tempSet
      digitalWrite(heatUnitPin, LOW);

      if (tempSet <= tempCurrentCalculated && blowerRunning) {
        // TEMP: turn on green LED
        digitalWrite(coolUnitPin, HIGH);
        delay(100);
      } else {
        digitalWrite(coolUnitPin, LOW);
      }
      break;
  }

}
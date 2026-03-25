// include the library code:
#include <LiquidCrystal.h>
#include "constants.h"
#include "vw_diag.h"

const int rs = 13, en = 12, d4 = 11, d5 = 10, d6 = 9, d7 = 8, nextButton = 0, enterButton = 1;
LiquidCrystal 
lcd(rs, en, d4, d5, d6, d7);

int subMenu = 1;
int lastNextState = LOW;
int lastEnterState = LOW;
int nextState = LOW;
int enterState = LOW;
int numSubmenus = 9;
unsigned long nextDebounce = 0;  // the last time the output pin was toggled
unsigned long enterDebounce = 0;  // the last time the output pin was toggled
unsigned long debounceDelay = 25;
unsigned long lastTestMs = 0;
int samplePeriod = 500; // How long to wait between test samples


volatile unsigned long rpm = 0;
volatile unsigned long lastPulseMicros = 0;
volatile unsigned long lastPulseMs = 0;

bool currentlyTesting = false;;

void setup() {
  pinMode(nextButton, INPUT);
  pinMode(enterButton, INPUT);

  attachInterrupt(digitalPinToInterrupt(pinConvert(COIL, true)), pulseDetected, RISING);

  pinMode(pinConvert(BRAKES, false), OUTPUT);
  pinMode(pinConvert(TAIL_LEFT, false), OUTPUT);
  pinMode(pinConvert(TURN_RIGHT, false), OUTPUT);
  pinMode(pinConvert(TURN_LEFT, false), OUTPUT);
  pinMode(pinConvert(DEFROST, false), OUTPUT);
  lcd.begin(16, 2);
  printMenu(0);
  subMenu = 0;
}



void loop() {
  if (readEnterButton() == HIGH) {
    lastTestMs = 0;
    currentlyTesting = !currentlyTesting;
    printMenu(subMenu); // this will immediately be wiped if we switch to testing
  }
  if (currentlyTesting) {
    checkFunctions(subMenu);
  } else {
    if (readNextButton() == HIGH) {
      subMenu = nextSubMenu(subMenu);
      printMenu(subMenu);
    }
  }
}

int readNextButton() {
  int reading = digitalRead(nextButton);
  if (reading != lastNextState) {
    nextDebounce = millis();
  }
  if ((millis() - nextDebounce) > debounceDelay) {
    if (reading != nextState) {
      nextState = reading;

      if (nextState == HIGH) {
        lastNextState = reading;
        return HIGH;
      }
    }
  }
  lastNextState = reading;
  return LOW;
}

int readEnterButton() {
  int reading = digitalRead(enterButton);
  if (reading != lastEnterState) {
    enterDebounce = millis();
  }
  if ((millis() - enterDebounce) > debounceDelay) {
    if (reading != enterState) {
      enterState = reading;

      if (enterState == HIGH) {
        lastEnterState = reading;
        return HIGH;
      }
    }
  }

  lastEnterState = reading;
  return LOW;
}

void checkFunctions(int subMenu) {
  unsigned long nowMs = millis();
  if (nowMs - lastTestMs < samplePeriod) {
    return;
  }
  switch(subMenu) {
    case 0:
      printRpm();
      break;
    case 1:
      printResult(checkBrakes());
      break;
    case 2:
      printResult(checkTurnLeft());
      break;
    case 3:
      printResult(checkTurnRight());
      break;
    case 4:
      printResult(checkTailLeft());
      break;
    case 5:
      printResult(checkDefrost());
      break;
    case 6:
      printResult(checkGenDPlus());
      break;
    case 7:
      printResult(checkRegDPlus());
      break;
    case 8:
      printResult(checkBattery());
      break;
    default:
      printRpm();
      break;
  }
  lastTestMs = nowMs;
}

int nextSubMenu(int subMenu) {
  return (subMenu + 1) % numSubmenus;
}

void printMenu(int subMenu) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Test what?");
  lcd.setCursor(0, 1);
  String s = "ERROR";
  switch (subMenu) {
    case 0:
      s = "Tachometer";
      break;
    case 1:
      s = pinString(BRAKES);
      break;
    case 2:
      s = pinString(TURN_LEFT);
      break;
    case 3:
      s = pinString(TURN_RIGHT);
      break;
    case 4:
      s = pinString(TAIL_LEFT);
      break;
    case 5:
      s = pinString(DEFROST);
      break;
    case 6:
      s = pinString(GEN_D_PLUS);
      break;
    case 7:
      s = pinString(REG_D_PLUS);
      break;
    case 8:
      s = pinString(BATT_PLUS);
      break;
  }
  lcd.print(s);
}

void printRpm() {
  // Its interrupting between
  unsigned long currentMs = millis();
  // There is a chance that the interrupt will happen between this line and the previous one, if so, itll cause a bug.  
  // Can be resolved with an extra check down below
  unsigned long delta = currentMs - lastPulseMs;
  unsigned long rpmCopy = rpm;
  lcd.clear();
  lcd.setCursor(0, 0);
  // Print title
  lcd.print(pinString(COIL));
  lcd.setCursor(0, 1);
  if (delta < 2000) { // Two seconds with no pulse means 0 rpm, lastPulse may have been updated due to an iu
    lcd.print(rpmCopy);
  } else {
    lcd.print(0);
  }
}

void printResult(TestResult result) {
  lcd.clear();
  lcd.setCursor(0, 0);
  // Print title
  lcd.print(pinString(result.pin));
  lcd.setCursor(0, 1);

  String secondLine = "";
  if (result.continuity != UNSET) {
    secondLine = secondLine + continuityPrint(result.continuity) + " ";
  }
  if (result.voltage >= 0) {
    secondLine = secondLine + String(result.voltage, 1) + "V";
  }
  lcd.print(secondLine);
}

void pulseDetected() {
  unsigned long coilPulseMicros = micros();
  lastPulseMs = millis();
  unsigned long delta = coilPulseMicros - lastPulseMicros;
  lastPulseMicros = coilPulseMicros;

  unsigned long tentative = 30000000 / delta;
  if (tentative < 10000) {
    // Engine blew up if this isnt the case
    rpm = tentative;
  }  
}


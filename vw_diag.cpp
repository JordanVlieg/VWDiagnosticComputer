#include "constants.h"
#include "vw_diag.h"

int readDelay = 50;

TestResult checkContinuity(TestPin pin) {
  digitalWrite(pinConvert(pin, false), HIGH);
  delay(readDelay);
  int raw = analogRead(pinConvert(pin, true));
  digitalWrite(pinConvert(pin, false), LOW);
  delay(readDelay);
  Continuity c;
  if(raw > 850) {
    c = OPEN;
  } else if (raw > 5) {
    c = GOOD;
  } else {
    c = SHORT;
  }
  TestResult result(pin, c, -1);
  return result;
}

TestResult checkVoltage(TestPin pin) {
  float r1 = 32600; // 33100 measured
  float r2 = 11810;
  float measureMax = 5.04; // 5V sense max

  float voltageSum = 0;
  for (int i = 0; i < 5; i++) {
    int raw = analogRead(pinConvert(pin, true));
    float miniStep = measureMax / 1023;
    float vSense = miniStep * raw;

    voltageSum = voltageSum + (vSense * (r1 + r2)) / r2;
    delay(10);
  }

  float vSource = voltageSum / 5;
  
  TestResult result(pin, UNSET, vSource);
  return result;
}

TestResult checkShort(TestPin pin) {
  TestResult result = checkContinuity(pin);
  if (result.continuity == SHORT) {
    result.continuity = GOOD;
  } else {
    result.continuity = BAD;
  }
  return result;
}

TestResult checkHotEnough(TestPin pin, float voltageThreshold) {
  TestResult result = checkVoltage(pin);
  if (result.voltage > voltageThreshold) {
    result.continuity = GOOD;
  } else {
    result.continuity = BAD;
  }

  return result;
}

TestResult checkHot(TestPin pin) {
  return checkHotEnough(pin, 11);
}

#pragma region SugarMethods

TestResult checkDefrost() {
  return checkContinuity(DEFROST);
}

TestResult checkTailLeft() {
  return checkContinuity(TAIL_LEFT);
}

TestResult checkTurnLeft() {
  return checkContinuity(TURN_LEFT);
}

TestResult checkTurnRight() {
  return checkContinuity(TURN_RIGHT);
}

TestResult checkBrakes() {
  return checkContinuity(BRAKES);
}

TestResult checkIgnition() {
  return checkHotEnough(IGNITION, 11);
}

TestResult checkRegDPlus() {
  return checkHotEnough(REG_D_PLUS, 13);
}

TestResult checkGenDPlus() {
  return checkHotEnough(GEN_D_PLUS, 13);
}

TestResult checkBatteryMinus() {
  return checkShort(BATT_MINUS);
}

TestResult checkChassisStrap() {
  return checkShort(BATT_CHASSIS);
}

TestResult checkBattery() {
  return checkHotEnough(BATT_PLUS, 11.8);
}

#pragma endregion SugarMethods
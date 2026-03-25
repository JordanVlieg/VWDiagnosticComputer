#include "constants.h"

// Takes in a TestPin: returns the relevant arduino pin.
int pinConvert(TestPin pin, bool input) {
  if (input) {
    switch(pin) {
      case DEFROST:
        return A2;
      case REG_D_PLUS:
        return A7;
      case GEN_D_PLUS:
        return A1;
      case BATT_CENTER:
        return 0;
      case BATT_MINUS:
        return 0;
      case TAIL_LEFT:
        return A3;
      case TURN_RIGHT:
        return A4;
      case TURN_LEFT:
        return A5;
      case BRAKES:
        return A6;
      case COIL:
        return 2;
      case IGNITION:
        return 0;
      case BATT_CHASSIS:
        return 0;
      case BATT_PLUS:
        return A0;
      case SOLENOID:
        return 0;
      case CHASSIS:
        return 0;
      default: 
        return 0;
    }
  } else {
    switch(pin) {
      case DEFROST:
        return 7;
      case TAIL_LEFT:
        return 6;
      case TURN_RIGHT:
        return 5;
      case TURN_LEFT:
        return 4;
      case BRAKES:
        return 3;
      default: 
        return 0;
    }
  }
}

String pinString(TestPin pin) {
  switch(pin) {
    case DEFROST:
      return "DEFROST";
    case REG_D_PLUS:
      return "D PLUS REG";
    case GEN_D_PLUS:
      return "D PLUS GEN";
    case BATT_CENTER:
      return "BATT CENTER";
    case BATT_MINUS:
      return "BATT -";
    case TAIL_LEFT:
      return "RUNNING LEFT";
    case TURN_RIGHT:
      return "TURN RIGHT";
    case TURN_LEFT:
      return "TURN LEFT";
    case BRAKES:
      return "BRAKES";
    case COIL:
      return "TACHOMETER";
    case IGNITION:
      return "IGNITION";
    case BATT_CHASSIS:
      return "BATT - CHASSIS";
    case BATT_PLUS:
      return "BATT +";
    case SOLENOID:
      return "SOLENOID";
    case CHASSIS:
      return "CHASSIS";
    default: 
      return "NULL";
  }
}

String continuityPrint(Continuity c) {
  switch(c) {
    case GOOD:
      return "GOOD";
    case SHORT:
      return "SHORT";
    case OPEN:
      return "OPEN";
    case BAD:
      return "BAD";
    default:
      return "";
  }
}

TestResult::TestResult(TestPin x, Continuity y, float z) {
  pin = x;
  continuity = y;
  voltage = z;
}
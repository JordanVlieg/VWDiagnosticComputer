#include <Arduino.h>
const String defrost = "Defrost";
const String generator = "Gen";
const String regulator = "Reg";
const String dPlus = "D Plus";
const String tailLight = "Tail";
const String turnSignal = "Turn";
const String brake = "Brake";
const String coil = "Coil";
const String battery = "Batt";
const String chassis = "Chassis";

enum Continuity {
  UNSET,
  SHORT,
  OPEN,
  GOOD,
  BAD
};

enum TestPin {
  DEFROST,
  REG_D_PLUS,
  GEN_D_PLUS,
  BATT_CENTER,
  BATT_MINUS,
  TAIL_LEFT,
  TURN_RIGHT,
  TURN_LEFT,
  BRAKES,
  COIL,
  IGNITION,
  BATT_CHASSIS,
  BATT_PLUS,
  SOLENOID,
  CHASSIS
};

class TestResult{
  public:
    TestPin pin;
    Continuity continuity;
    float voltage;
    TestResult(TestPin pin, Continuity continuity, float voltage);
};

// Takes in a TestPin, returns the relevant arduino pin.
int pinConvert(TestPin pin, bool input);

// Takes in a TestPin, returns the relevant string.
String pinString(TestPin pin);

// Takes in a continuity, returns the relevant string
String continuityPrint(Continuity c);
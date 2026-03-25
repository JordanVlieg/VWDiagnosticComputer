#include <Arduino.h>

TestResult checkContinuity(TestPin pin);

TestResult checkVoltage(TestPin pin);

bool _checkShort(TestPin pin);

bool _checkHot(TestPin pin);

TestResult checkShort(TestPin pin);

TestResult checkHot(TestPin pin);

TestResult checkDefrost();

TestResult checkTailLeft();

TestResult checkTurnLeft();

TestResult checkTurnRight();

TestResult checkBrakes();

TestResult checkCoil();

TestResult checkIgnition();

TestResult checkRegDPlus();

TestResult checkGenDPlus();

TestResult checkBatteryMinus();

TestResult checkChassisStrap();

TestResult checkBattery();
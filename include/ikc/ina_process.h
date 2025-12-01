#include "Arduino.h"

#include "INA226.h"

class INAProcess
{
public:
  explicit INAProcess(INA226& inaInput);

  float calibrateBusVoltage(float raw);

  float calibrateCurrent(float raw);

  float getCalibratedBusVoltage();

  float getCalibratedCurrent();

  float getCalibratedPower();

private:
  INA226 ina;
};
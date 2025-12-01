#include "ikc/ina_process.h"

INAProcess::INAProcess(INA226& inaInput)
: ina(inaInput)
{}

float INAProcess::calibrateBusVoltage(float raw) {
  return 0.9918 * raw - 0.1224;
}

float INAProcess::calibrateCurrent(float raw) {
  return 0.978 * raw - 0.00289;
}

float INAProcess::getCalibratedBusVoltage() {
  float raw = this->ina.getBusVoltage();
  return this->calibrateBusVoltage(raw);
}

float INAProcess::getCalibratedCurrent() {
  float raw = this->ina.getCurrent();
  return this->calibrateCurrent(raw);
}

float INAProcess::getCalibratedPower() {
  return this->getCalibratedBusVoltage() * this->getCalibratedCurrent();
}
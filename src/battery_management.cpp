#include "Arduino.h"

#include "ikc/battery_management.h"

BatteryManagement::BatteryManagement(
  float lowestPerCellVoltageInput, float highestPerCellVoltageInput,
  float maxCurrentInput, float thresholdBusVoltageInput)
: lowestPerCellVoltage(lowestPerCellVoltageInput),
  highestPerCellVoltage(highestPerCellVoltageInput),
  maxCurrent(maxCurrentInput),
  thresholdBusVoltage(thresholdBusVoltageInput)
{}

void BatteryManagement::estimateBatteryCellCount(float totalVoltage) {
  this->cellCount = static_cast<int>(round(totalVoltage / this->highestPerCellVoltage));
}

void BatteryManagement::setBatteryCellCount(int count) {
  this->cellCount = count;
}

int BatteryManagement::getBatteryCellCount() {
  return this->cellCount;
}

bool BatteryManagement::isBatteryAttached(float voltage) {
  return voltage >= this->thresholdBusVoltage;
}

bool BatteryManagement::isUnderVoltage(float totalVoltage) {
  return totalVoltage < this->cellCount * this->lowestPerCellVoltage;
}

bool BatteryManagement::isOverVoltage(float totalVoltage) {
  return totalVoltage > this->cellCount * this->highestPerCellVoltage;
}

bool BatteryManagement::isOverCurrent(float current) {
  return current > this-> maxCurrent;
}

int BatteryManagement::getBatteryPercentage(float totalVoltage) {
  if (cellCount == 0) return 0; // cegah division by zero

  float totalLowestVoltage = cellCount * lowestPerCellVoltage;
  float totalHighestVoltage = cellCount * highestPerCellVoltage;

  if (totalVoltage >= totalHighestVoltage) return 100;
  if (totalVoltage <= totalLowestVoltage) return 0;

  float percentage = (totalVoltage - totalLowestVoltage) / 
                       (totalHighestVoltage - totalLowestVoltage) * 100.0f;

  return static_cast<int>(round(percentage));
}
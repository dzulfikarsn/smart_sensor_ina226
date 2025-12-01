#include "Arduino.h"

class BatteryManagement
{
public:
  explicit BatteryManagement(
    float lowestPerCellVoltageInput = 3.5, float highestPerCellVoltageInput = 4.2,
    float maxCurrentInput = 0.8, float thresholdBusVoltageInput = 1.0);

  void estimateBatteryCellCount(float totalVoltage);

  void setBatteryCellCount(int count);

  int getBatteryCellCount();

  bool isBatteryAttached(float voltage);

  bool isUnderVoltage(float totalVoltage);

  bool isOverVoltage(float totalVoltage);

  bool isOverCurrent(float current);

  int getBatteryPercentage(float totalVoltage);

private:
  float lowestPerCellVoltage;
  float highestPerCellVoltage;

  float maxCurrent;

  int cellCount;

  float thresholdBusVoltage;
};
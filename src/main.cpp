#include "Arduino.h"

#include "INA226.h"
#include "WiFi.h"
#include "PubSubClient.h"

#include "ikc/ina_process.h"
#include "ikc/battery_management.h"

INA226 ina(0x40);

INAProcess inaProc(ina);

BatteryManagement bm(3.5, 4.2, 0.8, 1.0);

long previousTime = 0;
long presentTime = 0;

// Data yang bakal dikirim
bool isBatteryAttached = false;
int cellCount = 0;
int batteryPercentage = 0;
bool isUnderVoltage = false;
bool isOverVoltage = false;
bool isOverCurrent = false;

float calibratedVoltage = 0;
float calibratedCurrent = 0;
float calibratedPower = 0;


// MQTT
const char* ssid = "Suppanikka";
const char* password = "bombokar";

const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

WiFiClient espClient;
PubSubClient client(espClient);

const char* topicIsBatteryAttached = "/ina/isbatteryattached";
const char* topicCellCount = "/ina/batterycellscount";
const char* topicBatteryPercentage = "/ina/batterypercentage";

const char* topicIsUnderVoltage = "/ina/undervoltage";
const char* topicIsOverVoltage = "/ina/overvoltage";
const char* topicIsOverCurrent = "/ina/overcurrent";

const char* topicCalibratedVoltage = "/ina/voltageread";
const char* topicCalibratedCurrent = "/ina/currentread";
const char* topicCalibratedPower = "/ina/powerread";

void setup_wifi();
void reconnect();
void publish();

void setup() {
  Serial.begin(115200);

  Wire.begin();
  
  if (!ina.begin()) {
    Serial.println("INA226 can't connected!");
  }

  ina.setMaxCurrentShunt(0.8, 0.1);

  // MQTT
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);

  presentTime = millis();
}

void loop() {
  if (!client.connected()) {
    Serial.println("Connecting...");
    reconnect();
  }
  client.loop();

  if (!bm.isBatteryAttached(ina.getBusVoltage())) {
    Serial.println("Battery is not attached!");

    bm.setBatteryCellCount(0);

    isBatteryAttached = false;
    cellCount = 0;
    batteryPercentage = 0;

    client.publish(topicIsBatteryAttached, String(isBatteryAttached).c_str());
    client.publish(topicCellCount, String(cellCount).c_str());
    client.publish(topicBatteryPercentage, String(batteryPercentage).c_str());

    delay(3000);
    return;
  }

  if (bm.getBatteryCellCount() == 0) {
    bm.estimateBatteryCellCount(inaProc.getCalibratedBusVoltage());
  }

  presentTime = millis();
  if (presentTime - previousTime > 1000) {
    previousTime = presentTime;

    calibratedVoltage = inaProc.getCalibratedBusVoltage();
    calibratedCurrent = inaProc.getCalibratedCurrent();
    calibratedPower = inaProc.getCalibratedPower();

    isBatteryAttached = bm.isBatteryAttached(calibratedVoltage);
    cellCount = bm.getBatteryCellCount();
    batteryPercentage = bm.getBatteryPercentage(calibratedVoltage);

    isUnderVoltage = bm.isUnderVoltage(calibratedVoltage);
    isOverVoltage = bm.isOverVoltage(calibratedVoltage);
    isOverCurrent = bm.isOverCurrent(calibratedCurrent);

    Serial.println("=== Battery Data ===");
    Serial.print("Battery Attached: ");
    Serial.println(isBatteryAttached);
    Serial.print("Cell Count: "); Serial.println(cellCount);
    Serial.print("Battery Percentage: ");
    Serial.println(batteryPercentage);
    Serial.print("Under Voltage: ");
    Serial.println(isUnderVoltage);
    Serial.print("Over Voltage: ");
    Serial.println(isOverVoltage);
    Serial.print("Over Current: ");
    Serial.println(isOverCurrent);
    Serial.print("Calibrated Voltage: ");
    Serial.println(calibratedVoltage);
    Serial.print("Calibrated Current: ");
    Serial.println(calibratedCurrent);
    Serial.print("Calibrated Power: ");
    Serial.println(calibratedPower);
    Serial.println("====================");

    publish();
  }
}










void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  // Loop sampai terhubung ke MQTT Broker
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    
    // Mencoba connect dengan ID "ESP32Client"
    // Tips: Jika banyak device, ID ini harus unik (misal: "ESP32Client-001")
    if (client.connect("ESP32Client")) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 2 seconds");
      delay(2000);
    }
  }
}

void publish() {
  client.publish(topicIsBatteryAttached, String(isBatteryAttached).c_str());
  client.publish(topicCellCount, String(cellCount).c_str());
  client.publish(topicBatteryPercentage, String(batteryPercentage).c_str());

  client.publish(topicIsUnderVoltage, String(isUnderVoltage).c_str());
  client.publish(topicIsOverVoltage, String(isOverVoltage).c_str());
  client.publish(topicIsOverCurrent, String(isOverCurrent).c_str());

  client.publish(topicCalibratedVoltage, String(calibratedVoltage).c_str());
  client.publish(topicCalibratedCurrent, String(calibratedCurrent).c_str());
  client.publish(topicCalibratedPower, String(calibratedPower).c_str());
}
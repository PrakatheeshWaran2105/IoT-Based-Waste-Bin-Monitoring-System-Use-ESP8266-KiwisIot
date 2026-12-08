
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// =================================
// WIFI CONFIGURATION
// =================================

const char* ssid = "wifi name ";
const char* password = "wifi password";

// =================================
// KIWISIOT DASHBOARD CONFIGURATION
// =================================

const char* topic = "dash_1193";

KiwisIoT kiwisiot(ssid, password, topic);

// =================================
// HC-SR04 SENSOR CONFIGURATION
// =================================

#define TRIG_PIN D5
#define ECHO_PIN D6

// Actual dustbin height in cm
const float BIN_HEIGHT = 30.0;

// =================================
// SENSOR READING FUNCTION
// =================================

float getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.0343 / 2.0;

  return distance;
}

// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  Serial.println();
  Serial.println("================================");
  Serial.println(" SMART WASTE BIN MONITORING");
  Serial.println("================================");

  // Initialize KiwisIoT
  kiwisiot.begin();

  Serial.println("KiwisIoT Initialized");
}

// =================================
// MAIN LOOP
// =================================

void loop() {

  kiwisiot.run();

  float distance = getDistance();

  if (distance <= 0 || distance > BIN_HEIGHT) {

    Serial.println("Invalid Sensor Reading");

    delay(2000);
    return;
  }

  // Calculate waste percentage
  float wasteLevel =
    ((BIN_HEIGHT - distance) / BIN_HEIGHT) * 100.0;

  wasteLevel = constrain(wasteLevel, 0.0, 100.0);

  // Status codes:
  // 0 = NORMAL
  // 1 = GETTING FULL
  // 2 = FULL

  int binStatus;

  if (wasteLevel >= 80) {

    binStatus = 2;

  }
  else if (wasteLevel >= 50) {

    binStatus = 1;

  }
  else {

    binStatus = 0;

  }

  // =================================
  // SERIAL MONITOR OUTPUT
  // =================================

  Serial.println("--------------------------------");

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  Serial.print("Waste Level: ");
  Serial.print(wasteLevel);
  Serial.println(" %");

  Serial.print("Bin Status: ");

  if (binStatus == 2) {
    Serial.println("FULL");
  }
  else if (binStatus == 1) {
    Serial.println("GETTING FULL");
  }
  else {
    Serial.println("NORMAL");
  }

  // =================================
  // SEND DATA TO KIWISIOT
  // =================================

  kiwisiot.send("0", distance);
  kiwisiot.send("1", wasteLevel);
  kiwisiot.send("2", binStatus);

  Serial.println("Data Sent to KiwisIoT");

  Serial.println("--------------------------------");

  delay(2000);
}

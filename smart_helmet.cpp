
/*
  PROJECT:
  IoT-Based Smart Helmet with Multi-Factor Risk Assessment

  CONTROLLER: ESP32
  IDE: Arduino IDE

  SENSORS:
  MQ-3  - Alcohol detection
  MPU6050 - Motion and impact detection
  GPS - Location tracking
  GSM - Emergency SMS

  OUTPUTS:
  LED + Buzzer
*/

#include <Wire.h>
#include <math.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <TinyGPSPlus.h>

// ---------------- PIN CONFIGURATION ----------------

#define MQ3_PIN       34
#define BUZZER_PIN    25
#define LED_PIN       2

#define GPS_RX        16
#define GPS_TX        17

#define GSM_RX        26
#define GSM_TX        27

// ---------------- OBJECTS ----------------

Adafruit_MPU6050 mpu;
TinyGPSPlus gps;

HardwareSerial GPS(2);
HardwareSerial GSM(1);

// ---------------- SETTINGS ----------------

// EXAMPLE thresholds only.
// Calibrate these using your actual hardware.

const int ALCOHOL_THRESHOLD = 1800;

const float IMPACT_THRESHOLD_G = 2.5;
const float GYRO_THRESHOLD_DPS = 200.0;

const int MOTION_CONFIRM_COUNT = 2;

const unsigned long SAMPLE_INTERVAL = 50;
const unsigned long SMS_COOLDOWN = 60000;
const unsigned long NORMAL_RESET_TIME = 10000;

// Replace with your emergency contact.
const char PHONE_NUMBER[] = "+91XXXXXXXXXX";

// ---------------- WORKING MODES ----------------

enum HelmetMode {
  NORMAL_MODE,
  ALCOHOL_WARNING,
  MOVEMENT_WARNING,
  COMBINED_RISK
};

HelmetMode currentMode = NORMAL_MODE;

// ---------------- GLOBAL VARIABLES ----------------

int alcoholValue = 0;

float accelerationG = 0;
float gyroDPS = 0;

bool alcoholRisk = false;
bool motionRisk = false;

int motionCount = 0;

bool emergencySent = false;

unsigned long lastSampleTime = 0;
unsigned long lastSMSTime = 0;
unsigned long normalStartTime = 0;

// ---------------- GPS READING ----------------

void readGPS() {

  while (GPS.available()) {
    gps.encode(GPS.read());
  }
}

// ---------------- GSM RESPONSE ----------------

bool waitForResponse(const char* expected,
                     unsigned long timeout) {

  String response = "";

  unsigned long start = millis();

  while (millis() - start < timeout) {

    readGPS();

    while (GSM.available()) {

      char c = GSM.read();

      response += c;

      if (response.indexOf(expected) >= 0) {
        return true;
      }

      if (response.length() > 200) {
        response.remove(0, 100);
      }
    }
  }

  return false;
}

// ---------------- SEND SMS ----------------

bool sendSMS(String message) {

  Serial.println("Sending emergency SMS...");

  GSM.println("AT");

  if (!waitForResponse("OK", 3000)) {
    Serial.println("GSM not responding");
    return false;
  }

  GSM.println("AT+CMGF=1");

  if (!waitForResponse("OK", 3000)) {
    Serial.println("SMS text mode failed");
    return false;
  }

  GSM.print("AT+CMGS=\"");
  GSM.print(PHONE_NUMBER);
  GSM.println("\"");

  if (!waitForResponse(">", 5000)) {
    Serial.println("GSM SMS prompt failed");
    return false;
  }

  GSM.print(message);
  GSM.write(26); // CTRL+Z to submit SMS

  if (waitForResponse("+CMGS:", 15000)) {

    Serial.println("SMS submitted successfully");
    return true;

  } else {

    Serial.println("SMS sending failed");
    return false;
  }
}

// ---------------- READ MQ-3 ----------------

void readAlcoholSensor() {

  alcoholValue = analogRead(MQ3_PIN);

  alcoholRisk =
      (alcoholValue > ALCOHOL_THRESHOLD);
}

// ---------------- READ MPU6050 ----------------

void readMotionSensor() {

  sensors_event_t accel;
  sensors_event_t gyro;
  sensors_event_t temperature;

  mpu.getEvent(&accel, &gyro, &temperature);

  // Acceleration magnitude in g

  accelerationG = sqrt(
    accel.acceleration.x * accel.acceleration.x +
    accel.acceleration.y * accel.acceleration.y +
    accel.acceleration.z * accel.acceleration.z
  ) / 9.81;

  // Gyroscope magnitude in degrees/second

  gyroDPS = sqrt(
    gyro.gyro.x * gyro.gyro.x +
    gyro.gyro.y * gyro.gyro.y +
    gyro.gyro.z * gyro.gyro.z
  ) * 57.2958;

  bool abnormalMovement =
      (accelerationG > IMPACT_THRESHOLD_G) ||
      (gyroDPS > GYRO_THRESHOLD_DPS);

  // Confirm abnormal movement over
  // consecutive sensor samples.

  if (abnormalMovement) {

    motionCount++;

  } else {

    motionCount = 0;
  }

  motionRisk =
      (motionCount >= MOTION_CONFIRM_COUNT);
}

// ---------------- RISK ASSESSMENT ----------------

void assessRisk() {

  if (alcoholRisk && motionRisk) {

    currentMode = COMBINED_RISK;

  }

  else if (alcoholRisk) {

    currentMode = ALCOHOL_WARNING;

  }

  else if (motionRisk) {

    currentMode = MOVEMENT_WARNING;

  }

  else {

    currentMode = NORMAL_MODE;
  }
}

// ---------------- LOCAL ALERT ----------------

void controlAlert() {

  if (currentMode == NORMAL_MODE) {

    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);

  }

  else {

    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
  }
}

// ---------------- EMERGENCY SMS ----------------

void handleEmergency() {

  // Emergency SMS is triggered by
  // confirmed abnormal movement.

  if (!motionRisk) {
    return;
  }

  if (emergencySent) {
    return;
  }

  if (millis() - lastSMSTime < SMS_COOLDOWN) {
    return;
  }

  String message =
      "SMART HELMET ALERT! Abnormal movement detected.";

  if (alcoholRisk) {

    message +=
        " Alcohol sensor also indicates elevated reading.";
  }

  message += " ";

  // Add GPS coordinates if available.

  if (gps.location.isValid() &&
      gps.location.age() < 10000) {

    message += "Location: https://maps.google.com/?q=";

    message += String(gps.location.lat(), 6);

    message += ",";

    message += String(gps.location.lng(), 6);

  } else {

    message += "GPS location unavailable.";
  }

  bool success = sendSMS(message);

  if (success) {

    emergencySent = true;
    lastSMSTime = millis();

  }
}

// ---------------- RESET EVENT ----------------

void resetEmergencyState() {

  if (currentMode == NORMAL_MODE) {

    if (normalStartTime == 0) {
      normalStartTime = millis();
    }

    if (millis() - normalStartTime >= NORMAL_RESET_TIME) {

      emergencySent = false;
      normalStartTime = 0;
    }

  } else {

    normalStartTime = 0;
  }
}

// ---------------- SERIAL MONITOR ----------------

void displayStatus() {

  Serial.println("--------------------------");

  Serial.print("Alcohol ADC: ");
  Serial.println(alcoholValue);

  Serial.print("Acceleration: ");
  Serial.print(accelerationG);
  Serial.println(" g");

  Serial.print("Gyroscope: ");
  Serial.print(gyroDPS);
  Serial.println(" deg/s");

  Serial.print("Mode: ");

  switch (currentMode) {

    case NORMAL_MODE:
      Serial.println("NORMAL");
      break;

    case ALCOHOL_WARNING:
      Serial.println("ALCOHOL WARNING");
      break;

    case MOVEMENT_WARNING:
      Serial.println("ABNORMAL MOVEMENT");
      break;

    case COMBINED_RISK:
      Serial.println("COMBINED HIGH RISK");
      break;
  }
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  pinMode(MQ3_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  // ESP32 ADC configuration

  analogReadResolution(12);
  analogSetPinAttenuation(MQ3_PIN, ADC_11db);

  // I2C initialization

  Wire.begin(21, 22);

  // MPU6050 initialization

  if (!mpu.begin()) {

    Serial.println("MPU6050 initialization failed!");

    while (true) {
      delay(1000);
    }
  }

  mpu.setAccelerometerRange(
      MPU6050_RANGE_8_G
  );

  mpu.setGyroRange(
      MPU6050_RANGE_500_DEG
  );

  mpu.setFilterBandwidth(
      MPU6050_BAND_21_HZ
  );

  // GPS UART2

  GPS.begin(
      9600,
      SERIAL_8N1,
      GPS_RX,
      GPS_TX
  );

  // GSM UART1

  GSM.begin(
      9600,
      SERIAL_8N1,
      GSM_RX,
      GSM_TX
  );

  Serial.println("==========================");
  Serial.println("SMART HELMET STARTED");
  Serial.println("==========================");

  Serial.println("Waiting for sensor stabilization...");
}

// ---------------- MAIN LOOP ----------------

void loop() {

  // Continuously parse GPS data.

  readGPS();

  // Sensor sampling interval.

  if (millis() - lastSampleTime >= SAMPLE_INTERVAL) {

    lastSampleTime = millis();

    // 1. Read sensors

    readAlcoholSensor();

    readMotionSensor();

    // 2. Assess risk

    assessRisk();

    // 3. Control local alerts

    controlAlert();

    // 4. Send emergency notification

    handleEmergency();

    // 5. Reset event state when safe

    resetEmergencyState();

    // 6. Display readings

    displayStatus();
  }
}


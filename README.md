
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <TinyGPSPlus.h>

Adafruit_MPU6050 mpu;
TinyGPSPlus gps;

#define MQ3_PIN 34
#define BUZZER 25
#define LED 2

// UART connections
HardwareSerial GSM(1);
HardwareSerial GPS(2);

// Example thresholds - calibrate experimentally
int alcoholThreshold = 1800;
float impactThreshold = 2.5;
float gyroThreshold = 200.0;

bool smsSent = false;

void sendSMS(String message) {
  GSM.println("AT");
  delay(500);

  GSM.println("AT+CMGF=1");
  delay(500);

  GSM.println("AT+CMGS=\"+91XXXXXXXXXX\"");
  delay(500);

  GSM.print(message);
  GSM.write(26);
  delay(3000);
}

void setup() {
  Serial.begin(115200);

  pinMode(MQ3_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);

  digitalWrite(BUZZER, LOW);
  digitalWrite(LED, LOW);

  Wire.begin(21, 22);

  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");
    while (1) delay(10);
  }

  GSM.begin(9600, SERIAL_8N1, 26, 27);
  GPS.begin(9600, SERIAL_8N1, 16, 17);

  Serial.println("Smart Helmet Initialized");
}

void loop() {

  // 1. Read alcohol sensor
  int alcoholValue = analogRead(MQ3_PIN);

  // 2. Read MPU6050
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // Acceleration magnitude in g
  float acc = sqrt(
    a.acceleration.x * a.acceleration.x +
    a.acceleration.y * a.acceleration.y +
    a.acceleration.z * a.acceleration.z
  ) / 9.81;

  // Gyroscope magnitude in degrees/second
  float gyro = sqrt(
    g.gyro.x * g.gyro.x +
    g.gyro.y * g.gyro.y +
    g.gyro.z * g.gyro.z
  ) * 57.2958;

  bool alcoholRisk =
      alcoholValue > alcoholThreshold;

  bool motionRisk =
      (acc > impactThreshold) ||
      (gyro > gyroThreshold);

  // 3. Risk assessment
  if (alcoholRisk || motionRisk) {

    digitalWrite(BUZZER, HIGH);
    digitalWrite(LED, HIGH);

    Serial.println("RISK DETECTED");

    if (motionRisk && !smsSent) {

      // Read GPS data
      unsigned long start = millis();

      while (millis() - start < 3000) {
        while (GPS.available()) {
          gps.encode(GPS.read());
        }
      }

      String message = "Emergency! Abnormal helmet movement.";

      if (gps.location.isValid()) {
        message += " Location: https://maps.google.com/?q=";
        message += String(gps.location.lat(), 6);
        message += ",";
        message += String(gps.location.lng(), 6);
      } else {
        message += " GPS location unavailable.";
      }

      sendSMS(message);
      smsSent = true;
    }

  } else {

    digitalWrite(BUZZER, LOW);
    digitalWrite(LED, LOW);

    smsSent = false;
    Serial.println("NORMAL MODE");
  }

  // 4. Display sensor values
  Serial.print("Alcohol: ");
  Serial.print(alcoholValue);

  Serial.print(" Acceleration: ");
  Serial.print(acc);

  Serial.print(" Gyroscope: ");
  Serial.println(gyro);

  delay(200);
}

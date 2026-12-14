# 🪖 IoT-Based Smart Helmet with Multi-Factor Risk Assessment

<p align="center">
  <b>An Intelligent Rider Safety System Using IoT and Embedded Technology</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-ESP32-blue?style=for-the-badge&logo=espressif" />
  <img src="https://img.shields.io/badge/Domain-IoT-green?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Language-Embedded%20C%2FC%2B%2B-orange?style=for-the-badge&logo=cplusplus" />
  <img src="https://img.shields.io/badge/IDE-Arduino%20IDE-teal?style=for-the-badge&logo=arduino" />
</p>

---

## 📌 Overview

The **IoT-Based Smart Helmet with Multi-Factor Risk Assessment** is an intelligent rider safety system designed to identify potentially unsafe riding conditions through real-time sensor monitoring.

The system integrates an **MQ-3 alcohol sensor** and an **MPU6050 accelerometer and gyroscope** with an ESP32 microcontroller to monitor alcohol vapour and abnormal head movements.

Using threshold-based risk assessment, the system evaluates sensor readings and generates alerts through a buzzer and LED indicators. GPS and GSM modules enable location tracking and emergency SMS notifications to predefined contacts.

The proposed system aims to enhance rider safety through sensor integration, embedded processing, and wireless communication.

## 📑 Table of Contents

- [Objectives](#-objectives)
- [System Architecture](#-system-architecture)
- [Hardware Components](#-hardware-components)
- [Working Principle](#-working-principle)
- [Communication Interfaces](#-communication-interfaces)
- [Software Requirements](#-software-requirements)
- [Installation and Setup](#-installation-and-setup)
- [Key Features](#-key-features)
- [Applications](#-applications)
- [Future Enhancements](#-future-enhancements)
- [Project Contribution](#-project-contribution)

## 🎯 Objectives

- Detect alcohol vapour using an MQ-3 sensor.
- Monitor abnormal head movements using an MPU6050 sensor.
- Implement multi-factor risk assessment using sensor data.
- Generate real-time audible and visual alerts.
- Track geographical location using GPS.
- Send emergency notifications using GSM communication.
- Develop an IoT-based approach to improve rider safety.

## 🏗️ System Architecture

```text
       +----------------------+
       |   MQ-3 Alcohol Sensor|
       +----------------------+
                  |
                  |
       +----------------------+
       |    MPU6050 Sensor    |
       +----------------------+
                  |
                  v
          +---------------+
          |     ESP32     |
          | Microcontroller|
          +---------------+
                  |
                  v
       +----------------------+
       | Multi-Factor Risk    |
       | Assessment           |
       +----------------------+
                  |
          +-------+-------+
          |               |
          v               v
     Buzzer & LED     Communication
                          |
                    +-----+-----+
                    |           |
                    v           v
                   GPS         GSM
                    |           |
                    v           v
                Location    SMS Alert
                    |           |
                    +-----+-----+
                          |
                    Emergency Contact
```

## 🔧 Hardware Components

| Component | Purpose |
|---|---|
| ESP32 | Main controller and sensor data processing |
| MQ-3 Alcohol Sensor | Alcohol vapour detection |
| MPU6050 | Acceleration and angular velocity measurement |
| GPS Module | Real-time geographical location |
| GSM Module | Emergency SMS communication |
| Buzzer | Audible warning indication |
| LED | Visual status indication |
| Power Supply | Power for the complete system |

## ⚙️ Working Principle

### 1. Alcohol Detection
The MQ-3 sensor detects alcohol vapour in the surrounding environment. Its analog output is read by the ESP32 and compared against a predefined threshold.

### 2. Abnormal Motion Detection
The MPU6050 measures acceleration along three axes and angular velocity. The ESP32 processes these readings to identify sudden or abnormal head movements.

### 3. Multi-Factor Risk Assessment
The ESP32 evaluates the sensor readings using predefined threshold-based logic.

The risk assessment considers:

- Alcohol detection.
- Abnormal head movement.
- Combined sensor conditions.

### 4. Alert Generation
When potentially unsafe conditions are detected:

- The buzzer generates an audible warning.
- LED indicators display the alert status.
- The system can retrieve GPS coordinates.
- The GSM module sends an SMS notification to a predefined emergency contact.

### 5. GPS-Based Location Tracking
The GPS module retrieves latitude and longitude coordinates. These coordinates can be included in emergency SMS notifications.

## 🔌 Communication Interfaces

| Interface | Application |
|---|---|
| ADC | MQ-3 analog sensor interfacing |
| I2C | ESP32 and MPU6050 communication |
| UART | GPS and GSM module communication |
| GPIO | Buzzer and LED control |

## 💻 Software Requirements

| Software / Library | Purpose |
|---|---|
| Arduino IDE | Embedded programming |
| ESP32 Board Package | ESP32 development support |
| Wire.h | I2C communication |
| TinyGPS++.h | GPS data parsing |
| MPU6050 Library | Motion sensor interfacing |
| HardwareSerial | UART communication |

## 🚀 Installation and Setup

### Prerequisites

1. Install Arduino IDE.
2. Install the ESP32 board package.
3. Connect the ESP32 to your computer using USB.
4. Install the required sensor libraries.

### Steps

```bash
# Clone the repository
git clone https://github.com/YOUR-USERNAME/IoT-Based-Smart-Helmet.git

# Navigate to the project directory
cd IoT-Based-Smart-Helmet
```

1. Open the `.ino` file in Arduino IDE.
2. Select the appropriate ESP32 board.
3. Configure the sensor and communication module pins.
4. Set the appropriate GPS and GSM baud rates.
5. Upload the program to the ESP32.
6. Open Serial Monitor to observe sensor readings and system status.
7. Test the sensor responses and alert mechanism.

## ⭐ Key Features

- Multi-sensor integration.
- Real-time alcohol vapour monitoring.
- Abnormal motion detection.
- ESP32-based embedded processing.
- Threshold-based risk assessment.
- GPS location tracking.
- GSM-based emergency notifications.
- Audible and visual warning mechanisms.

## 🌍 Applications

- Smart transportation systems.
- Two-wheeler rider safety.
- IoT-based accident prevention.
- Wearable safety monitoring.
- Intelligent vehicle safety applications.

## 🔮 Future Enhancements

- Machine learning-based risk classification.
- Cloud-based monitoring and data storage.
- Mobile application integration.
- Advanced rider fatigue detection.
- Improved sensor calibration and false-alert reduction.
- Additional impact detection sensors.

## 👩‍💻 Project Contribution

Worked on the design and development of an IoT-based smart helmet integrating multiple sensors with an ESP32 microcontroller. Focused on sensor interfacing, embedded programming, threshold-based risk assessment, and wireless communication for GPS tracking and GSM-based emergency notifications.

## 🛠️ Technology Stack

`ESP32` `Embedded C/C++` `Arduino IDE` `IoT` `MQ-3` `MPU6050` `GPS` `GSM` `I2C` `UART`

---

<p align="center">
  <b>Developed with a focus on IoT, Embedded Systems, and Road Safety.</b>
</p>

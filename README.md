IoT-Integrated Smart Rider Jacket
An IoT-based intelligent safety, health, environment & location monitoring system for riders

Project Overview

The IoT-Integrated Smart Rider Jacket is a multi-sensor safety system designed for motorcyclists.
It continuously monitors fall detection, health vitals, ambient light, and real-time location, while sending alerts to the cloud using ESP32 and Blynk IoT.

This project integrates multiple sensors — MPU6050, MAX30100, BH1750, and NEO-6M GPS — to provide a complete smart safety solution.

Components Used

ESP32 Development Board
MPU6050 – 3-axis accelerometer & gyroscope
MAX30100 / MAX30102 – Heart rate & SpO2 sensor
BH1750 – Ambient light sensor
NEO-6M GPS Module – Location tracking
Jumper wires, battery supply, jacket mounting setup

Technologies & Protocols

Arduino IDE
Embedded C / C++
I2C (MPU6050, MAX30100, BH1750)
UART (NEO-6M GPS)
WiFi Communication
Blynk IoT Cloud
Real-time Sensor Fusion & Cloud Alerts

System Features

✔ Fall Detection
Detects sudden acceleration peaks
Gyroscope orientation change
Posture analysis
Inactivity confirmation
Sends instant alerts through Blynk

✔ Health Monitoring
Heart rate (BPM)
SpO2 (Blood oxygen saturation)
Live dashboard updates

✔ Environment Monitoring
Ambient light measurement (lux) using BH1750
Auto-logging of environmental conditions

✔ Location Tracking
Real-time latitude, longitude, speed via NEO-6M
Cloud-synced GPS map view
Emergency location transmission in case of fall

✔ Cloud Integration
Blynk dashboard to view:
Motion data
Heart rate & SpO2
Light intensity
Live GPS location
Emergency alerts to mobile app

🧰 Project Architecture
+------------------------+
|        ESP32           |
+-----------+------------+
            |
   -----------------------
   |         |           |
MPU6050   MAX30100    BH1750     <-- I2C Bus
   |
 GPS NEO-6M                <-- UART
   |
Blynk IoT Cloud ← WiFi ← ESP32



How to Run the Project

Install Arduino IDE + ESP32 board package
Install libraries:
Adafruit MPU6050
Adafruit Sensor
MAX30100 / 30102 library
BH1750 library
TinyGPS++
Blynk (latest)
Upload the code to ESP32
Power up the device
Open Blynk app → View live sensor data
Trigger fall simulation to test emergency alerts

Testing Performed
Fall simulations (slow & sudden)
Dark & bright environment tests
Low SpO2 and high BPM scenarios
Indoor & outdoor GPS accuracy checks
ESP32 boot error handling (0x13 fixed)
Multi-sensor noise filtering

Project Outcome

A fully functional Smart Rider Safety Jacket capable of:
Detecting falls
Monitoring health vitals
Measuring surroundings
Sending GPS location
Triggering cloud alerts in real time
Ideal for motorcyclists, delivery riders, elderly riders, emergency monitoring, and wearable IoT systems.

License

This project is open-source. You may modify and use it for personal or academic purposes.

#IoT-Based Accident Detection System

## Project Overview
An IoT-based accident detection system developed using ESP8266 and MPU6050. The system monitors vehicle movement and orientation to identify abnormal tilt conditions and sends emergency SMS alerts through Wi-Fi using the CircuitDigest API.

## Hardware Components
- ESP8266 NodeMCU
- MPU6050 (Accelerometer and Gyroscope)
- Jumper wires
- USB power supply

## Software and Technologies
- Arduino IDE
- Embedded C/C++
- I²C Communication
- ESP8266 Wi-Fi
- CircuitDigest SMS API

## Working Principle
1. MPU6050 measures acceleration and angular movement.
2. ESP8266 reads sensor data through I²C communication.
3. The system calculates the tilt angle and checks predefined thresholds.
4. When an alert condition is detected, ESP8266 communicates through Wi-Fi.
5. An emergency SMS is sent to a predefined mobile number through the SMS API.

## Circuit Connections

| MPU6050 | ESP8266 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | D2 |
| SCL | D1 |

## Key Features
- Tilt-based accident detection
- Experimental acceleration-based speed estimation
- Wi-Fi connectivity
- Automated SMS alert transmission

## Applications
- Vehicle safety monitoring
- Accident alert systems
- IoT-based safety applications

## Future Improvements
- GPS-based vehicle location tracking
- More reliable impact detection
- False alarm reduction
- Improved speed measurement using GPS or wheel-speed sensors

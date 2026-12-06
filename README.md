# MQTT-Based Machine Health Monitoring System

## Project Overview
This is a simulation-based machine health monitoring prototype developed using ESP32 in Wokwi.

The system monitors temperature and vibration data and transmits sensor readings using MQTT communication.

## Components Used
- ESP32
- DHT22 Temperature Sensor
- MPU6050 Accelerometer
- LED
- Buzzer

## Technologies Used
- Arduino IDE
- Wokwi Simulator
- Wi-Fi
- MQTT Protocol
- HiveMQ Public Broker
- MQTTX Web Client

## Working Principle
1. ESP32 collects temperature and vibration readings.
2. It connects to Wi-Fi.
3. Sensor data is published to the HiveMQ broker using MQTT.
4. MQTTX subscribes to the topic and displays the received data.
5. The system identifies NORMAL or ALERT status using threshold-based conditions.

## Alert Conditions
- Temperature above 35°C: ALERT
- Acceleration above 12 m/s²: ALERT
- Otherwise: NORMAL

## Project Outcome
Successfully demonstrated sensor data collection, MQTT communication and basic machine condition monitoring in a simulated environment.

## Project Type
Academic IoT Simulation Project

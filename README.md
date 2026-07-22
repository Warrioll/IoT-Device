# Remote Lighting Control System – Firmware

This repository contains the firmware for the IoT device used in the **Remote Lighting Control System**. The firmware is responsible for controlling the lighting hardware, reading data from connected components, and communicating with the backend via MQTT.

> **Note**
>
> This project was originally developed as part of a university engineering project and has since been further improved and refactored.

---

## Related Repositories

- 🔗 **Frontend:** [https://github.com/Warrioll/Remote-Lighting-Control-System-Frontend](#)
- 🔗 **Backend:** [https://github.com/Warrioll/Remote-Lighting-Control-System-Backend](#)

---

## Hardware Architecture



![Hardware Diagram](diagram.jpg)


---

## Hardware Overview

The system is built around a Wi-Fi-enabled microcontroller connected to lighting control modules and supporting electronic components. The device communicates with the backend using MQTT, enabling real-time monitoring and remote control through the web application.

---

## Hardware Components

- Microcontroller ESP32
- 5V Relay modules 
- Lighting elements
- Sensor ACS712
- Transistors PN2222
- Resistors 1kOhm, 10kOhm

---

## Technologies

- C++
- PlatformIO
- MQTT
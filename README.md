# MEE303: Mobile Robot & Remote Control System 🤖

*Read this in [Turkish (Türkçe)](README.tr.md)*

This repository contains the complete source code, hardware design documentation, and algorithms for an autonomous and remotely controlled mobile robot. Developed as part of the MEE303 Sensor Systems course, the robot is capable of navigating a 30cm-wide maze using real-time sensor processing and dynamic pathfinding algorithms.

## 🌟 Key Features

* **Autonomous Maze Navigation:** Implements custom `Flood Fill` (Breadth-First Search) and `Right-Hand Rule` algorithms to map and navigate unknown environments based on live sensor data.
* **TCP/IP Wi-Fi Communication:** Utilizes a Client-Server architecture between two ESP8266-01 modules to transmit custom-parsed serial data between the remote controller and the robot.
* **Smart PID Control:** Keeps the robot centered in narrow corridors using proportional-derivative logic on the ultrasonic and IR sensors.
* **Safe Logic Level Integration:** Features a custom-designed Voltage Level Shifter (Voltage Divider) to safely interface 5V logic (Arduino Nano) with 3.3V logic (ESP8266).

## 🛠️ Hardware Architecture

### Components Used
* **Primary Microcontroller:** Arduino Nano (Logic, sensor processing, motor control)
* **Wi-Fi / Comms Module:** ESP8266-01 (TCP Bouncer)
* **Sensors:** 
  * HC-SR04 (Ultrasonic - Front distance)
  * Sharp IR GP2Y0A41SK0F (Infrared - Side distances)
  * DHT11 (Temperature / Humidity data telemetry)
* **Actuation:** TT Motors driven by a TB6612FNG Module
* **Power Management:** LD1117V33 Voltage Regulator for the ESP8266

### Voltage Level Shifting (5V ↔ 3.3V)
Because the ESP8266 operates strictly at 3.3V, connecting the Arduino's 5V TX pin directly to it will damage the chip. We implemented a voltage divider using a `1kΩ` and `2kΩ` resistor:
`Arduino TX (5V) → [1kΩ] → ESP RX → [2kΩ] → GND` resulting in a safe `3.33V` logic level.

## 💻 Software Architecture (OOP)

The codebase is built using **C++** in **PlatformIO**, heavily utilizing Object-Oriented Programming (OOP) to maintain a clean architecture:
* `Communication.cpp`: Handles serial parsing and formatting for the TCP link.
* `Sensors.cpp`: Handles ADC reading, median-filtering (bubble sort) for Sharp IR sensors, and ultrasonic pulse timing.
* `Motors.cpp`: Modifies `Timer0` and `Timer2` Fast PWM registers directly for high-frequency motor control while safely preserving the default `millis()` functionality by using a correct prescaler.
* `FloodFill.cpp`: The core algorithm generating dynamic distance maps.

## 🚀 How to Flash & Build

1. **Prerequisites:** Install [VS Code](https://code.visualstudio.com/) and the [PlatformIO Extension](https://platformio.org/).
2. **Arduino Nano:**
   * Open the `Platformio_folder/arduino_nano` folder in PlatformIO.
   * Connect your Arduino Nano via USB.
   * Click **Upload**.
3. **ESP8266-01:**
   * Open the `Platformio_folder/esp-01` folder.
   * *Important:* Update the `ssid` and `password` variables in `src/main.cpp` to match your local network.
   * Connect the ESP8266 using an FTDI programmer.
   * Click **Upload**.

---
*Developed for MEE303 Sensor Systems*

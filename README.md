# 🏠 Smart Home Automation System using ESP32 and Blynk Cloud

An IoT-based Smart Home Automation System developed using **ESP32**, **Blynk Cloud**, **DHT22**, **LDR Sensor**, **LEDs**, and a **Buzzer**. The system automatically controls household appliances based on environmental conditions while providing real-time monitoring through the Blynk mobile application.

---

## 📖 Overview

This project demonstrates how IoT technologies can be used to create an intelligent home environment. The ESP32 continuously monitors room brightness, temperature, and humidity and automatically controls appliances according to predefined conditions.

The system also sends live sensor data and device status updates to the Blynk Cloud platform, enabling remote monitoring through a smartphone.

---

## ✨ Features

* Automatic room light control based on ambient brightness
* Automatic fan control based on temperature
* Real-time temperature monitoring
* Real-time humidity monitoring
* Mobile dashboard using Blynk Cloud
* Temperature alert using buzzer
* Wi-Fi enabled IoT solution
* Fully simulated and tested in Wokwi

---

## ⚙️ System Logic

### Light Automation

| Condition   | Action    |
| ----------- | --------- |
| Room Dark   | Light ON  |
| Room Bright | Light OFF |

### Fan Automation

| Condition          | Action  |
| ------------------ | ------- |
| Temperature > 30°C | Fan ON  |
| Temperature ≤ 30°C | Fan OFF |

### Alert System

| Condition          | Action     |
| ------------------ | ---------- |
| Temperature > 30°C | Buzzer ON  |
| Temperature ≤ 30°C | Buzzer OFF |

---

## 🛠 Hardware Components

| Component           | Quantity    |
| ------------------- | ----------- |
| ESP32 DevKit V1     | 1           |
| DHT22 Sensor        | 1           |
| LDR Sensor          | 1           |
| LED (Room Light)    | 1           |
| LED (Fan Indicator) | 1           |
| Buzzer              | 1           |
| 330Ω Resistors      | 2           |
| Jumper Wires        | As Required |

---

## 🔌 Circuit Connections

| Component         | ESP32 Pin |
| ----------------- | --------- |
| DHT22 Data        | GPIO 15   |
| LDR Analog Output | GPIO 34   |
| Room Light LED    | GPIO 2    |
| Fan LED           | GPIO 4    |
| Buzzer            | GPIO 5    |
| VCC               | 3.3V      |
| GND               | GND       |

---

## ☁️ Blynk Virtual Pins

| Datastream   | Virtual Pin |
| ------------ | ----------- |
| Temperature  | V0          |
| Humidity     | V1          |
| Light Status | V2          |
| Fan Status   | V3          |

---

## 📱 Blynk Dashboard

The mobile dashboard includes:

* Temperature Gauge
* Humidity Gauge
* Light Status Indicator
* Fan Status Indicator

The dashboard provides real-time monitoring of all sensor readings and appliance states.

---

## 🔄 Working Principle

1. ESP32 reads temperature and humidity from the DHT22 sensor.
2. ESP32 reads ambient light intensity from the LDR sensor.
3. If the room becomes dark, the light LED is turned ON.
4. If the room becomes bright, the light LED is turned OFF.
5. If temperature exceeds 30°C:

   * Fan LED turns ON
   * Buzzer activates
6. Sensor values and device status are transmitted to Blynk Cloud.
7. Users can monitor the system through the Blynk mobile application.

---

## 💻 Software Requirements

* Arduino IDE
* ESP32 Board Package
* Blynk Library
* DHT Sensor Library
* Adafruit Unified Sensor Library
* Wokwi Simulator

---

## 📂 Project Structure

```text
Smart-Home-Automation/
│
├── code/
│   └── smart_home_automation.ino
│
├── docs/
│   ├── project_report.pdf
│   └── screenshots/
│
├── circuit/
│   └── wiring_diagram.png
│
├── README.md
└── LICENSE
```

---

## 🚀 Getting Started

### 1. Clone Repository

```bash
git clone https://github.com/yourusername/smart-home-automation-esp32.git
```

### 2. Install Libraries

Install the following libraries through Arduino IDE:

* Blynk
* DHT Sensor Library
* Adafruit Unified Sensor

### 3. Configure Blynk

Replace the following credentials in the code:

```cpp
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"
```

### 4. Upload Code

Upload the sketch to the ESP32 board.

### 5. Run Simulation

Open the project in Wokwi and start the simulation.

---

## 🧪 Testing Results

✔ Light turns ON when room becomes dark

✔ Light turns OFF when room becomes bright

✔ Fan turns ON when temperature exceeds 30°C

✔ Fan turns OFF when temperature drops below 30°C

✔ Buzzer activates during high temperature conditions

✔ Sensor values successfully displayed on Blynk Dashboard

✔ Stable Wi-Fi and cloud communication

---

## 📈 Future Enhancements

* Replace LEDs with relay-controlled appliances
* Voice assistant integration (Google Assistant/Alexa)
* Mobile notifications for alerts
* Energy consumption monitoring
* AI-based predictive home automation
* Data logging and analytics dashboard

---

## 🎯 Applications

* Smart Homes
* Smart Offices
* Energy Management Systems
* Remote Environmental Monitoring
* IoT Education and Research

---

## 👨‍💻 Author

Developed as an IoT and Home Automation project using ESP32 and Blynk Cloud.

---

## 📜 License

This project is licensed under the MIT License.

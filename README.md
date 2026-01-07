# Simple-Temperature-and-Humidity-monitoring-with-MQTT

<p align="center">
  <img width="363" height="352" alt="image" src="https://github.com/user-attachments/assets/abc67185-7dda-4bbc-b0aa-b69083cc1871" />
</p>

To get this ready for your GitHub repository, here is the full content formatted specifically for a README.md file. You can copy the entire block below and paste it into your editor.

Markdown

# Simple Temperature and Humidity Monitoring with MQTT

<p align="center">
  <img width="363" height="352" alt="Project Diagram" src="https://github.com/user-attachments/assets/abc67185-7dda-4bbc-b0aa-b69083cc1871" />
</p>

## 📌 Project Overview
This project demonstrates an IoT-based environmental monitoring system using an **ESP32**. It reads data from a **DHT22** sensor, processes the information to classify environmental comfort levels, and displays the results on a **16x2 I2C LCD**. Additionally, the data is streamed to a cloud-based **MQTT Broker** (HiveMQ) for remote monitoring.



## 🚀 Features
* **Real-time Monitoring:** Continuous tracking of Temperature and Humidity.
* **Edge Classification:** Local logic categorizes data (e.g., "Cold", "Normal", "Hot") to provide immediate context.
* **Dual Output:** * **Local:** I2C LCD for physical monitoring.
    * **Cloud:** MQTT publishing for remote data logging.
* **Automatic Recovery:** Includes reconnection logic for both WiFi and MQTT services.

## 📊 Data Classification Logic
As a computer engineering student, I implemented basic data labeling on the device to interpret raw sensor values:

| Parameter | Range | Status |
| :--- | :--- | :--- |
| **Temperature** | < 20°C | Cold |
| | 20°C - 30°C | Normal |
| | > 30°C | Hot |
| **Humidity** | < 40% | Dry |
| | 40% - 70% | Comfort |
| | > 70% | Humid |

## 🛠️ Hardware Components (Simulated in Wokwi)
* **Microcontroller:** ESP32 DevKit V1
* **Sensor:** DHT22 (Temperature & Humidity)
* **Display:** LCD 16x2 with I2C Module
* **Protocol:** MQTT (Message Queuing Telemetry Transport)



## 📡 Connectivity Details
- **WiFi SSID:** `Wokwi-GUEST`
- **MQTT Broker:** `broker.hivemq.com`
- **Topics:** - `nathan/temp`: Publishes temperature values.
    - `nathan/humid`: Publishes humidity values.

## 💻 How to Run
1. Clone this repository or copy the source code.
2. Open the project in the [Wokwi Simulator](https://wokwi.com).
3. Ensure the following libraries are included in your `diagram.json` or Library Manager:
    - `DHT sensor library`
    - `PubSubClient`
    - `LiquidCrystal I2C`
4. Run the simulation and open the Serial Monitor to view connection status.

---
*Created as part of my Computer Engineering and Data Science learning journey.*
  

# 🌡️ Real-Time Temperature & Humidity Monitoring System (PSoC + MATLAB)

This project implements a **real-time temperature and humidity monitoring system** using the **DHT22 sensor** interfaced with the **CY8CKIT-050 PSoC board**. The system reads environmental data through the DHT22 sensor, displays it on an LCD, and transmits it to **MATLAB** over a serial (USB-UART) connection for **real-time plotting and analysis**.

---

## 🚀 Features

- 📟 **Real-Time Data Acquisition:** Reads live temperature and humidity data from the DHT22 sensor using the PSoC microcontroller.  
- 🔗 **Serial Communication:** Transmits formatted sensor data to MATLAB via a virtual COM port (USB-UART interface).  
- 📈 **Dynamic Visualization:** MATLAB script plots temperature and humidity values in real-time using animated line graphs.  
- ✅ **Checksum Verification:** Ensures accurate sensor readings by validating received data packets.  
- 💡 **LCD Display:** Displays temperature and humidity readings locally on the PSoC’s LCD module.

---

## 🧠 System Overview

DHT22 Sensor → PSoC (CY8CKIT-050) → USB-UART → MATLAB → Real-Time Graphs


The PSoC reads and processes data from the DHT22 sensor, displays it on the onboard LCD, and continuously sends it to MATLAB through the virtual COM port. MATLAB receives, parses, and plots the data in real-time.

---

## 🧰 Tech Stack

| Component | Technology Used |
|------------|----------------|
| Microcontroller | Cypress PSoC CY8CKIT-050 |
| Sensor | DHT22 (Temperature & Humidity) |
| Programming Language | C (PSoC Creator) |
| Visualization | MATLAB |
| Communication | USB-UART (Serial Port) |

---

## ⚙️ How It Works

1. **PSoC Setup:**
   - DHT22 sensor connected to a GPIO pin of CY8CKIT-050.
   - LCD module initialized for displaying sensor data.
   - USB-UART configured for serial communication with MATLAB.

2. **Firmware (main.c):**
   - Sends a start signal to DHT22 and receives data bits.
   - Computes temperature and humidity values.
   - Displays readings on LCD and transmits them as formatted strings (e.g., `T:25.6C H:60.2%`).

3. **MATLAB Script:**
   - Reads serial data from COM port (e.g., `COM4` at 9600 baud).
   - Parses incoming strings using regex.
   - Updates real-time plots for both temperature and humidity.

---

## 🖥️ Output Example

**PSoC LCD Display:**
Temp: 25.5C
Humi: 60.0%


**MATLAB Plot:**
- Upper Graph → Temperature vs Time  
- Lower Graph → Humidity vs Time  

---

## 🔌 Setup Instructions

1. **Hardware Connections:**
   - Connect DHT22 sensor data pin to the configured PSoC GPIO.
   - Connect PSoC CY8CKIT-050 to your PC via USB.

2. **PSoC Creator:**
   - Import and build the provided project.
   - Program the CY8CKIT-050 board.

3. **MATLAB:**
   - Update the COM port in the MATLAB script (e.g., `'COM4'`).
   - Run the script to start real-time plotting.

---

## 📊 Applications

- Smart home and IoT environment monitoring systems.  
- Real-time data logging and visualization for research.  
- Embedded system projects demonstrating sensor integration and communication.  


---

📘 *“Bridging the gap between hardware and data visualization through embedded intelligence.”*

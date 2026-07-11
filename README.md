# Battery Management System (BMS) using STM32

An automated, intelligent Battery Management System designed to ensure the safety, efficiency, and longevity of multi-cell battery packs commonly used in Electric Vehicles (EVs) and renewable energy storage systems. 

This firmware is built around the **STM32 Microcontroller** utilizing the Hardware Abstraction Layer (HAL) framework.

## 🛠️ Hardware Requirements
* **Microcontroller:** STM32 Series (ARM Cortex-M core)
* **Temperature Sensor:** LM35 Linear Temperature Sensor
* **Current Sensor:** ACS712 Hall-Effect Current Sensor (30A Version)
* **Safety/Gas Sensor:** MQ-2 Gas and Smoke Sensor
* **Display Interface:** 16x2 LCD with an I2C Backpack Module (PCF8574)

## ⚙️ Project Architecture & Features
* **Multi-Channel ADC Data Acquisition:** Configured an Analog-to-Digital Converter (ADC1) with 3 independent channels operating in sequential scan mode.
* **Telemetry Conversions:**
  * **Temperature Monitoring:** Converts raw ADC steps to Celsius based on an scaling factor of 10mV/°C.
  * **Current Sensing:** Uses the zero-current voltage offset (2.5V) and sensor sensitivity (66mV/A) to track dynamic charging and discharging states.
  * **Hazard Detection:** Constantly monitors battery gas output levels to prevent runaway thermal events.
* **I2C Protocol Communication:** Employs a custom 4-bit initialization sequence over the I2C bus to interface seamlessly with a remote LCD screen.

## 🚀 Future Roadmap
* Implement State-of-Charge (SoC) estimation algorithms (Coulomb Counting).
* Add active or passive cell balancing circuitry control.
* Integrate CAN-Bus or UART telemetry transmission for remote data logging.

# STM32 Based Battery Management System

## Description
Designed a Battery Management System using STM32F401RE in KiCad.

## Features
- Battery Voltage Monitoring
- Current Monitoring (ACS712)
- Temperature Monitoring (LM35)
- Gas Detection (MQ2)
- I2C Interface
- Buzzer Alarm
- LED Status Indication
- SWD Programming

## Software
- KiCad 10
- STM32CubeIDE

## Hardware
- STM32F401RE
- LM35
- ACS712
- MQ2
- LEDs
- Buzzer

## Files
- Schematic
- PCB Layout
  

# Real-Time Electric Vehicle Dashboard & ADAS Warning System

An Embedded Systems internship project developed at **Emertxe Information Technologies** using STM32, Embedded C, ultrasonic sensors, and UART communication.

## 1. Project Overview

This project focuses on developing a simulated Electric Vehicle (EV) monitoring system with Advanced Driver Assistance System (ADAS) features.

The system monitors vehicle parameters such as speed, battery State of Charge (SOC), acceleration, braking, and motor temperature. It also uses ultrasonic sensors to detect nearby obstacles and generate safety alerts.

The STM32 microcontroller handles sensor inputs, vehicle parameter processing, collision detection, and communication with a Python-based dashboard.

## 2. Key Features

- Real-time monitoring of vehicle speed, battery SOC, acceleration, braking, and motor temperature.
- Obstacle detection using HC-SR04 ultrasonic sensors.
- Forward Collision Warning (FCW) using distance and Time-to-Collision (TTC) calculations.
- Blind-Spot Detection using side ultrasonic sensors.
- UART communication for transferring vehicle data and ADAS alerts.
- Python dashboard for displaying vehicle parameters and warning information.
- Simulation and testing using PICSimLab.

## 3. Hardware and Software Used

| Component            | Description                   |
| -------------------- | ----------------------------- |
| Microcontroller      | STM32F103C8T6                 |
| Programming Language | Embedded C                    |
| Development IDE      | STM32CubeIDE                  |
| Ultrasonic Sensors   | HC-SR04                       |
| Communication        | UART                          |
| Dashboard            | Python                        |
| Simulation           | PICSimLab                     |
| Virtual COM Ports    | Virtual Serial Ports Emulator |

## 4. System Implementation

### A. Vehicle Parameter Monitoring

- Used STM32 GPIO and ADC peripherals to read vehicle parameter inputs.
- Processed acceleration, braking, battery SOC, and motor temperature values.
- Monitored vehicle speed and other parameters for dashboard display.

### B. Obstacle Detection

- Interfaced three HC-SR04 ultrasonic sensors for front, left, and right obstacle detection.
- Measured obstacle distances and compared them with predefined thresholds.
- Used the distance readings to identify potential collision risks.

### C. ADAS Warning Logic

- Implemented Time-to-Collision (TTC) calculations using obstacle distance and vehicle speed.
- Generated Forward Collision Warning (FCW) alerts based on collision risk.
- Used left and right sensor readings for Blind-Spot Detection.

### D. UART Communication

- Configured USART1 on STM32 for serial communication.
- Used a virtual COM port pair (COM1 and COM4) to establish serial communication.
- Transmitted vehicle parameters and ADAS alerts to a Python dashboard.

### E. Dashboard Development

- Developed a Python-based dashboard to display vehicle information.
- Displayed vehicle speed, battery SOC, motor temperature, and other EV parameters.
- Added visual indicators for ADAS alerts and vehicle status.

## 5. Project Screenshots

## 5. Project Screenshots

### 5.1 STM32CubeIDE – Pin Configuration

<p align="center">
  <img src="./images/stm32-pin-config.png" width="450" alt="STM32 Pin Configuration">
</p>

<p align="center"><em>STM32F103C8T6 GPIO and peripheral pin configuration.</em></p>

### 5.2 STM32CubeIDE – Clock Configuration

<p align="center">
  <img src="./images/clock-config.png" width="600" alt="STM32 Clock Configuration">
</p>

<p align="center"><em>System clock configuration at 72 MHz.</em></p>

### 5.3 PICSimLab Simulation Setup

<p align="center">
  <img src="./images/picsimlab.png" width="600" alt="PICSimLab Simulation Setup">
</p>

<p align="center"><em>STM32 simulation with vehicle inputs, ultrasonic sensors, LEDs and UART terminal.</em></p>

### 5.4 Virtual COM Port Connectivity

<p align="center">
  <img src="./images/virtual-serial-ports.png" width="650" alt="Virtual Serial Port Configuration">
</p>

<p align="center"><em>COM1–COM4 virtual serial port configuration for UART communication.</em></p>

### 5.5 EV ADAS Dashboard

<p align="center">
  <img src="./images/ev-adas-dashboard.png" width="700" alt="EV ADAS Dashboard">
</p>

<p align="center"><em>Python dashboard displaying vehicle parameters, battery status and ADAS alerts.</em></p>

### 5.5 Virtual Serial Port Configuration

<p align="center">
  <img src="./images/virtual-serial-ports.png" width="650" alt="Virtual Serial Ports">
</p>

<p align="center"><em>Virtual COM1–COM4 port configuration for UART communication.</em></p>

## 6. Project Outcome

Successfully developed and tested a simulated EV monitoring system that combines vehicle parameter monitoring, ultrasonic obstacle detection, ADAS warning logic, and UART-based communication with a Python dashboard.

The project provided practical experience in STM32 firmware development, peripheral interfacing, serial communication, and automotive embedded systems.

## 7. Skills Gained

- Embedded C Programming
- STM32 Microcontroller Programming
- STM32 HAL Peripherals
- GPIO and ADC Interfacing
- UART Communication
- Ultrasonic Sensor Interfacing
- Embedded System Simulation
- Basic Automotive ADAS Concepts

## 8. Internship Details

| Detail            | Information                                                |
| ----------------- | ---------------------------------------------------------- |
| Organization      | Emertxe Information Technologies                           |
| Internship Domain | Embedded Systems                                           |
| Start Date        | 2 June 2026                                                |
| End Date          | 3 July 2026                                                |
| Project           | Real-Time Electric Vehicle Dashboard & ADAS Warning System |

---

**Author:** Vivek 

**Domain:** Embedded Systems | Firmware Development | Automotive Electronics

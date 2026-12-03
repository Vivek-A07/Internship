# Internship – Embedded Systems

This repository contains the project completed during my Embedded Systems Internship at **Emertxe Information Technologies**.

## Project: Real-Time Electric Vehicle Dashboard & ADAS Warning System

### Overview

Developed a simulated Electric Vehicle (EV) monitoring system using STM32 to monitor vehicle parameters and generate driver safety alerts through ADAS features.

### Key Contributions

- Developed STM32 firmware in C to interface HC-SR04 ultrasonic sensors and detect nearby obstacles.
- Used UART communication to send vehicle speed, battery State of Charge (SOC), and motor data to a Python dashboard.
- Implemented distance-threshold logic and Time-to-Collision (TTC) calculations for Forward Collision Warning (FCW) and Blind-Spot Detection.
- Tested the system using PICSimLab simulation.

### Technologies Used

- **Programming:** Embedded C
- **Microcontroller:** STM32F103C8T6
- **IDE:** STM32CubeIDE
- **Communication:** UART
- **Sensors:** HC-SR04 Ultrasonic Sensor
- **Dashboard:** Python
- **Simulation:** PICSimLab
- **Serial Communication:** Virtual Serial Ports Emulator

### Project Screenshots

#### 1. PICSimLab Simulation Setup

STM32 simulation environment with vehicle parameter inputs, ultrasonic sensors, LEDs, and UART terminal.

![PICSimLab Setup](images/picsimlab-setup.png)

#### 2. EV ADAS Dashboard

Python dashboard displaying vehicle speed, battery SOC, motor parameters, and ADAS alerts.

![EV ADAS Dashboard](images/ev-adas-dashboard.png)

#### 3. STM32 Pin Configuration

STM32F103C8T6 pin configuration for sensor interfacing, GPIO, and UART communication.

![STM32 Pin Configuration](images/stm32-pin-config.png)

#### 4. Clock Configuration

STM32 clock configuration with a 72 MHz system clock and peripheral clock settings.

![Clock Configuration](images/clock-config.png)

#### 5. Virtual Serial Port Configuration

Configured a virtual COM1–COM4 port pair using Virtual Serial Ports Emulator for UART communication testing.

![Virtual Serial Ports](images/virtual-serial-ports.png)

### Project Outcome

Built a working simulation demonstrating real-time vehicle parameter monitoring and ADAS warning features using PICSimLab.

---

### Internship Details

- **Organization:** Emertxe Information Technologies
- **Domain:** Embedded Systems
- **Duration:** 2 June 2026 – 3 July 2026
- **Project:** Real-Time Electric Vehicle Dashboard & ADAS Warning System

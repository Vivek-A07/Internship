# Real-Time Electric Vehicle Dashboard & ADAS Warning System

**Embedded Systems Internship Project | Emertxe Information Technologies**

A simulated Electric Vehicle (EV) monitoring and Advanced Driver Assistance System (ADAS) developed using **STM32F103C8T6, Embedded C, STM32 HAL, HC-SR04 ultrasonic sensors, and Python**.

The system monitors vehicle parameters, detects nearby obstacles, generates collision and blind-spot warnings, and displays real-time information through a Python dashboard.

## 1. Project Overview

This project focuses on developing a simulated EV monitoring and ADAS warning system using the STM32F103C8T6 microcontroller.

The STM32 handles sensor interfacing, vehicle parameter calculations, ADAS processing, vehicle state management, and UART communication.

Three HC-SR04 ultrasonic sensors monitor front, left, and right obstacles. The firmware uses distance and vehicle speed to identify potential collision risks and generate appropriate alerts.

A Python dashboard receives vehicle information through UART and displays EV parameters and ADAS alerts in real time.

## 2. Key Features

**EV Monitoring**

- Accelerator and brake pedal monitoring using ADC.
- Vehicle speed calculation using an inertia model.
- Motor torque and power calculation.
- Battery SOC and driving range estimation.
- ECO, NORMAL, and SPORT driving modes.
- Regenerative braking simulation.

**ADAS Functionality**

- Front obstacle detection using HC-SR04 sensors.
- Forward Collision Warning (FCW).
- Time-to-Collision (TTC) calculation.
- Left and right Blind-Spot Detection.
- Alarm hysteresis for stable warning indications.

**Vehicle Safety**

- Five-state vehicle state machine.
- Fault detection and management.
- Alarm priority management.
- Motor PWM shutdown during critical faults.
- LED and buzzer warning indications.

**Communication and Dashboard**

- UART communication using USART1.
- DMA-based transmission and ring buffer reception.
- UART packet framing and CRC16 verification.
- Python-based real-time dashboard.
- ADAS bird-eye visualization.

## 3. Technology Stack

| Category             | Technologies                       |
| -------------------- | ---------------------------------- |
| Microcontroller      | STM32F103C8T6                      |
| Architecture         | ARM Cortex-M3                      |
| Programming Language | Embedded C                         |
| Framework            | STM32 HAL                          |
| IDE                  | STM32CubeIDE                       |
| Configuration        | STM32CubeMX                        |
| Simulation           | PICSimLab                          |
| Sensors              | HC-SR04, Potentiometers            |
| Peripherals          | GPIO, ADC, Timers, PWM, Interrupts |
| Communication        | UART, USART1, DMA                  |
| Protocol             | UART Packet Protocol, CRC16        |
| Dashboard            | Python 3                           |
| Libraries            | PySerial, Matplotlib               |

## 4. System Architecture

```text
          PICSimLab Simulation
                   |
          +--------+--------+
          |                 |
      Analog Inputs     Ultrasonic Sensors
          |             Front / Left / Right
         ADC                  GPIO
          |                   |
          +--------+----------+
                   |
             STM32F103C8T6
                   |
          +--------+--------+
          |                 |
      EV Controller     ADAS Engine
          |                 |
      Speed, Torque     Collision Detection
      Power, SOC        TTC Calculation
      Range, Modes      Blind-Spot Detection
      Regeneration
          |                 |
          +--------+--------+
                   |
          Vehicle State Machine
                   |
              Fault Manager
                   |
          +--------+--------+
          |        |        |
       Motor PWM  LEDs    Buzzer
                   |
               UART / DMA
                   |
           Python Dashboard
                   |
          EV Metrics & ADAS Alerts
```

## 5. Hardware Configuration

### ADC Inputs

| Channel  | Pin | Function          |
| -------- | --- | ----------------- |
| ADC1_IN0 | PA0 | Accelerator       |
| ADC1_IN1 | PA1 | Brake             |
| ADC1_IN2 | PA2 | Battery SOC       |
| ADC1_IN3 | PA3 | Motor Temperature |

The 12-bit ADC converts analog voltage into digital values ranging from 0 to 4095.

### Ultrasonic Sensor Connections

| Sensor | TRIG | ECHO | Purpose                    |
| ------ | ---- | ---- | -------------------------- |
| Front  | PB0  | PB1  | Collision Detection        |
| Left   | PB2  | PB3  | Left Blind-Spot Detection  |
| Right  | PB4  | PB5  | Right Blind-Spot Detection |

### Timer and Peripheral Configuration

| Peripheral    | Configuration | Purpose                 |
| ------------- | ------------- | ----------------------- |
| TIM1          | 10 ms         | EV control-loop tick    |
| TIM1 CH1      | 20 kHz PWM    | Motor drive output      |
| TIM2          | 1 MHz counter | Microsecond measurement |
| TIM3          | 100 ms        | Sensor scheduling       |
| TIM4 CH1      | PWM           | Buzzer                  |
| USART1        | 115200 baud   | UART communication      |
| GPIO PB8–PB11 | Output        | Status LEDs             |

## 6. Firmware Implementation

### A. Sensor Interfacing

- Configured ADC1 with four analog channels.
- Interfaced three HC-SR04 ultrasonic sensors.
- Generated 10 µs trigger pulses.
- Measured echo pulse width using TIM2.
- Implemented distance calculation and 30 ms timeout handling.

**Distance Calculation:**

```c
distance_cm = (pulse_us * 0.0343f) / 2.0f;
```

### B. EV Controller – `ev_control.c/.h`

- Speed calculation using a physics-based inertia model.
- Torque and motor power calculation.
- SOC estimation using energy integration.
- Driving range estimation.
- ECO, NORMAL, and SPORT torque scaling.
- Regenerative braking with maximum -80 Nm simulated torque.

### C. ADAS Engine – `adas.c/.h`

**Forward Collision Warning:**

| Condition                       | Alert    |
| ------------------------------- | -------- |
| Distance < 50 cm OR TTC < 3 s   | WARNING  |
| Distance < 20 cm OR TTC < 1.5 s | CRITICAL |

**TTC Calculation:**

```c
TTC = distance_m / relative_speed_mps;
```

**Blind-Spot Detection:**

- Monitors left and right obstacle distances.
- Activates alerts when distance is below 30 cm and vehicle speed exceeds 20 km/h.

**Alarm Hysteresis:**

- Uses three consecutive readings for alarm de-assertion.
- Provides approximately 300 ms hysteresis.

### D. Vehicle State Machine and Fault Manager

Implemented five vehicle states:

`PARKED → READY → DRIVING → REGEN → FAULT`

Supported fault conditions:

| Fault     | Description            |
| --------- | ---------------------- |
| FAULT_OT  | Motor Over-Temperature |
| FAULT_SOC | Low Battery SOC        |
| FAULT_COL | Critical Collision     |
| FAULT_SEN | Sensor Fault           |
| FAULT_COM | Communication Fault    |

Critical faults trigger the FAULT state and stop motor PWM. LEDs and buzzer indicate alarm priority levels.

### E. Timer-Based Scheduling

Implemented cooperative scheduling using timer interrupts.

- TIM1: 10 ms EV control-loop scheduling.
- TIM3: 100 ms ultrasonic sensor scheduling.
- Timer interrupts set software flags.
- Main loop executes the corresponding tasks.

### F. UART Communication

Configured USART1 at 115200 baud with DMA transmission and ring buffer reception.

| Packet ID | Description     |
| --------- | --------------- |
| 0x01      | EV Metrics      |
| 0x02      | ADAS Alerts     |
| 0x03      | Vehicle State   |
| 0x04      | Acknowledgement |

The protocol uses:

- Frame synchronization: `0xAA 0x55`
- Float32 data representation.
- CRC16 verification.
- Packet validation.

UART command shell supports vehicle mode changes, parameter updates, fault injection, fault clearing, and status requests.

## 7. Python Dashboard

Developed a Python dashboard using **PySerial and Matplotlib**.

Dashboard features:

- Speedometer (0–200 km/h).
- Battery SOC and estimated range.
- Motor power, temperature, and torque.
- Drive-mode indication.
- ADAS bird-eye view.
- Front, left, and right obstacle distances.
- TTC and blind-spot indicators.
- Collision warning and critical fault alerts.

Dashboard refresh rate: 10 Hz.

## 8. Simulation and Testing

The project uses PICSimLab to simulate the STM32 environment, analog inputs, ultrasonic sensors, LEDs, buzzer, and PWM outputs.

Virtual COM ports establish UART communication between the STM32 simulation and Python dashboard.

Testing covers:

- ADC and ultrasonic sensor accuracy.
- Collision and blind-spot detection.
- Vehicle state transitions.
- Over-temperature and low-SOC faults.
- Regenerative braking and drive modes.
- UART packet integrity and sensor timeout.
- Watchdog reset and fault recovery.
- Dashboard refresh performance.

## 9. Project Screenshots

### STM32CubeIDE – Pin Configuration
<p align="center">
  <img src="./images/stm32-pin-config.png" width="600" height="350" alt="STM32 Pin Configuration">
</p>

### Clock Configuration
<p align="center">
  <img src="./images/clock-config.png" width="600" height="350" alt="Clock Configuration">
</p>

### PICSimLab Simulation
<p align="center">
  <img src="./images/picsimlab.png" width="600" height="350" alt="PICSimLab Simulation">
</p>

### UART Communication
<p align="center">
  <img src="./images/virtual-serial-ports.png" width="600" height="350" alt="Virtual COM Port Configuration">
</p>

### Python EV ADAS Dashboard
<p align="center">
  <img src="./images/ev-adas-dashboard.png" width="600" height="350" alt="EV ADAS Dashboard">
</p>

## 10. Project Outcomes

- Gained practical experience in STM32 firmware development using Embedded C.
- Worked with GPIO, ADC, timers, interrupts, and PWM peripherals.
- Implemented ultrasonic sensor interfacing and ADAS warning logic.
- Developed EV control algorithms and vehicle state management.
- Implemented UART communication and DMA-based data transmission.
- Developed a Python dashboard for real-time vehicle monitoring.

## 11. Internship Details

| Detail          | Information                                  |
| --------------- | -------------------------------------------- |
| Organization    | Emertxe Information Technologies             |
| Domain          | Embedded Systems                             |
| Project         | Real-Time EV Dashboard & ADAS Warning System |
| Microcontroller | STM32F103C8T6                                |
| Tools           | STM32CubeIDE, PICSimLab                      |

---

**Author:** Vivek

**Domain:** Embedded Systems | Firmware Development | Automotive Embedded Systems

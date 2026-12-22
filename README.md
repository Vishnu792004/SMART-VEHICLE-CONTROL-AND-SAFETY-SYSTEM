# 🚗 STM32-Based Smart Vehicle Control and Monitoring System

## 👨‍💻 Author Details

**Vishnu A**

🎓 **B.E. – Electronics & Communication Engineering (ECE)**

📘 **Current Learning:** Embedded System Design

📢 **Specialization:** Embedded C | STM32 | ARM Cortex-M

🔗 **Connect With Me:** [LinkedIn](https://www.linkedin.com/in/vishnua2004/)

---

## 📌 About the Author

I am an Electronics & Communication Engineering graduate with a strong interest in **Embedded Systems, Microcontrollers, and Firmware Development.**

I enjoy developing practical hardware and software projects using microcontrollers such as **STM32, ESP32, and Arduino.**

This **STM32-Based Smart Vehicle Control and Monitoring System** is one of my practical embedded-system projects, developed using **STM32F407RE, Embedded C, and register-level programming.**

I am continuously improving my skills in **Embedded C, ARM Cortex-M, peripheral interfacing, communication protocols, and embedded system design.**

---

## 📌 Project Overview

The **STM32-Based Smart Vehicle Control and Monitoring System** is an STM32-based vehicle automation project designed to provide **vehicle control, automatic headlight operation, and road vibration monitoring.**

The system uses an **STM32F407RE microcontroller** as the main controller.

Vehicle movement is controlled through **Bluetooth communication using USART2.** The system receives commands to move the vehicle forward, backward, left, and right.

An **ADXL345 accelerometer** monitors road vibrations and detects speed breakers based on predefined acceleration thresholds.

When a speed breaker is detected, the system automatically reduces the vehicle speed using **PWM control** and displays a **"GO SLOW"** message on the LCD.

An **LDR sensor** monitors ambient light conditions and automatically controls the vehicle headlights.

---

## 🎯 Objectives

- Develop a smart vehicle control system using STM32.
- Control vehicle movement through Bluetooth communication.
- Implement forward, backward, left, and right movements.
- Control motor speed using PWM.
- Detect speed breakers using an ADXL345 accelerometer.
- Automatically reduce vehicle speed during speed breaker detection.
- Control headlights automatically using an LDR sensor.
- Monitor vehicle status using a 20×4 LCD.
- Implement register-level peripheral programming.
- Improve vehicle automation and monitoring.

---

## ⚙️ System Operation

### System Architecture

```text
             Bluetooth
                 |
                 v
          STM32F407RE
          Main Controller
                 |
      +----------+-----------+
      |          |           |
      v          v           v
   USART2      I2C1         ADC1
      |          |           |
      v          v           v
   Bluetooth   ADXL345      LDR
   Commands    Sensor       Sensor
      |          |           |
      v          v           v
   Vehicle    Speed       Automatic
   Control   Detection    Headlights
      |
      v
   PWM - TIM2
      |
      v
   L298N Motor Driver
      |
      v
   DC Motors

          STM32F407RE
                 |
                 v
              20×4 LCD
          Status Monitoring
```

---

## 🔄 Working Principle

### 1. System Initialization

During startup, the STM32F407RE initializes the required peripherals.

- GPIO configuration.
- USART2 initialization.
- ADC1 initialization.
- I2C1 initialization.
- TIM2 PWM initialization.
- SysTick timer initialization.
- LCD initialization.
- ADXL345 initialization.

After initialization, the system enters the normal operating condition.

### 2. Bluetooth Vehicle Control

The Bluetooth module communicates with the STM32 through **USART2 serial communication.**

The controller receives commands and performs the corresponding vehicle movement.

| Command | Vehicle Operation |
|:---:|---|
| `s` | Active Mode |
| `d` | Standby Mode |
| `0` | Stop |
| `1` | Turn Right |
| `2` | Move Forward |
| `3` | Turn Left |
| `4` | Move Backward |

### 3. Motor Speed Control

The system uses **TIM2 PWM channels** to control the speed of the DC motors.

- PA0 – TIM2 Channel 1.
- PA1 – TIM2 Channel 2.
- PWM controls motor speed.
- L298N controls motor direction.

The motor speed is gradually increased or decreased based on the target speed.

### 4. Speed Breaker Detection

The **ADXL345 accelerometer** continuously monitors road vibrations.

When the measured acceleration magnitude exceeds the predefined threshold:

- The system identifies a speed breaker condition.
- The LCD displays **"GO SLOW".**
- The target motor speed is reduced.
- PWM duty cycle is adjusted to reduce vehicle speed.

During normal road conditions, the LCD displays **"SMOOTH".**

### 5. Automatic Headlight Control

The **LDR sensor** monitors the surrounding light intensity.

The STM32 reads the analog value through **ADC1**.

- When the ADC value reaches the configured threshold, the headlight is switched ON.
- When the ADC value is below the threshold, the headlight is switched OFF.

This provides automatic headlight operation based on ambient light conditions.

### 6. LCD Monitoring

A **20×4 I2C LCD** is used to display vehicle information.

It displays the operating status and road condition.

Example messages:

- **SMOOTH**
- **GO SLOW**

---

## 🔌 Hardware Components

| Component | Purpose |
|---|---|
| STM32F407RE | Main Microcontroller |
| Bluetooth Module | Wireless Vehicle Control |
| ADXL345 | Accelerometer / Vibration Detection |
| LDR Sensor | Ambient Light Detection |
| L298N | DC Motor Driver |
| DC Motors | Vehicle Movement |
| 20×4 I2C LCD | Status Display |
| Power Supply | System Power |
| Jumper Wires | Hardware Connections |

---

## 💻 Software & Technologies

- **Embedded C**
- **STM32F407RE**
- **ARM Cortex-M4**
- **Register-Level Programming**
- **GPIO Configuration**
- **UART / USART Communication**
- **I2C Communication**
- **ADC**
- **PWM Generation**
- **SysTick Timer**
- **Interrupt Handling**
- **STM32CubeIDE**
- **STM32CubeProgrammer**
- **ST-LINK**

---

## 📍 STM32 Pin Configuration

| Component | STM32 Pin | Function |
|---|---|---|
| Bluetooth TX | PA3 | USART2 RX |
| Bluetooth RX | PA2 | USART2 TX |
| PWM Motor 1 | PA0 | TIM2 CH1 |
| PWM Motor 2 | PA1 | TIM2 CH2 |
| Motor 1 Input 1 | PB0 | GPIO Output |
| Motor 1 Input 2 | PB1 | GPIO Output |
| Motor 2 Input 1 | PB10 | GPIO Output |
| Motor 2 Input 2 | PB11 | GPIO Output |
| Headlight | PC1 | GPIO Output |
| Indicator 1 | PC12 | GPIO Output |
| Indicator 2 | PC13 | GPIO Output |
| LDR Sensor | PA4 | ADC1 Input |
| LCD | PB6 / PB7 | I2C1 |
| ADXL345 | I2C Interface | Accelerometer |

---

## 🚦 Emergency / Vehicle Control Flow

```text
              START
                |
                v
        Initialize STM32
                |
                v
       Initialize Peripherals
                |
                v
        System Ready
                |
                v
       Receive Bluetooth
            Command
                |
                v
        Process Command
                |
       +--------+--------+
       |        |        |
       v        v        v
    Forward   Backward  Left/Right
       |        |        |
       +--------+--------+
                |
                v
          Control Motors
                |
                v
       Read Accelerometer
                |
                v
       Speed Breaker ?
          /         \
        YES          NO
         |            |
         v            v
      GO SLOW       SMOOTH
         |            |
         v            v
     Reduce PWM   Normal Speed
         |            |
         +------+-----+
                |
                v
       Check LDR Sensor
                |
                v
       Automatic Headlight
                |
                v
         Update LCD
                |
                v
        Repeat Process
```

---

## ⭐ Key Features

- 🚗 **Bluetooth-Based Vehicle Control**
- ⚙️ **PWM-Based Motor Speed Control**
- 📡 **ADXL345 Accelerometer Interfacing**
- 🚧 **Speed Breaker Detection**
- 🐢 **Automatic Speed Reduction**
- 💡 **Automatic Headlight Control**
- 📟 **20×4 LCD Monitoring**
- 🔌 **Register-Level Programming**
- ⏱️ **SysTick-Based Periodic Operations**
- 🔄 **UART and I2C Communication**

---

## 🧠 Skills Demonstrated

This project helped demonstrate practical experience in:

- Embedded C Programming
- STM32 Microcontroller Programming
- ARM Cortex-M Architecture
- GPIO Configuration
- Register-Level Programming
- UART / USART Communication
- I2C Communication
- ADC Configuration
- PWM Generation
- Timer Configuration
- Interrupt Handling
- Sensor Interfacing
- DC Motor Control
- Hardware Interfacing
- Debugging and Troubleshooting

---

## 🚀 Future Improvements

The project can be further enhanced by adding:

- GPS-Based Vehicle Tracking
- IoT-Based Vehicle Monitoring
- Obstacle Detection
- Automatic Braking Assistance
- Mobile Application Integration
- Wireless Data Monitoring
- Advanced Driver Assistance Features
- Real-Time Vehicle Status Monitoring

---

## 👨‍💻 Developer

**Vishnu A**

**B.E. – Electronics & Communication Engineering (ECE)**

**Embedded Systems | STM32 | ARM Cortex-M | Embedded C**

🔗 **LinkedIn:** [Connect With Me](https://www.linkedin.com/in/vishnua2004/)

---

## ⭐ Project Purpose

The main purpose of this project is to develop a **smart vehicle control and monitoring system** using embedded-system technology.

It demonstrates the practical implementation of **STM32F407RE, Embedded C, register-level programming, sensor interfacing, UART, I2C, ADC, and PWM.**

The project combines vehicle automation, speed breaker detection, automatic headlight control, and motor speed management into a single embedded application.

---

## 📜 License

**Copyright © 2026 Vishnu A**

This project is intended for educational and learning purposes.

Please provide appropriate credit to the original author when reusing or modifying this project.

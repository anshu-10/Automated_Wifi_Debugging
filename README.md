# Self-Recovering Network Infrastructure
### Automated Router Diagnosis and Recovery System

<p align="center">
  <img src="https://img.shields.io/badge/ESP32-Microcontroller-blue?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Raspberry%20Pi-Pico-green?style=for-the-badge" />
  <img src="https://img.shields.io/badge/MicroPython-Firmware-yellow?style=for-the-badge" />
  <img src="https://img.shields.io/badge/IoT-ThingSpeak-orange?style=for-the-badge" />
</p>

## Overview

Self-Recovering Network Infrastructure is an embedded IoT-based system designed to automatically detect internet connectivity failures and restore network access by restarting the router without human intervention.

The system uses an **ESP32** for continuous network monitoring and a **Raspberry Pi Pico** for relay-based router power control.

When a genuine connectivity failure is detected, the system initiates a controlled router restart. A mutual watchdog mechanism between both microcontrollers improves system reliability by allowing either controller to recover the other in case of a hardware or firmware hang.

The system also integrates with the ThingSpeak cloud platform to record network failure events and router restart attempts.

## Key Features

- **Automatic Network Monitoring:** Continuously checks internet connectivity using multiple verification targets.
- **Intelligent Failure Detection:** Uses multiple connectivity checks to reduce false-positive failure detection.
- **Automatic Router Recovery:** Triggers a relay to power-cycle the router when a genuine failure is detected.
- **Mutual Watchdog Mechanism:** ESP32 and Raspberry Pi Pico can independently reset each other.
- **Cloud Monitoring:** Logs failure events and restart attempts through ThingSpeak.
- **Custom PCB:** Integrates the controllers, power circuitry and relay into a compact hardware design.
- **Plug-and-Play Design:** Stage II introduces an enclosure and barrel-jack connections without requiring the router adapter cable to be cut.

## System Architecture

The system follows a dual-microcontroller architecture.

| Component | Responsibility |
|---|---|
| ESP32 | Internet monitoring, connectivity diagnosis and cloud communication |
| Raspberry Pi Pico | Relay control and router power cycling |
| UART | Communication between both microcontrollers |
| Mutual Watchdog | Recovery when either controller becomes unresponsive |
| Relay Module | Controls router power supply |
| ThingSpeak | Cloud-based monitoring and event logging |

### System Workflow

1. **Initialization:** Both microcontrollers start and initialize their respective hardware.
2. **Network Monitoring:** ESP32 continuously checks internet connectivity.
3. **Failure Detection:** Multiple verification checks are performed to identify genuine connectivity failures.
4. **Recovery:** ESP32 communicates with the Raspberry Pi Pico through UART.
5. **Router Restart:** Pico activates the relay to power-cycle the router.
6. **Cloud Logging:** Failure events and restart attempts are recorded on ThingSpeak.
7. **System Restoration:** Network monitoring resumes after the recovery process.

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 | Primary network monitoring controller |
| Raspberry Pi Pico (RP2040) | Relay and recovery controller |
| Relay Module | Router power control |
| RECOM R78K5.0-2.0 | Regulated 5V power supply |
| Custom PCB | Hardware integration |
| LEDs | System and relay status indication |
| PC817 Optocoupler | Electrical isolation |

## Hardware Implementation

The project was developed in two stages.

### Stage I - Initial Prototype

- Breadboard-based implementation.
- Manual integration with the router power adapter.
- Basic network failure detection.
- Serial monitor-based debugging.
- Initial relay-based router recovery.

### Stage II - Improved Hardware Design

- Custom PCB development.
- Dual-controller mutual watchdog mechanism.
- ThingSpeak cloud dashboard integration.
- Integrated power regulation using RECOM converter.
- Fuse-based protection.
- Enclosure design for a compact implementation.
- Plug-and-play router power connections.

### Stage I vs Stage II

| Feature | Stage I | Stage II |
|---|---|---|
| Hardware | Breadboard | Custom PCB |
| Controller Recovery | Limited | Mutual Watchdog |
| Monitoring | Serial Monitor | ThingSpeak Dashboard |
| Power Regulation | Adjustable Buck Converter | Fixed 5V RECOM |
| Router Connection | Modified Adapter Cable | Plug-and-Play |
| Protection | Basic | Added Fuse |
| Enclosure | Not Available | Designed Enclosure |

## Cloud Monitoring - ThingSpeak

ThingSpeak is integrated to monitor system activity and record recovery events.

The dashboard provides:

- Router restart count.
- Action timeline.
- System activity status.
- Failure and recovery event monitoring.

## PCB and Hardware Design

The second-stage implementation includes a custom PCB integrating the ESP32, Raspberry Pi Pico, relay module, power regulation and protection circuitry.

The enclosure was designed to provide a compact and organized hardware assembly.

## Patent Application

**Title:** A System for Detecting and Resolving Router Failures Within a Network

**Application Number:** 202621023217

**Application Type:** Ordinary Application

**Filing Date:** 26 February 2026

**Status:** Patent application filed.

## Project Documentation

The following documents provide additional technical information:

- **Project Report:** `Report.pdf`
- **Project Presentation:** `Powerpoint_Presentation.pptx`

## Future Scope

- Multi-router monitoring and recovery.
- Bluetooth-based mobile monitoring dashboard.
- SMS and email notifications.
- Improved surge protection.
- Expanded network diagnostics.

## Technologies Used

- Embedded Systems
- ESP32
- Raspberry Pi Pico (RP2040)
- MicroPython
- UART Communication
- IoT
- ThingSpeak Cloud
- PCB Design
- Relay-Based Automation

---

**Project:** Self-Recovering Network Infrastructure

**Department:** Electronics and Communication Engineering

**Institution:** Shri Ramdeobaba College of Engineering and Management, Nagpur

**Project Team:**
- Advait Jog
- Aditya Suryawanshi
- Anshu Jamare
- Shivansh Jais

**Project Guide:** Dr. P. R. Selokar

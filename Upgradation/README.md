# Project Upgradation – Self-Recovering Network Infrastructure

## Overview

This directory contains the upgraded implementation of the Self-Recovering Network Infrastructure project, developed as an extension of the initial 7th-semester implementation.

The upgraded version improves system reliability, fault detection, controller communication, automated recovery and remote monitoring through a dual-microcontroller architecture.

## Upgraded Components

### 1. ESP32 Firmware
- Multi-target internet connectivity monitoring using Google DNS, Quad9 and Cloudflare.
- UART-based communication and heartbeat monitoring with Raspberry Pi Pico.
- Hardware reset support for the Pico controller.
- Automated router recovery with configurable failure thresholds.
- 90-second boot grace period.
- ISP back-off mechanism after repeated unsuccessful recovery attempts.
- ThingSpeak integration for cloud telemetry.
- Non-blocking Wi-Fi reconnection logic.

### 2. Raspberry Pi Pico Firmware
- UART communication with ESP32.
- Controller heartbeat monitoring.
- Hardware reset support for ESP32.
- Relay-based router power cycling.
- LED-based system status indication.
- Reboot cooldown and recovery management.

## Technology Stack

- ESP32
- Raspberry Pi Pico
- Embedded C++
- MicroPython
- UART Communication
- GPIO and Hardware Watchdog
- Relay-based Power Control
- ThingSpeak IoT Platform

## Project Documentation

The Documents directory contains the final project thesis, research paper, firmware documentation and presentation.

## Development History

| Version | Description |
|---|---|
| Base Version | Initial router diagnosis and automated reboot implementation |
| Upgraded Version | Enhanced fault recovery, heartbeat monitoring, hardware reset and cloud telemetry |

**Patent Application:** 202621023217 A  
**Publication Date:** 17 April 2026

**Project Contributor:** Anshu Jamare

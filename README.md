# Smart Wearable Migraine Relief Band

A hardware and firmware prototype for a wearable migraine relief system that combines controlled heat therapy and vibration stimulation. The project targets a compact ESP32-based implementation with mobile control through Blynk and a custom mechanical headband enclosure.

## Project Render

Add the provided render image as `images/device-render.png` to display it here.

![Smart Wearable Migraine Relief Band Render](images/device-render.png)

## Executive Summary

This repository contains:

- Embedded firmware for ESP32 with Wi-Fi and Blynk integration.
- A 3D-printable mechanical model for the wearable structure.
- A project update report documenting architecture, safety goals, and planned development milestones.

The current implementation demonstrates core actuator control and basic runtime safety logic suitable for prototyping, bench validation, and iterative hardware refinement.

## Repository Structure

- `3D Model/Migrain Massager.STL`: 3D model of the wearable band component.
- `sketch_mar28a/sketch_mar28a.ino`: ESP32 firmware controlling heater and vibration motor outputs.
- `circuit_crafters_project_update_report.docx`: Project status and design overview report.
- `images/`: Project images and visual documentation assets.

## System Overview

The system is designed around a wearable therapeutic band that applies:

- Localized heating for muscle relaxation.
- Vibration stimulation for pain modulation.

### Functional Blocks

- Power source: rechargeable Li-ion battery architecture (as described in report).
- Controller: ESP32 (PWM-capable, Wi-Fi enabled).
- Actuators:
  - Heating module (PWM-controlled output)
  - Vibration motor channel (discrete intensity levels)
- Mobile interface: Blynk virtual pins for remote adjustment.

## Firmware Implementation Details

Firmware file: `sketch_mar28a/sketch_mar28a.ino`

### Libraries and Platform

- `WiFi.h`
- `BlynkSimpleEsp32.h`
- ESP32 LEDC PWM API (`ledcAttach`, `ledcWrite`)

### Pin Mapping

- Heater output pin: GPIO 32
- Motor output pin: GPIO 33

### Control Model

- Blynk `V0`: Heater power command (0 to upper-clamped value).
- Blynk `V1`: Vibration level command (0 to 4 mapped to fixed PWM values).

Motor level mapping:

- 0 -> 0 (OFF)
- 1 -> 190 (low)
- 2 -> 210 (medium)
- 3 -> 230 (high)
- 4 -> 255 (max)

### Safety Logic Present in Code

- Heater auto-shutdown timeout: 5 minutes (`HEATER_TIMEOUT_MS = 300000`).
- On timeout:
  - Heater PWM is set to zero.
  - Blynk `V0` is reset to zero.
  - Safety message is printed to serial log.

### Runtime Behavior

- On boot:
  - Serial initializes at 115200 baud.
  - PWM channels are attached and initialized to 0.
  - Device connects to Blynk cloud.
- Main loop continuously services:
  - `Blynk.run()` for cloud/app events.
  - `timer.run()` for periodic safety checks.

## Important Security and Safety Notes

The current firmware includes hardcoded network and cloud credentials. This is acceptable only for early prototyping and should be removed before public sharing, production use, or deployment.

Recommended immediate actions:

- Move secrets to a local, ignored configuration header.
- Regenerate Blynk auth token if this repository has ever been shared.
- Use a dedicated test Wi-Fi network for lab devices.
- Add physical thermal cutoff and overcurrent protection in hardware.

## Hardware Architecture (from Project Report)

The project report describes the intended power and control chain:

1. 3.7V Li-ion battery (1500mAh)
2. Charging/protection stage (TP4056)
3. Voltage boost stage (MT3608 to 5V rail)
4. ESP32 control layer
5. Driver/switch stage (MOSFET/TIP122 variants in report notes)
6. Heating module and vibration motors

## Mechanical Model

3D asset:

- `3D Model/Migrain Massager.STL`

Notes:

- The STL appears in ASCII format and is suitable for common slicers.
- Validate fit, pressure points, and ventilation before prolonged wear.
- Confirm tolerances against real component dimensions prior to final print.

## Getting Started

### 1. Development Environment

Install:

- Arduino IDE 2.x or PlatformIO
- ESP32 board support package
- Blynk library for ESP32

### 2. Firmware Configuration

In firmware source:

- Set Blynk template ID and template name.
- Set valid Blynk auth token.
- Set local Wi-Fi SSID and password.

### 3. Flash Procedure

1. Connect ESP32 via USB.
2. Select correct board and COM port.
3. Compile and upload firmware.
4. Open serial monitor at 115200 baud.
5. Verify Blynk connection and actuator responses.

### 4. Blynk App Setup

Create controls:

- Slider on `V0` for heater power.
- Slider or segmented control on `V1` for motor level (0 to 4).

## Validation Checklist

Use this checklist during bench testing:

- Device boots and connects to Wi-Fi.
- Blynk controls update both channels correctly.
- Heater turns off automatically after timeout window.
- Motor levels map to expected vibration intensity.
- No abnormal heating around drivers and wiring.
- Battery and boost stage remain within safe operating limits.

## Known Gaps and Next Improvements

Current firmware and documents indicate the following future work:

- Add closed-loop temperature sensing and control.
- Implement hard upper thermal threshold shutdown (for example around 45 C).
- Add fault states for sensor disconnect and overcurrent.
- Separate debug, lab, and production build configurations.
- Add PCB-level protection and enclosure thermal management validation.

## Professional Documentation Recommendations

To support handoff, certification prep, or team collaboration, add:

- Schematic and wiring diagram (PDF/PNG).
- Bill of Materials with part numbers and sourcing.
- Calibration and thermal test records.
- Risk assessment and mitigation matrix.
- User operation and contraindication guide.

## Project Status

Based on repository contents and report text:

- Mechanical concept: present (STL available).
- Firmware prototype: present (Blynk + PWM control running).
- Safety baseline: partial (time-based shutdown implemented).
- Thermal closed-loop control: pending.
- End-to-end integrated prototype validation: pending.

## License

No explicit license file is currently present in this repository.

If this project will be shared publicly, add a license file and define reuse terms.

## Acknowledgment

This repository reflects an active prototype stage for a wearable therapeutic device. All testing should be conducted with careful thermal and electrical safety practices.

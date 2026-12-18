### [Assistive Haptic Headband](https://github.com/Devaughn-Henry/Assistive-Haptic-Headband)

A wearable obstacle detection system using time-of-flight sensors and directional haptic feedback for individuals with visual impairments.

## Overview

The Assistive Haptic Headband is an embedded systems project designed to detect obstacles at head level and communicate their proximity through directional vibration.

Three time-of-flight sensors monitor the surrounding environment in different directions. The microcontroller processes distance measurements and adjusts the intensity of vibration motors based on the proximity of detected obstacles.

## Project Objectives

- Detect head-level obstacles.
- Provide directional haptic feedback.
- Integrate multiple sensors and motor drivers through I2C communication.
- Develop a compact and wearable electronic system.
- Evaluate obstacle detection performance.

## System Architecture

```mermaid
flowchart TD
    A[5V Portable Power Supply] --> B[Microcontroller]
    B <--> C[PCA9548A I2C Multiplexer]

    C <-->|CH0| D[Left VL53L1X]
    C <-->|CH1| E[Center VL53L1X]
    C <-->|CH2| F[Right VL53L1X]

    C -->|CH3| G[Left DRV2605L]
    C -->|CH4| H[Center DRV2605L]
    C -->|CH5| I[Right DRV2605L]

    G --> J[Left Vibration Motor]
    H --> K[Center Vibration Motor]
    I --> L[Right Vibration Motor]
```

## Hardware

| Component | Quantity | Function |
|---|---:|---|
| Arduino Nano ESP32 | 1 | Microcontroller |
| VL53L1X | 3 | Time-of-flight distance sensing |
| PCA9548A | 1 | I2C multiplexing |
| DRV2605L | 3 | Haptic motor control |
| Coin vibration motor | 3 | Directional haptic feedback |
| 10,000 mAh USB power bank | 1 | Portable power supply |
| 16 mm latching switch | 1 | Power control |
| TPU headband | 1 | Wearable structure |
| Electronics enclosure | 1 | Component housing |

## I2C Configuration

| Device | Address |
|---|---|
| PCA9548A | `0x70` |
| VL53L1X | `0x29` |
| DRV2605L | `0x5A` |

The PCA9548A multiplexer enables communication with multiple devices that share identical I2C addresses by isolating them on independent channels.

### Channel Mapping

| Channel | Component | Direction |
|---|---|---|
| CH0 | VL53L1X | Left |
| CH1 | VL53L1X | Center |
| CH2 | VL53L1X | Right |
| CH3 | DRV2605L | Left |
| CH4 | DRV2605L | Center |
| CH5 | DRV2605L | Right |

## Operating Principle

1. Select the corresponding distance sensor through the I2C multiplexer.
2. Measure the distance to nearby objects.
3. Evaluate the measurement against the detection threshold.
4. Calculate the corresponding vibration intensity.
5. Select and activate the appropriate haptic motor driver.
6. Repeat the process across all three directions.

Vibration intensity increases as the distance between the sensor and an obstacle decreases. Objects outside the configured detection range produce no vibration.

## Firmware

The firmware is written in C++ using the Arduino framework and handles sensor communication, distance processing, haptic feedback, and error recovery.

### Configuration

| Parameter | Value |
|---|---|
| Detection cutoff | 1,050 mm |
| Minimum distance clamp | 60 mm |
| Maximum accepted distance | 4,000 mm |
| I2C frequency | 25 kHz |
| Serial baud rate | 115200 |
| Loop delay | 80 ms |
| Sensor timeout | 1,000 ms |
| Haptic control mode | Real-Time Playback |
| Vibration amplitude | 0–127 |

### Features

- Independent sensor and motor driver channels
- Linear distance-to-vibration mapping
- Directional obstacle detection
- Sensor timeout handling
- Automatic sensor reinitialization
- Serial monitoring and diagnostics

### Dependencies

- Wire
- Adafruit VL53L1X
- Adafruit DRV2605
- Adafruit BusIO

[View source code](firmware/)

## Mechanical Design

The mechanical design consists of a flexible TPU headband and a custom electronics enclosure.

### Design Specifications

| Parameter | Dimension |
|---|---|
| Headband diameter | 8.3 in |
| Headband cross-section height | 18 mm |
| Headband cross-section width | 13.5 mm |
| Electronics enclosure footprint | 70 × 90 mm |
| Electronics enclosure base height | 29 mm |

### Design Considerations

- Sensor placement and orientation
- Weight distribution
- Wearability and comfort
- Cable management
- Component accessibility
- Flexibility and durability
- Hardware maintenance

[View CAD files](cad/)

## Testing

Testing focuses on individual component functionality, multi-device communication, directional distance measurements, and vibration response.

- Single-sensor integration
- Haptic motor driver integration
- I2C multiplexer communication
- Multi-sensor distance measurements
- Directional haptic feedback
- Distance-to-amplitude mapping
- Sensor error handling
- System performance evaluation

[View testing documentation](testing/)

## Tools & Technologies

### Programming & Embedded Systems

- C/C++
- Arduino IDE
- ESP32
- I2C communication
- Embedded systems
- Serial debugging

### Electronics & Instrumentation

- Time-of-flight distance sensors
- Haptic motor drivers
- Digital multimeters
- Circuit prototyping
- Soldering
- Electronic troubleshooting

### Mechanical Engineering

- Autodesk Inventor
- Computer-aided design
- 3D printing
- TPU prototyping
- Electronics enclosure design

## Repository Structure

| Directory | Description |
|---|---|
| [firmware/](firmware/) | Source code and software documentation |
| [hardware/](hardware/) | Hardware specifications and configuration |
| [schematics/](schematics/) | Electrical schematics and wiring diagrams |
| [cad/](cad/) | Mechanical designs and 3D models |
| [docs/](docs/) | Engineering and research documentation |
| [testing/](testing/) | Test procedures and experimental results |
| [images/](images/) | Prototype photographs |
| [presentation/](presentation/) | Science fair presentation materials |
| [BOM.md](BOM.md) | Bill of materials |

## Limitations

This project is an experimental engineering prototype and is not intended to replace established mobility aids.

## Author

**DeVaughn Henry**

Computer Engineering | University of Central Florida

[LinkedIn](https://www.linkedin.com/in/devaughn-henry-1428a4351/)

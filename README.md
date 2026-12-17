
# Assistive Haptic Headband

A wearable obstacle detection system using time-of-flight sensors and directional haptic feedback.

## Overview

The Assistive Haptic Headband is an embedded systems project designed to explore head-level obstacle detection for individuals with visual impairments.

The system uses three distance sensors positioned in different directions to detect nearby obstacles. An ESP32 processes the sensor measurements and controls vibration motors to provide directional feedback.

## Project Objectives

- Detect obstacles at head level.
- Provide directional feedback without relying on audio.
- Integrate multiple I2C sensors and haptic motor drivers.
- Develop a wearable, compact hardware design.
- Evaluate sensor performance and response latency.

## System Architecture

```mermaid
flowchart TD
    A[5V Power Supply] --> B[Arduino Nano ESP32]
    B <--> C[PCA9548A I2C Multiplexer]
    C <--> D[Left VL53L1X]
    C <--> E[Center VL53L1X]
    C <--> F[Right VL53L1X]
    C --> G[Left DRV2605L]
    C --> H[Center DRV2605L]
    C --> I[Right DRV2605L]
    G --> J[Left Vibration Motor]
    H --> K[Center Vibration Motor]
    I --> L[Right Vibration Motor]
```

## Hardware

| Component | Quantity | Function |
|---|---:|---|
| Arduino Nano ESP32 | 1 | Microcontroller |
| VL53L1X | 3 | Time-of-flight distance sensing |
| PCA9548A | 1 | I2C channel multiplexing |
| DRV2605L | 3 | Haptic motor control |
| Coin vibration motor | 3 | Directional feedback |
| 10,000 mAh USB power bank | 1 | Portable power supply |
| 16 mm latching switch | 1 | Power control |
| TPU headband | 1 | Wearable structure |
| Electronics enclosure | 1 | Component housing |

## I2C Configuration

| Device | I2C Address |
|---|---|
| PCA9548A | 0x70 |
| VL53L1X | 0x29 |
| DRV2605L | 0x5A |

The I2C multiplexer isolates devices on separate channels, allowing multiple sensors and motor drivers with identical addresses to communicate with the microcontroller.

| Channel | Direction |
|---|---|
| CH0 | Left |
| CH1 | Center |
| CH2 | Right |

## Operating Principle

1. Select the corresponding I2C multiplexer channel.
2. Retrieve distance measurements from the sensor.
3. Compare measurements against obstacle detection thresholds.
4. Activate the corresponding haptic motor.
5. Repeat the process across all three directions.

## Mechanical Design

The wearable structure was designed around a flexible TPU headband with an electronics enclosure.

Design considerations include:

- Component placement
- Sensor orientation
- Cable management
- Weight distribution
- Wearability and comfort
- Access to electronic components

## Development and Testing

- [ ] Single distance sensor integration
- [ ] Single haptic driver integration
- [ ] I2C multiplexer integration
- [ ] Multiple haptic driver communication
- [ ] Distance threshold optimization
- [ ] Response latency characterization
- [ ] Full system performance evaluation

## Tools & Technologies

- C/C++
- Arduino IDE
- ESP32
- I2C communication
- Embedded systems
- Time-of-flight sensing
- Haptic feedback
- CAD and 3D printing
- Electronic instrumentation
- Circuit prototyping and troubleshooting

## Limitations

This project is an experimental engineering prototype.
It is not a validated mobility aid or a replacement for
established assistive devices.

## Author

DeVaughn Henry

Computer Engineering | University of Central Florida

[LinkedIn](https://www.linkedin.com/in/devaughn-henry-1428a4351/)

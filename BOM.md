
# Bill of Materials — Assistive Haptic Headband

## Processing and Communication

| Component | Specification | Quantity |
|---|---|---:|
| Arduino Nano ESP32 | ESP32-S3 microcontroller | 1 |
| PCA9548A | 8-channel I2C multiplexer | 1 |

## Sensors

| Component | Specification | Quantity |
|---|---|---:|
| VL53L1X | Time-of-flight distance sensor | 3 |

## Haptic Feedback

| Component | Specification | Quantity |
|---|---|---:|
| DRV2605L | I2C haptic motor driver | 3 |
| Coin vibration motor | 8–10 mm diameter | 3 |

## Power System

| Component | Specification | Quantity |
|---|---|---:|
| USB power bank | 5V output, 10,000 mAh | 1 |
| Latching power switch | 16 mm | 1 |
| USB power cable | Compatible with microcontroller | 1 |

## Mechanical Components

| Component | Material / Specification | Quantity |
|---|---|---:|
| Headband | Flexible TPU | 1 |
| Electronics enclosure | 3D-printed housing | 1 |
| Sensor mounting hardware | Prototype-specific | As required |
| Component mounting hardware | Prototype-specific | As required |

## Wiring and Assembly

| Component | Quantity |
|---|---|
| Hookup wire | As required |
| Jumper wires | As required |
| Heat-shrink tubing | As required |
| Solder | As required |

## Mechanical Specifications

| Parameter | Dimension |
|---|---|
| Headband diameter | 8.3 in |
| Headband cross-section height | 18 mm |
| Headband cross-section width | 13.5 mm |
| Electronics enclosure footprint | 70 × 90 mm |
| Electronics enclosure base height | 29 mm |

Dimensions are based on the prototype design and are
subject to revision.

## Tools and Instrumentation

- Digital multimeter
- Soldering iron
- Wire strippers
- Precision screwdrivers
- 3D printer
- CAD software
- Arduino IDE

## Component Selection

### Arduino Nano ESP32
Provides the processing and communication capabilities
required for sensor integration and haptic control.

### VL53L1X
Uses time-of-flight technology to measure the distance
between the sensor and nearby objects.

### PCA9548A
Allows multiple I2C devices with identical addresses
to operate on separate communication channels.

### DRV2605L
Provides dedicated control of haptic vibration motors.

### TPU
Provides flexibility for the wearable headband structure.

## Inventory Notes

Component quantities reflect the intended prototype
configuration. Additional prototyping materials and
replacement components are not included.

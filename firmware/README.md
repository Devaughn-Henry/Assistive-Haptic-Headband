
# Firmware

Arduino firmware for directional obstacle detection
and real-time haptic feedback.

## Dependencies

- Wire
- Adafruit VL53L1X
- Adafruit DRV2605
- Adafruit BusIO

## I2C Channel Configuration

| Channel | Device |
|---|---|
| CH0 | Left VL53L1X |
| CH1 | Center VL53L1X |
| CH2 | Right VL53L1X |
| CH3 | Left DRV2605L |
| CH4 | Center DRV2605L |
| CH5 | Right DRV2605L |

## Firmware Features

- Three-direction obstacle detection
- Distance-based vibration intensity
- I2C multiplexing
- Sensor error recovery
- Serial debugging at 115200 baud



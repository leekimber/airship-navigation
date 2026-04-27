# Autonomous Airship Navigation System

Arduino-based autopilot system for autonomous airship navigation.

## Project Goal

Complete an autonomous airship capable of:
- GPS waypoint navigation
- Autonomous course correction
- Altitude hold
- Remote control override via IR

## Repository Structure

This is a **monorepo-style folder** containing three separate git repositories:

| Repository | Purpose | Hardware |
|------------|---------|----------|
| `airship_controller/` | Main flight controller | Single GPS + magnetometer |
| `dual_gps_test/` | Experimental orientation sensing | Two GPS modules (front/rear) |
| `ir_remote_test/` | IR remote handset testing | IR receiver |

## Quick Start

### Main Controller (Single GPS + Magnetometer)

```bash
cd airship_controller
# Open airship_controller_three.ino in Arduino IDE
# Upload to Teensy 3.2
```

**Hardware Requirements:**
- Teensy 3.2
- GPS module (9600 baud on Serial1)
- GY-91 IMU (MPU9250 + BMP280 via I2C)
- TB6612 motor driver
- Servo for rudder control
- IR receiver (pin 3)

### Dual GPS Orientation Test

```bash
cd dual_gps_test
# Open airship_gps_orientation_test.ino in Arduino IDE
```

**Hardware Requirements:**
- Teensy 3.2
- Two GPS modules (Serial1 + Serial2)
- Calculates physical heading from front/rear GPS positions

### IR Remote Test

```bash
cd ir_remote_test
# Open IR_Remote_Handset_setup_again.ino in Arduino IDE
```

**Hardware Requirements:**
- IR receiver module (pin 3)

## Libraries

Required Arduino libraries (install via Arduino Library Manager):

| Library | Search Term in Library Manager |
|---------|-------------------------------|
| TinyGPSPlus | `TinyGPSPlus` |
| SparkFun TB6612 | `SparkFun TB6612FNG` |
| IRremote | `IRremote` |
| MPU9250_WE | `MPU9250_WE` (or `MPU9250_asukiaaa`) |
| Adafruit BMP280 | `Adafruit BMP280` |

**Note:** The `libraries/` folder is not included in this repository. Install libraries via the Arduino IDE Library Manager.

## Current Status

| Feature | Status |
|---------|--------|
| GPS navigation | Implemented |
| Course correction | Implemented |
| Rudder control | Implemented |
| Motor control | Implemented |
| IR remote override | Implemented |
| Dual-GPS orientation | Experimental/test |
| Altitude hold | Partial (barometer read, not integrated into control) |
| Autonomous takeoff | Not implemented |
| Autonomous landing | Not implemented |

## Archive

Old test code and previous controller versions are archived in `archive_2026-04-27.tar.gz`.

## License

See `airship_controller/LICENSE.md`

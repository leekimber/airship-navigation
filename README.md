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
# Open airship_controller.ino in Arduino IDE
# Upload to Teensy 3.2
```

**Hardware Requirements:**
- **Microcontroller:** Teensy 3.2 (tested) — see [Board Compatibility](#board-compatibility)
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

## Board Compatibility

| Board | Status | Notes |
|-------|--------|-------|
| **Teensy 3.2** | ✅ Tested | Primary development board — all features working |
| Teensy 3.5/3.6 | ⚠️ Untested | Pin-compatible, should work with minor pin adjustments |
| Teensy 4.0/4.1 | ⚠️ Untested | 5V tolerance differs — check sensor voltage requirements |
| Arduino Uno | ❌ Not compatible | Only 1 hardware serial (needs 2 for GPS + debug), insufficient RAM |
| Arduino Mega | ⚠️ Untested | Multiple hardware serials available, but pin mapping differs |
| ESP32 | ❌ Not compatible | Different I2C library, GPS library compatibility issues |

**Why Teensy 3.2?**
- 3 hardware serial ports (Serial1, Serial2, Serial3) — needed for GPS + future expansion
- 64 KB RAM — sufficient for navigation structures + GPS buffers
- 5V tolerant I/O — works directly with 5V sensors and servos
- Compact size and low power draw

**Porting to other boards:**
1. Check `includes.h` for pin definitions
2. Verify hardware serial availability (`Serial1`, `Serial2`)
3. Ensure sufficient RAM (code uses ~10-15 KB)
4. Check I2C library compatibility for GY-91

See [HARDWARE_LIMITS.md](HARDWARE_LIMITS.md) for detailed resource usage.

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

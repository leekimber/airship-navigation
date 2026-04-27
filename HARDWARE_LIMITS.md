# Hardware Limitations

## Teensy 3.2 Specifications

| Resource | Available | Notes |
|----------|-----------|-------|
| CPU | 72 MHz ARM Cortex-M4 | With hardware FPU |
| Flash (program) | 256 KB | Code + static data |
| RAM (variables) | 64 KB | Stack + heap + globals |
| EEPROM | 2 KB | Persistent storage |
| Hardware Serial | 3 ports | Serial1, Serial2, Serial3 |
| I2C (Wire) | 1 port | Shared by all I2C devices |
| PWM pins | Multiple | Motor control, servo |
| Analog inputs | 14 pins (12-bit) | Thermistors, sensors |

## Current Resource Usage

### Flash Memory
- **Estimated usage:** ~50-80 KB (20-30% of 256 KB)
- **Headroom:** Sufficient for additional features

### RAM
- **Structures in use:**
  - `location_data`: ~80 bytes
  - `motor_data` x2: ~24 bytes
  - `error_data`: ~100 bytes (heading/distance arrays)
  - GPS library buffers: ~2-4 KB
  - Servo library: ~100 bytes
- **Estimated usage:** ~10-15 KB (15-25% of 64 KB)
- **Headroom:** Adequate but not unlimited

### Serial Ports
| Port | Used By | Availability |
|------|---------|--------------|
| Serial (USB) | Debug output | Always available |
| Serial1 | GPS module | In use |
| Serial2 | Free (dual_gps_test uses it) | Available |
| Serial3 | Free | Available |

### I2C Bus
| Device | Address | Notes |
|--------|---------|-------|
| GY-91 (MPU9250) | 0x68 | Accelerometer, gyro, magnetometer |
| GY-91 (BMP280) | 0x76 | Barometer, temperature |
| Additional I2C | - | Address conflicts possible |

## Known Constraints

### Timing
- GPS update rate: 10 Hz typical (100ms interval)
- Course correction loop: Currently 10 seconds (`courseInterval = 10000`)
- Motor control loop: 250ms
- Status reporting: 10 seconds

**Implication:** Navigation updates are slow. Airship dynamics are sluggish, but 10-second control loops may cause oscillation in wind.

### GPS Precision
- Consumer GPS accuracy: ~2-5 meters CEP
- GPS jitter appears as false movement in `error_data` tracking
- No differential GPS or RTK support

### Servo Control
- Library: Arduino Servo.h (1.1.6 max)
- Resolution: ~1 degree (standard servo pulse width)
- Rudder centering: Manual calibration required (`SERVO_CENTER 90`)

### Motor Control
- TB6612 driver: 1A continuous per channel (3A peak)
- PWM resolution: 8-bit (0-255)
- No current sensing or stall detection

### Memory Limits for Future Features

| Feature | Estimated RAM | Estimated Flash | Feasibility |
|---------|---------------|-----------------|-------------|
| Waypoint list (10 pts) | ~400 bytes | ~500 bytes | ✓ Easy |
| MAVLink telemetry | ~2 KB | ~5 KB | ✓ Feasible |
| SD card logging | ~1 KB | ~3 KB | ✓ Feasible |
| PID tuning storage | ~100 bytes | ~200 bytes | ✓ Easy |
| Real-time clock | ~50 bytes | ~1 KB | ✓ Easy |
| Bluetooth/BLE stack | ~5 KB | ~15 KB | ⚠️ Tight |
| OLED display buffer | ~1 KB | ~2 KB | ✓ Feasible |
| Multi-sensor fusion (Kalman) | ~5-10 KB | ~10 KB | ⚠️ Possible |

## Upgrade Paths

### If Teensy 3.2 Becomes Limiting

| Upgrade | Benefit | Trade-off |
|---------|---------|-----------|
| Teensy 4.0/4.1 | 600 MHz, 512 KB-2 MB RAM | Pin-compatible, but overkill |
| ESP32 | WiFi/BLE, dual core | 3.3V logic, less RAM |
| STM32 F4/F7 | More peripherals, cheaper | Different ecosystem |

### Recommended Before Upgrading

1. Profile actual memory usage with `avr-size` or Teensy IDE tools
2. Reduce GPS interval from 10s to 1-2s for tighter control
3. Add watchdog timer for reliability
4. Implement failsafe (RTL on GPS loss)

## Environmental Limits

| Component | Operating Temp | Notes |
|-----------|----------------|-------|
| Teensy 3.2 | -40°C to +85°C | Industrial grade |
| GPS module | -40°C to +85°C | Performance degrades in cold |
| GY-91 | -40°C to +85°C | Barometer needs temp compensation |
| Servo | Varies by model | Standard servos: 0-60°C |
| LiPo battery | 0°C to +45°C | **Do not discharge below 0°C** |

## Power Budget (Estimated)

| Component | Current (avg) | Notes |
|-----------|---------------|-------|
| Teensy 3.2 | ~50 mA | Running at 72 MHz |
| GPS module | ~25 mA | Active tracking |
| GY-91 | ~5 mA | All sensors active |
| Servo | ~100-500 mA | Depends on load |
| Motors | ~500 mA-2A | Depends on thrust |
| **Total (no motors)** | ~200 mA | Controller + sensors |
| **Total (with motors)** | ~1-3 A | Flight condition |

**Recommendation:** Use separate BEC for servo/motors to avoid brownout resets.

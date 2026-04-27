# Project Status: Autonomous Airship Navigation

**Last Updated:** 2026-04-27

## What Works

### Core Navigation
- [x] GPS position reading (TinyGPS++)
- [x] Distance to destination calculation
- [x] Bearing to destination calculation
- [x] Course correction algorithm (rudder steering)
- [x] Speed calculation from GPS positions

### Hardware Control
- [x] Motor control via TB6612 driver
- [x] Rudder servo control
- [x] IR remote input for manual override
- [x] GY-91 sensor readings (accelerometer, gyroscope, magnetometer, barometer)

### Flight Logic
- [x] Destination approach detection (< 500m → slow down)
- [x] Over-destination detection (< 4m → quarter speed)
- [x] Error tracking (heading jitter, GPS noise)

## What Needs Work

### High Priority (Flight-Critical)
1. **Altitude hold** - Barometer reads altitude but not integrated into flight control
2. **Wind compensation** - Current system uses course-over-ground, not heading; crosswind drift not corrected
3. **Takeoff sequence** - No autonomous takeoff logic
4. **Landing sequence** - No autonomous landing logic

### Medium Priority
1. **Dual-GPS orientation** - Code exists in `dual_gps_test/` but not integrated; would enable heading-based navigation (not just course)
2. **IR remote commands** - Currently only reads codes; no command mapping to flight modes
3. **Error recovery** - Limited handling for GPS signal loss

### Low Priority
1. **Flight mode switching** - No formal state machine for flight phases
2. **Telemetry output** - Serial output is verbose; could add MAVLink or similar
3. **Waypoint missions** - Currently single-destination only

## Known Issues

### Hardware-Specific
- Pin assignments in `includes.h` are for Teensy 3.2
- Thermistor code present but not used in flight control
- Two GPS modules in `dual_gps_test` require Serial1 + Serial2

### Software
- `course_calcs.ino` has commented-out ETA calculation (needs GPS time integration)
- Motor speed constants defined but not dynamically adjusted
- No watchdog timer or failsafe

## Next Steps to First Flight

1. **Bench Testing**
   - [ ] Verify GPS parsing with actual hardware
   - [ ] Test rudder servo range and centering
   - [ ] Calibrate motor speed vs thrust

2. **Tethered Tests**
   - [ ] Verify course correction responds correctly
   - [ ] Test IR remote override range
   - [ ] Validate altitude sensing

3. **Free Flight**
   - [ ] Short autonomous hop (takeoff manual, navigate, land manual)
   - [ ] Full autonomous mission

## Code Debt

- Three controller versions exist; `airship_controller/` is the canonical one
- Sensor test code from 2021 archived but not reviewed for reusable snippets
- No unit tests for navigation calculations

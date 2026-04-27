# Project Status: Autonomous Airship Navigation

**Last Updated:** 2026-04-27

## What Works

### Core Navigation
- [x] GPS position reading (TinyGPS++)
- [x] Distance to destination calculation
- [x] Bearing to destination calculation
- [x] Course-over-ground calculation (from successive GPS positions)
- [x] Course correction algorithm (rudder steering to reduce bearing error)
- [x] Speed calculation from GPS positions
- [ ] Wind drift compensation (reactive correction only, not predictive)

### Manual Control (Partial)
- [x] IR remote command parsing (NEC protocol)
- [x] Motor throttle via IR (forward/reverse/stop)
- [x] Altitude trim via IR (+/- 10m)
- [ ] Rudder control via IR (left/right steering)
- [ ] Flight mode switch (autonomous ↔ manual)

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
2. **Wind drift compensation** - Current system is reactive (steers back on course when off), not predictive (crabbing into wind). See [Navigation Approach](#navigation-approach)
3. **Takeoff sequence** - No autonomous takeoff logic
4. **Landing sequence** - No autonomous landing logic

### Medium Priority
1. **Dual-GPS orientation** - Code exists in `dual_gps_test/` but not integrated; would enable heading-based navigation (not just course)
2. **Manual flight mode** - IR remote has motor control (forward/reverse/stop) and altitude trim, but no rudder steering or mode switching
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

## Navigation Approach

### Current Implementation: Reactive Course Correction

The autopilot uses **course-over-ground** (where the airship is actually moving, from GPS) vs. **destination bearing** (where it should go) and steers to reduce the error.

```
Destination bearing: 245° (from current position to target)
Course-over-ground:  230° (from last GPS position to current)
Error:               -15° (being pushed right by wind)
Steering:            Turn left 15° to correct
```

This is a **P-controller** (proportional) — it reacts to errors but doesn't anticipate them.

### What's Missing: Predictive Wind Compensation

True wind drift compensation would:

1. **Measure heading** — Which way the airship is pointing (from magnetometer or dual-GPS)
2. **Calculate wind vector** — Compare heading + airspeed to ground track + groundspeed
3. **Compute crab angle** — How much to point into the wind to maintain ground track
4. **Apply offset** — Steer `destination_bearing + crab_angle` instead of just `destination_bearing`

### Requirements for Wind Compensation

| Sensor | Purpose | Status |
|--------|---------|--------|
| Magnetometer (GY-91) | Airship heading | Present, not integrated |
| Dual-GPS (front/rear) | Alternative heading | In `dual_gps_test/`, not integrated |
| Airspeed sensor | True airspeed | Not present |
| Wind estimation algorithm | Calculate wind direction/speed | Not implemented |

### The `errors.headingsArray[]`

Currently stores the last 10 heading errors but is not used for:
- Integral term (I-controller)
- Wind direction estimation
- Derivative damping (D-controller)

This is a starting point for adding wind compensation without new hardware.

## Manual Control Options

### Current IR Remote Implementation

The `get_IR.ino` file parses NEC IR commands and controls:

| Button | Action |
|--------|--------|
| Forward | Motor full speed ahead |
| Back | Motor full reverse |
| On/Off | Motor stop |
| Plus | Increase target altitude +10m |
| Minus | Decrease target altitude -10m |
| 0-9 | Unused (available for custom commands) |
| Other | Unused |

**What's missing:**
- Rudder left/right control (need to map buttons to servo angles)
- Mode switch (manual vs autonomous)
- Proportional control (currently bang-bang: full/stop/reverse only)

### Alternative Manual Control Options

| Method | Pros | Cons |
|--------|------|------|
| IR remote (existing) | Simple, lightweight | Line-of-sight, limited range, no feedback |
| RC transmitter (2.4GHz) | Long range, proportional control | Requires receiver, more complex integration |
| Bluetooth/BLE | Smartphone control, rich UI | Short range, pairing complexity |
| WiFi (ESP8266/ESP32) | Web interface, telemetry | Power hungry, latency |
| XBee/LoRa | Long range, low power | Requires ground station, more hardware |

### Recommended Path

1. **Short term:** Extend IR remote with rudder buttons (left/right) and mode switch
2. **Medium term:** Add RC receiver (PPM/SBUS) for proportional control
3. **Long term:** Telemetry link (XBee/LoRa) for ground station monitoring

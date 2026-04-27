# Software TODOs

Features that can be developed **without new hardware** — using only what's already in the benchtop test rig.

---

## ✅ Implemented

### I-Term Wind Drift Compensation

**Status:** Complete (2026-04-27)

Automatically compensates for persistent crosswinds by accumulating heading errors and applying a steering offset.

**See:** [WIND_DRIFT_COMPENSATION.md](WIND_DRIFT_COMPENSATION.md) for implementation details and tuning guide.

---

## TODO: Remaining Features

### 1. Add Failsafes (No New Hardware)

**Hardware already present:** Everything — this is pure logic.

**Current state:** No GPS loss handling, no timeout handling.

**What to build:**
```cpp
// In main loop
if (millis() - last_gps_update > 10000) {  // No GPS for 10 seconds
    Serial.println("GPS LOST - Failsafe: Land");
    motor_data_1.desired_speed = r_half_speed;  // Descend
    set_ruddera(0);  // Center rudder
    flight_mode = FAILSAFE_LAND;
}
```

**Suggested failsafes:**
- GPS signal loss → Land in place (or RTL if waypoint stored)
- No IR commands for 60s → Return to autonomous
- Altitude too high → Descend automatically
- Motor stall detection → Reduce power, alert

**Benefit:** Safer flight tests, less risk of flyaway.

**Effort:** Low — straightforward conditional logic.

---

### 2. Complete IR Remote Manual Control

**Hardware already present:** IR receiver + existing NEC protocol parsing.

**Current state:** `get_IR.ino` has motor throttle (forward/reverse/stop) and altitude trim (+/- 10m).

**What to build:**
```cpp
// Add to get_IR.ino
case 0xFF10EF:  // "4" button
    Serial.println("Rudder Left");
    set_ruddera(-30);  // Turn left
    break;
case 0xFF38C7:  // "5" button  
    Serial.println("Rudder Right");
    set_ruddera(30);  // Turn right
    break;
case 0xFF5AA5:  // "6" button
    Serial.println("Mode: Manual");
    flight_mode = MANUAL;
    break;
```

**Benefit:** Full manual control for testing and emergency override.

**Effort:** Low — just mapping buttons to existing servo functions.

---

### 3. Altitude Hold Using Barometer

**Hardware already present:** GY-91 has BMP280 barometer.

**Current state:** `sensors.ino` reads altitude but it's not used for control.

**What to build:**
```cpp
// In main loop
float current_alt = bme.readAltitude(1013.25);
float alt_error = target_alt - current_alt;
if (alt_error > 5) {
    // Ascend command (e.g., release ballast, increase thrust angle)
} else if (alt_error < -5) {
    // Descend command (e.g., vent gas, decrease thrust angle)
}
```

**Benefit:** Autonomous altitude maintenance — critical for stable navigation.

**Effort:** Low-Medium — need to define what "altitude control" means for your airship (ballast? thrust vectoring? vents?).

---

### 4. EEPROM Storage for Settings

**Hardware already present:** Teensy 3.2 has 2 KB EEPROM.

**Current state:** All settings are compile-time constants.

**What to build:**
```cpp
#include <EEPROM.h>

// Store tunable constants
EEPROM.put(0, Ki);  // I-term gain
EEPROM.put(4, Kd);  // D-term gain
EEPROM.put(8, servo_center);  // Rudder center point
EEPROM.put(12, home_lat);  // Return-to-launch point
```

**Benefit:** Tune constants without recompiling; store home position.

**Effort:** Low — Arduino EEPROM library is straightforward.

---

### 5. Structured Logging for Debugging

**Hardware already present:** Serial output already exists.

**Current state:** Verbose `Serial.println()` everywhere.

**What to build:**
```cpp
// Structured log format (easy to parse on PC)
// Format: TIMESTAMP|LEVEL|COMPONENT|MESSAGE
log_info("GPS", "lat=%.6f,lon=%.6f", gps.location.lat(), gps.location.lng());
log_warn("NAV", "heading_error=%d", steer_adj);
log_error("FAILSAFE", "gps_timeout=%lu", millis() - last_gps_update);
```

**Benefit:** Easier debugging, can replay flights, spot patterns.

**Effort:** Low — wrapper functions around Serial.

---

### 6. Waypoint Navigation (Single → Multi)

**Hardware already present:** Nothing new — uses existing GPS.

**Current state:** Single destination (`dest_lat`, `dest_lon`).

**What to build:**
```cpp
// Replace single destination with array
struct waypoint {
    double lat;
    double lon;
    float alt;
    boolean reached;
};

waypoint mission[] = {
    {52.711350, -0.352315, 100, false},  // Takeoff
    {52.720000, -0.360000, 150, false},  // Waypoint 1
    {52.730000, -0.370000, 150, false},  // Waypoint 2
    {52.711350, -0.352315, 100, false},  // Return home
};
int current_waypoint = 0;
```

**Benefit:** Full mission planning, not just point-to-point.

**Effort:** Medium — refactor `course_calcs.ino` to handle waypoint switching.

---

### 7. Integrate Magnetometer for True Heading

**Hardware already present:** GY-91 has MPU9250 with 3-axis magnetometer.

**Current state:** `sensors.ino` reads magnetometer but it's not used in navigation.

**What to build:**
```cpp
// In course_calcs.ino
int magnetic_heading = read_mag_heading();  // From GY-91
int gps_course = calc_heading(...);         // From GPS positions
int wind_drift = magnetic_heading - gps_course;  // Estimate drift
```

**Benefit:** Know which way the airship is **pointing** vs. where it's **moving**. This is the foundation for advanced wind compensation.

**Effort:** Medium — requires sensor fusion (combine GPS + mag data).

---

## Priority Recommendation

| Rank | Feature | Effort | Impact |
|------|---------|--------|--------|
| 1 | **Failsafes** | Low | High (safety) |
| 2 | **IR rudder control** | Low | High (testing) |
| 3 | **Altitude hold** | Medium | High (stable flight) |
| 4 | **EEPROM settings** | Low | Medium (easier tuning) |
| 5 | **Structured logging** | Low | Medium (debugging) |
| 6 | **Magnetometer heading** | Medium | High (wind compensation) |
| 7 | **Waypoint navigation** | Medium | Medium (missions) |

---

## What Requires New Hardware

For clarity, here's what **cannot** be done without buying more parts:

| Feature | Missing Hardware |
|---------|------------------|
| Dual-GPS orientation | Second GPS module |
| Airspeed-based wind estimation | Pitot tube or airspeed sensor |
| Long-range control | RC transmitter/receiver or XBee/LoRa |
| Camera/FPV | Camera + video transmitter |
| Precise altitude (AGL) | Ultrasonic or LiDAR rangefinder |
| Current/position feedback | Motor encoders or current sensors |

---

## Summary

**Best next steps** (no hardware, high impact):
1. Add failsafes (GPS loss handling)
2. Complete IR remote (rudder buttons + mode switch)
3. Altitude hold integration

These can be done on the benchtop rig and will make flight testing safer and more productive.

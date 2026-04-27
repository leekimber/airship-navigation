# Benchtop Test Rig

Build a handheld test platform to validate the autopilot code without needing an actual airship.

## Purpose

The code controls standard off-the-shelf components that can be assembled on a breadboard. Once built, you can:

- **Walk outside** with the rig and simulate navigation
- **Rotate the board** to test rudder response to heading errors
- **Verify GPS parsing** with a real GPS module
- **Test IR remote** commands for manual override
- **Debug in real-time** via serial output

No airship required for software validation.

## Components

| Item | Example | Notes |
|------|---------|-------|
| Teensy 3.2 | PJRC Teensy 3.2 | Main microcontroller |
| GPS module | Adafruit Ultimate GPS, NEO-6M | 9600 baud, TTL serial |
| GY-91 IMU | GY-91 9-axis (MPU9250 + BMP280) | I2C interface |
| TB6612FNG motor driver | SparkFun breakout | Or equivalent H-bridge |
| Servo | SG90 or MG90S | Standard 5V hobby servo |
| IR receiver | TSOP38238 or VS1838B | 38kHz carrier |
| Breadboard | Large (830+ tie points) | Or perfboard for permanent build |
| LiPo or USB power | 5V 2A minimum | Or 9V battery with regulator |
| Jumper wires | M-M, M-F | Assorted lengths |

## Wiring Diagram

```
                    +---------------------+
                    |     Teensy 3.2      |
                    |                     |
GPS TX -------------+ RX1 (Pin 0)         |
GPS RX -------------+ TX1 (Pin 1)         |
                    |                     |
GY-91 SDA ----------+ SDA (Pin 18)        |
GY-91 SCL ----------+ SCL (Pin 19)        |
GY-91 VCC ----------+ 3.3V                |
GY-91 GND ----------+ GND                 |
                    |                     |
Servo Signal -------+ Pin 2               |
Servo VCC ----------+ 5V (external)       |
Servo GND ----------+ GND (common)        |
                    |                     |
TB6612 AIN1 --------+ Pin 8               |
TB6612 AIN2 --------+ Pin 7               |
TB6612 PWMA --------+ Pin 6 (PWM)         |
TB6612 BIN1 --------+ Pin 10              |
TB6612 BIN2 --------+ Pin 11              |
TB6612 PWMB --------+ Pin 12 (PWM)        |
TB6612 STBY --------+ Pin 9               |
TB6612 VCC ----------+ 5V (external)      |
TB6612 GND ----------+ GND (common)       |
                    |                     |
IR Receiver OUT ----+ Pin 3               |
IR Receiver VCC -----+ 5V                |
IR Receiver GND -----+ GND               |
                    |                     |
Thermistor (opt) ---+ Pin 14 (output)    |
Thermistor read ----+ Pin 15 (analog)    |
                    +---------------------+
```

## Assembly Steps

1. **Mount Teensy** on one side of the breadboard
2. **Add GPS module** — connect TX/RX to pins 0/1
3. **Add GY-91** — connect I2C (SDA/SCL) to pins 18/19
4. **Add TB6612** — connect motor control pins (6-12)
5. **Add servo** — signal to pin 2, power to 5V rail
6. **Add IR receiver** — output to pin 3
7. **Connect grounds** — all GND pins must be common
8. **Power** — USB or external 5V to Teensy VIN

## Testing Procedures

### 1. Power-On Self-Test

Upload `airship_controller/airship_controller_three.ino` and open Serial Monitor (9600 baud):

```
Code: airship_controller_two
A simple demonstration of TinyGPS++ with an attached GPS module
Testing TinyGPS++ library v. 2.1.0
by Mikal Hart

=================================================================================
Destination: Site
Overall distance: 4523.45 km
Overall bearing: 245 degrees
=================================================================================
Set up servo rudder now if required. 5 seconds to set up...
5 4 3 2 1 0
IR control live. Press a button....
```

**Expected:**
- GPS module detected (no "No GPS detected" error)
- Servo centers during countdown
- IR receiver ready

### 2. GPS Validation

Hold the rig outside with clear sky view:

```
Destination: Site
Altitude: 125.3m, 411.1feet
Current Journey Information:
Last Distance Km: 0.0000
Last Heading: 0 degrees
Last speed: 0.000 km/h
Remaining Distance Km: 4523.450
Remaining Heading: 245 degrees
```

**Walk 10-20 meters** and watch:
- `Last Distance Km` should update
- `Last Heading` should show your walking direction
- `Remaining Distance Km` should slowly decrease

### 3. Rudder Response Test

The code calculates steering corrections. To test:

1. **Note the `Remaining Heading`** (e.g., 245° = southwest to Portugal)
2. **Rotate the board** so the "front" (GPS module side) points in different directions
3. **Watch serial output** for `steer_adj:` values

Example:
```
steer_adj: -15   // Rudder should turn left
steer_adj: 0     // Rudder centered
steer_adj: 23    // Rudder should turn right
```

**Verify:** Servo moves in the correct direction to "correct" toward the destination bearing.

### 4. IR Remote Test

Point any IR remote at the receiver and press buttons:

```
IR control live. Press a button....
Code: 0xFFA25D
Code: 0xFF629D
```

**Next step:** Map specific codes to flight commands (manual mode, RTL, etc.).

### 5. Motor Test (Optional)

Connect small DC motors or LEDs to TB6612 outputs:

```
Motor1 speed: 255   // Full forward
Motor1 speed: 128   // Half speed
Motor1 speed: -64   // Reverse
```

**Verify:** Motors/LEDs respond to speed commands.

## Simulating Flight Scenarios

| Scenario | How to Test |
|----------|-------------|
| Crosswind drift | Walk perpendicular to destination bearing; watch rudder correct |
| GPS signal loss | Cover GPS antenna; verify error handling |
| Over destination | Set `dest_lat/lon` to your current position; verify speed reduction |
| Manual override | Press IR buttons; verify mode switching (when implemented) |

## Debugging Tips

- **Servo jitter:** Check power supply; add 100µF capacitor near servo
- **GPS not detected:** Verify TX/RX wiring (swap if needed)
- **GY-91 not found:** Check I2C address (run I2C scanner sketch)
- **Motor not spinning:** Verify STBY pin is HIGH, check motor power

## Next Steps After Benchtop Validation

1. **Tethered ground tests** — Mount on airship but keep grounded
2. **Captive flight** — Tethered ascent with autopilot active
3. **Free flight** — Full autonomous mission

## Safety Notes

- **LiPo batteries:** Use fireproof bag, never leave charging unattended
- **Motor testing:** Secure propellers or use wheel-less motors on bench
- **Servo testing:** Ensure linkage is disconnected until ready

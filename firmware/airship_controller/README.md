# Airship Autopilot Controller

An autonomous navigation system for small airships (blimps) using a Teensy 3.2 microcontroller. This system provides GPS-guided navigation with IMU-based stabilization, motor control with fuel-efficient acceleration, and servo-based rudder control.

![Version](https://img.shields.io/badge/version-1.0.0-blue.svg)
![License](https://img.shields.io/badge/license-MIT-green.svg)
![Platform](https://img.shields.io/badge/platform-Teensy%203.2-orange.svg)
![Arduino](https://img.shields.io/badge/Arduino-Compatible-blue.svg)

## Features

- **Autonomous Navigation**: GPS-guided waypoint following with bearing correction
- **Fuel-Efficient Motor Control**: Gradual acceleration/deceleration algorithms
- **IMU-Based Stabilization**: Uses GY-91 module (MPU9250 + BMP280)
- **5-Position Rudder Control**: Hard left, soft left, straight, soft right, hard right
- **Temperature Monitoring**: Onboard thermistor sensors
- **Comprehensive Testing**: Built-in motor and servo test routines
- **Safety Features**: Emergency brake functions and speed limiting

## Hardware Requirements

### Core Components
- **Teensy 3.2** microcontroller
- **GY-91 IMU Module** (MPU9250 9-DOF + BMP280 barometer)
- **Dual H-Bridge Motor Driver** (L298N or similar)
- **2x DC Motors** (12V, suitable for airship propulsion)
- **Standard Servo** (for rudder control)
- **Thermistor Sensors** (10K NTC)
- **Power Supply** (12V battery system)

### Pin Connections

Motor Control:

AIN1: Pin 7    | BIN1: Pin 11
AIN2: Pin 8    | BIN2: Pin 12
PWMA: Pin 6    | PWMB: Pin 12
STBY: Pin 9

Servo: Pin 2
I2C: SDA Pin 18, SCL Pin 19
Thermistor: Supply Pin 14, Read Pin 15

## Installation

1. **Hardware Setup**
   - Wire components according to pin diagram above
   - Connect GY-91 IMU via I2C (pins 18/19)
   - Install motors with proper propellers
   - Mount servo for rudder control

2. **Software Installation**
   - Install [Arduino IDE](https://www.arduino.cc/en/software)
   - Install [Teensyduino](https://www.pjrc.com/teensy/teensyduino.html)
   - Clone this repository
   - Open the main `.ino` file in Arduino IDE
   - Select Tools > Board > Teensy 3.2
   - Upload code to Teensy

3. **Calibration**
   - Run motor test functions to verify connections
   - Calibrate servo center position
   - Test IMU communication

## Usage

### Basic Operation
```cpp
// Initialize autopilot
autopilot_init();

// Set target bearing (degrees)
set_target_bearing(45.0);

// Enable autonomous mode
enable_autopilot();

Motor Testing
 
 // Run comprehensive motor test
new_test_motors();

// Test individual motor
test_accelerate(motor1);
 
 Servo Control
 
 // Set rudder position (0=straight, -2=hard left, 2=hard right)
set_ruddera(0);

Configuration
Edit config.h to adjust:

Motor acceleration rates
Servo angle limits
Navigation gains
Safety limits

API Reference
Motor Control Functions

drive_motor1() - Control motor with speed ramping
manage_motor() - Periodic motor speed adjustment
brake() - Emergency motor stop

Navigation Functions

adjust_rudder() - Set rudder based on bearing error
set_ruddera() - Direct rudder position control

Safety Features

Speed Limiting: Maximum 255 PWM steps
Gradual Acceleration: Prevents motor damage
Emergency Brake: Immediate motor stop capability
Bounds Checking: Limits on servo movements

Troubleshooting
Problem: Motors not responding

Check motor driver power connections
Verify PWM pin connections
Test with test_motors()

Problem: IMU not detected

Check I2C connections (pins 18/19)
Verify GY-91 module power
Run I2C scanner sketch

Problem: Servo jitter

Check power supply stability
Verify servo ground connection
Adjust servo refresh rate

Contributing

Fork the repository
Create feature branch (git checkout -b feature/amazing-feature)
Commit changes (git commit -m 'Add amazing feature')
Push to branch (git push origin feature/amazing-feature)
Open a Pull Request

License
This project is licensed under the MIT License - see LICENSE file for details.
Acknowledgments

Teensy development community
Arduino servo control libraries
GY-91 IMU integration techniques

Contact
[Your Name] - [your.email@example.com]Project Link: https://github.com/yourusername/airship-autopilot

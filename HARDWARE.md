# Hardware Setup

## Main Controller (airship_controller)

### Microcontroller
- **Teensy 3.2**

### Sensors & Modules

| Component | Pin | Connection | Notes |
|-----------|-----|------------|-------|
| GPS Module | Serial1 (RX/TX) | 9600 baud | Adafruit GPS or compatible |
| GY-91 IMU | I2C | SDA/SCL (18/19) | MPU9250 + BMP280 |
| IR Receiver | Pin 3 | 5V/GND/Signal | For remote override |
| TB6612 Motor Driver | See below | | Dual motor control |
| Rudder Servo | Pin 2 | 5V/GND/Signal | Standard servo |

### TB6612 Motor Driver Pinout

| TB6612 Pin | Teensy Pin | Function |
|------------|------------|----------|
| AIN1 | 8 | Motor 1 direction |
| AIN2 | 7 | Motor 1 direction |
| PWMA | 6 | Motor 1 PWM speed |
| BIN1 | 10 | Motor 2 direction |
| BIN2 | 11 | Motor 2 direction |
| PWMB | 12 | Motor 2 PWM speed |
| STBY | 9 | Standby control |

### Thermistor (Optional)

| Pin | Function |
|-----|----------|
| 14 | Supply (power to thermistor) |
| 15 | Read (analog input) |

## Dual GPS Test (dual_gps_test)

| Component | Pin | Connection |
|-----------|-----|------------|
| Front GPS | Serial1 | 9600 baud |
| Rear GPS | Serial2 | 9600 baud |

## IR Remote Test (ir_remote_test)

| Component | Pin | Connection |
|-----------|-----|------------|
| IR Receiver | Pin 3 | 5V/GND/Signal |

## Wiring Checklist

- [ ] GPS module connected to Serial1 (or Serial1+Serial2 for dual-GPS)
- [ ] GY-91 connected to I2C (SDA/18, SCL/19)
- [ ] Servo connected to pin 2
- [ ] TB6612 connected to motor pins (6-12)
- [ ] IR receiver connected to pin 3 (for ir_remote_test)
- [ ] Common ground across all modules

## Power

- Teensy 3.2: 3.3V or 5V (has onboard regulator)
- GPS module: 3.3V or 5V (check your module)
- Servo: 5V (may need separate BEC for high-current servos)
- Motors: 5-12V via TB6612 (separate from logic power)

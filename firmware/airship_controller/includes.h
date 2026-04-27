// Defines for airship autopilot controller two
// Teensy 3.2 digital pins run from 0 to 33, with 24-33 being board pads
// pins 18 and 19 are Serial SCL0 and SDA0 to GY-91 pins 5 and 4 respectively
#ifndef INCLUDES_H
#define INCLUDES_H
// What's the name of the hardware serial port?
// set this to the hardware serial port you wish to use
  #define HWSERIAL Serial1

// Define the rudder servo pin:
  #define servoPin 2

// Define motor pins
  #define AIN1 8
  #define BIN1 10
  #define AIN2 7
  #define BIN2 11
  #define PWMA 6
  #define PWMB 12
  #define STBY 9
// Thermistor pins
  #define THERM1SUPPLY 14
  #define THERM1READ 15

// Suggested by AI huggingface. Needs testing
//Add to your main header file
#define MAX_MOTOR_SPEED 255
#define MIN_MOTOR_SPEED -255
#define SERVO_CENTER 90
#define SERVO_MIN 74
#define SERVO_MAX 106

// I-term gain for course correction (wind drift compensation)
// Range: 1 (conservative, slow adaptation) to 5 (aggressive, may oscillate)
// Start at 1-2 for first flights. Increase if wind compensation is too slow.
// Decrease if rudder hunts/oscillates. Default: 2
#define KI_GAIN 2

#endif // INCLUDES_H

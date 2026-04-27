#include <TinyGPS++.h>
#include <IRremote.h>
#include "includes.h"

// This is the library for the TB6612 that contains the class Motor and all the functions
#include <SparkFun_TB6612.h>

// servo top was here before being moved to own tab
// Include the Rudder Servo  servo library: // DO NOT UPGRADE ABOVE 1.1.6
#include <Servo.h>
#include "rudder.h"  // Requires 'myservo' to have been created first in rudder_control

int rudder_setup_time = 5;

// Track various last x data for error-tracking
int error_max = 10;

double from_lat = 52.711350;
double from_lon = -0.352315;
float from_alt = 4.40;

String destination = "Site";
double dest_lat = 40.418724;  // Portugal site
double dest_lon = -7.964408;  // Portugal site
float dest_alt = 550;  // a guess

/*
 * Temporary storage of coordinates
double dest_lat = 53.242593; // Cherry Willingham
double dest_lon = -0.453191; // Cherry Willingham
float dest_lat = 52.5725;  //Peterborough Cathedral
float dest_lon = -0.238889;  // Peterborough Cathedral

float dest_lat = 52.655342; // Stamford Morrisons
float dest_lon = -0.465540; // Stamford Morrisons
double dest_lat = 40.418724;  // Portugal site
double dest_lon = -7.964408;  // Portugal site

//float last_lat = 52.711350;  // For testing current bearing finder
//float last_lon = -0.352315;  // For testing current bearing finder
*/

// Motor constants
int f_full_speed = 255;
int f_three_quarter_speed = 192;
int f_half_speed = 128;
int f_quarter_speed = 64;
int stopped = 0;
int r_quarter_speed = -64;
int r_half_speed = -128;
int r_three_quarter_speed = -192;
int r_full_speed = -255;

// Motor variables
int current_speed = 0;  // up to 255
static int desired_speed = r_full_speed;
int motor1_speed = 0;
int motor2_speed = 0;

struct motor_data {
  int current_speed = 0;  // -255 to 255
  int desired_speed = 0;
  double temperature;  // -255 to 255
};
struct motor_data motor_data_1;
struct motor_data motor_data_2;

// IR pin
int input_pin = 3; //connect D10 to IR receiver S pin
IRrecv irrecv(input_pin);
decode_results signals;

// Tests based on p136, Mastering Arduino - Jon Hoffman
// Home position (set on first GPS fix - for RTL failsafe)
struct home_data {
  double latitude;
  double longitude;
  float altitude;
  boolean set;  // true once home is recorded
};
struct home_data home;

struct location_data {
  double last_latitude;
  double last_longitude;
  float last_GPS_altitude;
  float last_pressure_altitude;
  unsigned long last_millis;
  double current_latitude;
  double current_longitude;
  float current_GPS_altitude;
  float current_pressure_altitude;
  double dest_latitude;
  double dest_longitude;
  float dest_altitude;
  float overall_distanceKm;
  int overall_bearing;
};
struct location_data locations;

struct error_data {
  double last_distanceKm0;  // used for recording GPS jitter
  int headingsArray[10] = {0,0,0,0,0,0,0,0,0,0};
  double distancesArray[10] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
 };
struct error_data errors;

union flight_plan_data {
  const int flight_test;  // Start up, test all sensors and controls
  const int flying;  // Travelling height
  const int approaching_dest;  // within 500 metres. Slow down, speed sensing and controls
  const int above_dest;  // Position-maintenance challenge
  const int landed;  // Awaiting new destination programming
  const int takingoff;  // Ascending. Position-maintenance challenge
  const int ground_problem;  // Reason not to take off
  const int flight_problem;  // Reason to communicate, head home if possible
};
//struct flight_plan_data flight_plan;


/*
   This sample sketch demonstrates the normal use of a TinyGPS++ (TinyGPSPlus) object.
   It requires the use of Hardware or SoftwareSerial, and assumes that you have a
   4800-baud serial GPS device hooked up on pins 4(rx) and 3(tx).
*/

static const uint32_t GPSBaud = 9600;

// The TinyGPS++ object
TinyGPSPlus gps;

// Timing control. Variables that don't change
unsigned long motorInterval = 250;
unsigned long gpsInterval = 10000;  // 10 seconds
unsigned long courseInterval = 10000;
unsigned long manualInterval = 100;
unsigned long statusInterval = 10000;

// Timing control. Variables that change
unsigned long currentMillis = 0;
unsigned long previousMotor1Millis = 0;
unsigned long previousMotor2Millis = 0;
unsigned long previousGPSMillis = 0;
//unsigned long previousCourseMillis = 0;
unsigned long previousManualMillis = 0;
unsigned long previousStatusMillis = 0;

// Kept during testing of newer versions
unsigned long previousMotorMillis = 0;


// Motor library pin setup
// these constants are used to allow you to make your motor configuration
// line up with function names like forward. Value can be 1 or -1
const int offsetA = 1;
const int offsetB = -1;
Motor motor1 = Motor(AIN1, AIN2, PWMA, offsetA, STBY);
Motor motor2 = Motor(BIN1, BIN2, PWMB, offsetB, STBY);
#include "prop_drive.h"  // Requires 'motor1' to have been created first. Which required currentMillis to have been set up

void setup()
{
  Serial.begin(9600);
  HWSERIAL.begin(GPSBaud);
  delay(2000);  // See if we can get startup messages printed to console:
  
  Serial.println(F("Code: airship_controller_two"));
  Serial.println(F("A simple demonstration of TinyGPS++ with an attached GPS module"));
  Serial.print(F("Testing TinyGPS++ library v. ")); Serial.println(TinyGPSPlus::libraryVersion());
  Serial.println(F("by Mikal Hart"));
  Serial.println();

// De-power thermistors before they warm up any
pinMode(THERM1SUPPLY, OUTPUT);
digitalWrite(THERM1SUPPLY, LOW);
pinMode(THERM1READ, INPUT);  // does this mean analog?


/* Just set up data structures with useful data for starting off */
  locations.last_latitude = from_lat;
  locations.last_longitude = from_lon;
  locations.last_GPS_altitude = from_alt;
  locations.dest_latitude = dest_lat;
  locations.dest_longitude = dest_lon;
  locations.dest_altitude = dest_alt;
/* Calculate bearing and distance for overall journey from GPS positions */  
  locations.overall_distanceKm = calc_km_distance(locations.last_latitude, locations.last_longitude,locations.dest_latitude, locations.dest_longitude);
  locations.overall_bearing = calc_heading(locations.last_latitude, locations.last_longitude, locations.dest_latitude, locations.dest_longitude);
  Serial.println(F("================================================================================="));
  Serial.print(F("Destination: "));
  Serial.println(destination);
  Serial.print(F("Overall distance: "));
  Serial.print(locations.overall_distanceKm);
  Serial.println(F(" km"));
  Serial.print(F("Overall bearing: "));
  Serial.print(locations.overall_bearing);
  Serial.println(F(" degrees"));
  Serial.println(F("================================================================================="));

// Rudder Servo set up
  // Attach the Servo variable to a pin:
  myservo.attach(servoPin);
  // Timed countdown to serial console:
  Serial.print(F("Set up servo rudder now if required. "));
  Serial.print(rudder_setup_time);
  Serial.println(F(" seconds to set up..."));
  for (int i=rudder_setup_time; i>-1; i-=1){
    Serial.print(i);
    Serial.print(F(" "));
    delay(1000);
  };
  Serial.println(F(""));
  set_ruddera(0);  // Is this necessary?

  // Test motors
  /*
  motor_data_1.desired_speed = f_three_quarter_speed;
  drive_motor1();
  previousMotor1Millis = 60000;  // Give it enough time to test
  */
  
// IR tests
// What do we need of the below?
  Serial.println("IR control live. Press a button....");
  irrecv.enableIRIn(); // enable input from IR receiver
  
  // Set this timer last
  locations.last_millis = millis();
}

void loop()
{
  currentMillis = millis();

// Set up a slow loop for non-critical tasks:
  if (currentMillis - previousStatusMillis >= statusInterval){
    previousStatusMillis += statusInterval;
    // temp2 function measurement tests
    float temperature1 = temp2();
    Serial.println(temperature1);  
  }

  // motor control
  motor_data_1.desired_speed = f_full_speed;
  if (currentMillis - previousMotor1Millis >= motorInterval){
    previousMotor1Millis += motorInterval;
    drive_motor1();
  }

  // This sketch displays information every time a new sentence is correctly encoded.
  while (HWSERIAL.available() > 0)
    if (gps.encode(HWSERIAL.read()))
      if (currentMillis - previousGPSMillis >= gpsInterval){
        previousGPSMillis += gpsInterval;
        course_report();
      }

  // GPS failsafe check - if no GPS update for 15 seconds, attempt RTL
  static unsigned long last_gps_fix_millis = 0;
  if (gps.location.isUpdated()) {
    last_gps_fix_millis = currentMillis;
  }
  if (currentMillis - last_gps_fix_millis > 15000 && last_gps_fix_millis > 0) {
    handle_failsafe("GPS signal lost");
  }

  get_IR();

  //report()
  /*
  Serial.print(F("Motor1 speed: "));
  Serial.print(motor_data_1.current_speed);
  Serial.print(F("Motor1 desired speed: "));
  Serial.println(motor_data_1.desired_speed);
  */
}

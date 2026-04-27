int course_correction(int required_bearing, int actual_bearing){
// Start course correction calculation and rudder
    int brng_error;
    int steer_adj = 0;
    Serial.print(F("steer_adj: "));
    if (actual_bearing != required_bearing) {
      brng_error = required_bearing - actual_bearing;  // Required minus actual
      if (brng_error > 180.0){
        steer_adj = (360.0 - brng_error) * -1;
      } else if (brng_error < -180.0){
        steer_adj = 360 + brng_error;
      } else {
        steer_adj = brng_error;
      }
      Serial.println(steer_adj);
    } else {
      brng_error = 0.0;
      steer_adj = 0;
      Serial.println(steer_adj);
    }
  return steer_adj;
}

double calc_km_distance(double from_lat, double from_lon, double to_lat, double to_lon){
  double distanceKm = 
    gps.distanceBetween(
      from_lat,  //  gps.location.lat(),
      from_lon,  //  gps.location.lng(),
      to_lat,
      to_lon) / 1000.0;
   //Serial.println(distanceKm);
   return distanceKm;
}

double calc_heading(double from_lat, double from_lon, double to_lat, double to_lon){
  double courseTo =
    gps.courseTo(
      from_lat,  //  gps.location.lat(),
      from_lon,  //  gps.location.lng(),
      to_lat,
      to_lon);
    return courseTo;
}

void displayGPSInfo()
// Not usually used but retained for GPS troubleshooting and development
{
  Serial.print(F("Location: ")); 
  if (gps.location.isValid())
  {
    Serial.print(gps.location.lat(), 6);
    Serial.print(F(","));
    Serial.println(gps.location.lng(), 6);
    //calcroute();
          Serial.println(gps.time.hour()); // Hour (0-23) (u8)
          Serial.println(gps.time.minute()); // Minute (0-59) (u8)
          Serial.println(gps.time.second()); // Second (0-59) (u8)
          Serial.println(gps.altitude.meters()); // Metres (u8)
          Serial.println(gps.altitude.feet()); // Feet (u8)    
  }
  else
  {
    Serial.print(F("INVALID"));
  }

  Serial.print(F("  Date/Time: "));
  if (gps.date.isValid())
  {
    Serial.print(gps.date.month());
    Serial.print(F("/"));
    Serial.print(gps.date.day());
    Serial.print(F("/"));
    Serial.print(gps.date.year());
  }
  else
  {
    Serial.print(F("INVALID"));
  }

  Serial.print(F(" "));
  if (gps.time.isValid())
  {
    if (gps.time.hour() < 10) Serial.print(F("0"));
    Serial.print(gps.time.hour());
    Serial.print(F(":"));
    if (gps.time.minute() < 10) Serial.print(F("0"));
    Serial.print(gps.time.minute());
    Serial.print(F(":"));
    if (gps.time.second() < 10) Serial.print(F("0"));
    Serial.print(gps.time.second());
    Serial.print(F("."));
    if (gps.time.centisecond() < 10) Serial.print(F("0"));
    Serial.print(gps.time.centisecond());
  }
  else
  {
    Serial.print(F("INVALID GPS Time"));
  }

  Serial.println();
}

// Flight mode for failsafe handling
enum FlightMode {
  MODE_AUTO = 0,
  MODE_MANUAL = 1,
  MODE_RTL = 2,       // Return to launch
  MODE_FAILSAFE = 3   // Critical failure - land immediately
};
volatile FlightMode flight_mode = MODE_AUTO;

// RTL (Return To Launch) failsafe
void handle_failsafe(const char* reason) {
  Serial.print(F("FAILSAFE: "));
  Serial.println(reason);

  if (flight_mode == MODE_FAILSAFE) return;  // Already in failsafe

  flight_mode = MODE_FAILSAFE;

  // Calculate bearing home and steer toward it while descending
  if (home.set) {
    int home_bearing = calc_heading(
      locations.current_latitude, locations.current_longitude,
      home.latitude, home.longitude
    );
    int current_heading = calc_heading(
      locations.last_latitude, locations.last_longitude,
      locations.current_latitude, locations.current_longitude
    );
    int steer_adj = course_correction(home_bearing, current_heading);
    steer_adj += (errors.headingsArray[9] * KI_GAIN);  // I-term still applies
    adjust_rudder(steer_adj);

    // Descend while steering home
    motor_data_1.desired_speed = r_half_speed;  // Reverse/descend

    Serial.print(F("RTL: Home bearing="));
    Serial.print(home_bearing);
    Serial.print(F("  Distance="));
    float home_dist = calc_km_distance(
      locations.current_latitude, locations.current_longitude,
      home.latitude, home.longitude
    );
    Serial.println(home_dist, 3);
  } else {
    // No home position - land in place
    motor_data_1.desired_speed = r_half_speed;
    adjust_rudder(0);  // Center rudder
  }
}

void course_report(){
        locations.current_latitude = gps.location.lat();
        locations.current_longitude = gps.location.lng();
        locations.current_GPS_altitude = gps.altitude.meters();

        // Record home position on first GPS fix
        if (!home.set && gps.location.isValid()) {
          home.latitude = gps.location.lat();
          home.longitude = gps.location.lng();
          home.altitude = gps.altitude.meters();
          home.set = true;
          Serial.print(F("Home position set: "));
          Serial.print(home.latitude, 6);
          Serial.print(F(","));
          Serial.println(home.longitude, 6);
        }

        Serial.print(F("Destination: "));
        Serial.println(destination);        
        //Serial.print(F("currentMillis: "));
        //Serial.println(currentMillis);
        //displayGPSInfo();
        Serial.print(F("Altitude: "));
        Serial.print(gps.altitude.meters(), 3);
        Serial.print(F("m, "));
        Serial.print(gps.altitude.feet(), 3);
        Serial.println(F("feet"));
        
/* Calculate bearing and distance and speed travelled from last GPS position */  
        float distanceKm = calc_km_distance(locations.last_latitude, locations.last_longitude, locations.current_latitude, locations.current_longitude);
        int heading = calc_heading(locations.last_latitude, locations.last_longitude, locations.current_latitude, locations.current_longitude);
        /*
        double from_lat = gps.location.lat();
        double from_lon = gps.location.lng();
        double distanceKm = calc_km_distance(from_lat, from_lon, dest_lat, dest_lon);
        */
        
        Serial.println(F("Current Journey Information:"));
        Serial.print(F("Last Distance Km: "));
        Serial.println(distanceKm, 4);
        /* Track largest-seen jitter distance */
        if (distanceKm < 0.010){  // Let's see how big our distance errors get
          if (errors.last_distanceKm0 < distanceKm){
            errors.last_distanceKm0 = distanceKm;
          }
        }

        Serial.print(F("Last Heading: "));
        Serial.print(heading);
        Serial.println(F(" degrees"));
                
        //char* human_friendly_heading = calc_cardinal(heading);
        //Serial.println(human_friendly_heading);
        double speedKm = distanceKm / (currentMillis - locations.last_millis) * 3600000;
        Serial.print(F("Last speed: "));
        Serial.print(speedKm, 3);
        Serial.println(F(" km/h"));
/* Probably not useful but...
        if (speedKm < 0.0035){
          int metre_speed = speedKm / 1000;
          Serial.print(metre_speed);
          Serial.println(F(" m/h"));  
        }
*/

        Serial.println(F("Error Data:"));
        Serial.print(F("biggest distance error: "));
        Serial.println(errors.last_distanceKm0, 6);

/* Calculate bearing and distance and time to travelled to destination GPS position */  
        float remaining_distanceKm = calc_km_distance(locations.current_latitude, locations.current_longitude, locations.dest_latitude, locations.dest_longitude);
        int remaining_heading = calc_heading(locations.current_latitude, locations.current_longitude, locations.dest_latitude, locations.dest_longitude);

        // Test Move existing heading error values down the queue:
        for(int i = 0; i < error_max; i++){
          errors.headingsArray[i] = errors.headingsArray[i + 1];
        }
        if (heading != remaining_heading){
          errors.headingsArray[error_max - 1] = (remaining_heading - heading);
        } else {
          errors.headingsArray[error_max - 1] = 0;
        }
        
        // Calculate integral term (wind drift compensation)
        // Sum the last N heading errors and apply I-term correction
        int integral_error = 0;
        for(int i = 0; i < error_max; i++) {
            integral_error += errors.headingsArray[i];
        }
        integral_error = integral_error / error_max;  // Average error
        int i_correction = integral_error * KI_GAIN;

        // Apply course correction + integral term
        int steer_adj = course_correction(remaining_heading, heading);
        steer_adj += i_correction;
        adjust_rudder(steer_adj);

        // Debug output for I-term
        Serial.print(F("I-term correction: "));
        Serial.println(i_correction);

        // Report current set of error headings
        // This is temporarily using jitter distances during initial testing. Usually we'd use it for distances off course and bearings off course
        Serial.print(F("errors.headingsArray[]: "));
        for(int i = 0; i < error_max; i++){
          Serial.print(errors.headingsArray[i]);
          Serial.print(F(", "));
        }
        Serial.println(F(""));
        
        Serial.println(F("Remaining Journey Information:"));
        Serial.print(F("Remaining Distance Km: "));
        Serial.println(remaining_distanceKm, 3);
        
        if (remaining_distanceKm < 0.004){
          Serial.println(F("Over destination"));
          // execute over-destination code
          motor_data_1.desired_speed = f_quarter_speed;
        } else if (remaining_distanceKm < 0.50){
          Serial.println(F("Approaching destination"));
          // execute approaching-destination code
          motor_data_1.desired_speed = f_half_speed;
        }

        Serial.print(F("Remaining Heading: "));
        Serial.print(remaining_heading);
        Serial.println(F(" degrees"));

        double estimated_duration = remaining_distanceKm / speedKm;
        int hours_duration = int(estimated_duration);  
// https://forum.arduino.cc/t/extracting-just-the-decimal-part-of-a-float/166674
        int minutes_duration =  (estimated_duration - hours_duration + 0.00005) * 60 + 1;

        Serial.print(F("Remaining flight time: "));
        Serial.print(hours_duration);
        Serial.print(F(":"));
        Serial.println(minutes_duration);
/* Copied from adafruit GPS. Needs reworking:        
        int hour_eta = gps.time.hour() + hours_duration;
        int minute_eta = gps.time.minute() + minutes_duration;
        if (minute_eta > 59){
          int new_minute_eta = minute_eta - 59;
          minute_eta = new_minute_eta;
          hour_eta += 1;
        }
        Serial.print("Estimated ETA: ");
        if (hour_eta < 10){
          Serial.print("0");
          Serial.print(hour_eta);
        } else {
          Serial.print(hour_eta);
        }
        Serial.print(":");
        if (minute_eta < 10){
          Serial.print("0");
          Serial.print(minute_eta);
        } else {
          Serial.print(minute_eta);
        };
        Serial.println(" UTC");
*/        
        /*
        Serial.print(F("lastMillis: "));
        Serial.println(locations.last_millis);
        Serial.print(F("currentMillis: "));
        Serial.println(currentMillis);
        */
        Serial.println(F("---------------------------------------------------------------------------------"));  // End of reporting

        /* temp for testing bearing error logging:
         *  Update locations data structure to track our progress
         */
        locations.last_latitude = locations.current_latitude;
        locations.last_longitude = locations.current_longitude;
        locations.last_GPS_altitude = locations.current_GPS_altitude;
        
        locations.last_millis = currentMillis;
}

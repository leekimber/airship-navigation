// Servo-related adds
// From:
// https://www.makerguides.com/servo-arduino-tutorial/
#ifndef SERVO_CONTROL_H
#define SERVO_CONTROL_H
// Create a new servo object:
Servo myservo;

// Start of two routines to set rudder using case switch (and test it):
void set_ruddera(int set_rudder){
// Test more efficient switch case method:
switch(set_rudder){
  case 0:  // Ahead
    myservo.write(90);
    //delay(1000);
  break;
  
    case -2:  // HL
    myservo.write(74);
    //delay(1000);
  break;
  
  case -1:  // SL
    myservo.write(82);
    //delay(1000);
  break;
  
  case 1:  // SR
    myservo.write(98);
    //delay(1000);
  break;
  
  case 2:  // HR
    myservo.write(106);
    //delay(1000);
  break;
  }
}

void adjust_rudder(int steer_adj){
// Set up rudder requirements
    if (steer_adj == 0){
      //Serial.print("Current bearing correct: ");
      //Serial.println (actual_bearing);
      Serial.println("Straight ahead");
      //Serial.print("brng_error: ");
      //Serial.print(brng_error);
      //Serial.println(" degrees error");
      set_ruddera(0);      
    } else if (steer_adj < -90){
      Serial.print("Hard left (anticlockwise) ");
      Serial.print(steer_adj);
      Serial.println(" degrees");
      set_ruddera(-2);
    } else if (steer_adj < 0){
      Serial.print("Swing left (anticlockwise) ");
      Serial.print(steer_adj);
      Serial.println(" degrees");
      set_ruddera(-1);
    } else if (steer_adj > 90){
      Serial.print("Hard right (clockwise) ");
      Serial.print(steer_adj);
      Serial.println(" degrees");
      set_ruddera(2);
    } else if (steer_adj < 90){
      Serial.print("Swing right (clockwise) ");
      Serial.print(steer_adj);
      Serial.println(" degrees");
      set_ruddera(1);      
    }
}
#endif // SERVO_CONTROL_H

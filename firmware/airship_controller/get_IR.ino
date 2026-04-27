// Read the IR receiver, print out the pressed button
void get_IR(){

  // If IR command:
  if (irrecv.decode(&signals)) {
    //Serial.println(signals.value, HEX);
    switch(signals.value){
      Serial.print("You pressed ");
    
      case 0xFFA25D:
      Serial.println("On/Off");
      //motor1.brake();
      motor_data_1.desired_speed = 0;
      break;

      case 0xFF629D:
      Serial.println("Mode");
      break;
      
      case 0xFFE21D:
      Serial.println("Mute/UnMute");
      break;

      case 0xFF22DD:
      Serial.println("Pause/UnPause");
      break;
      
      case 0xFF02FD:
      Serial.println("Back");
      motor_data_1.desired_speed = r_full_speed;
      //test_raccelerate(motor1);
      break;
      
      case 0xFFC23D:
      Serial.println(F("Forward"));
      motor_data_1.desired_speed = f_full_speed;
      //test_accelerate(motor1);
      break;
      
      case 0xFFE01F:
      Serial.println("Equaliser");
      break;
      
      case 0xFFA857:
      Serial.println("Minus");
      Serial.println(F("Reduce altitude 10m"));
      locations.current_pressure_altitude -= 10;
      break;
      
      case 0xFF906F:
      Serial.println("Plus");
      Serial.println(F("Increase altitude 10m"));
      locations.current_pressure_altitude += 10;
      break;
      
      case 0xFF9867:
      Serial.println("Repeat");
      break;
      
      case 0xFFB04F:
      Serial.println("U/SD");
      break;
      
      case 0xFF6897:
      Serial.println("0");
      break;
      
      case 0xFF30CF:
      Serial.println("1");
      break;
      
      case 0xFF18E7:
      Serial.println("2");
      break;
      
      case 0xFF7A85:
      Serial.println("3");
      break;
      
      case 0xFF10EF:
      Serial.println("4");
      break;
      
      case 0xFF38C7:
      Serial.println("5");
      break;
      
      case 0xFF5AA5:
      Serial.println("6");
      break;
      
      case 0xFF42BD:
      Serial.println("7");
      break;
      
      case 0xFF4AB5:
      Serial.println("8");
      break;
      
      case 0xFF52AD:
      Serial.println("9");
      break;
      
    }
    delay(500);
    irrecv.resume(); // get the next signal
  }
}

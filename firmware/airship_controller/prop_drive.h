// Prop motor control
#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

void drive_motor1(){
// Accellerate and deacellerate the motor to save fuel
//  static int current_speed = 0;  // AI Huggingface said add this line but I think it may override the current speed reading so test. I don't think it even read the file correctly
  if (motor_data_1.desired_speed == 0){
    motor1.brake();
    motor_data_1.current_speed = 0;
  }
  if (motor_data_1.current_speed > motor_data_1.desired_speed){
      current_speed -= 1;
      motor1.drive(current_speed);
      motor_data_1.current_speed = current_speed;
    } else if (motor_data_1.current_speed < motor_data_1.desired_speed){
      current_speed += 1;
      motor1.drive(current_speed);
      motor_data_1.current_speed = current_speed;
    }
}

void manage_motor(Motor &theMotor){
  if (currentMillis - previousMotorMillis >= motorInterval){
    /*
    Serial.print("desired_speed: ");
    Serial.print(desired_speed);
    Serial.print(", current_speed: ");
    Serial.println(current_speed);
    */
    // Check speed and adjust
    if (desired_speed > current_speed){
      current_speed += 1;
      theMotor.drive(current_speed);
    } else if (desired_speed < current_speed){
      current_speed -= 1;
      theMotor.drive(current_speed);
    } 
    previousMotorMillis += motorInterval;
  }
  // Nothing to do in this case
}

void test_accelerate(Motor &theMotor){
  int interval = 250;  // Sounds better if we slow acceleration as prop turns faster
  for (int i=10; i<256; i+=1){
    if (i > 220){
      interval = 500;  // slow acceleration rate
    };
    // Serial.println(i);
    theMotor.drive(i, interval);
    if (i == 64){
      Serial.println("Prop at quarter speed forward");
    } else if (i == 127){
      Serial.println("Prop at half speed forward");
    } else if (i == 190){
      Serial.println("Prop at three quarter speed forward");
    };
  };
  Serial.println("Prop at full speed forward");
};

void test_raccelerate(Motor &theMotor){
  int interval = 250;  // Sounds better if we slow acceleration as prop turns faster
  for (int i=-10; i>-256; i-=1){
    if (i < -220){
      interval = 500;  // slow acceleration rate
    };
    // Serial.println(i);
    if (i == -64){
      Serial.println("Prop at quarter speed reverse");
    } else if (i == -127){
      Serial.println("Prop at half speed reverse");
    } else if (i == -190){
      Serial.println("Prop at three quarter speed reverse");
    };
    theMotor.drive(i, interval);
  };
  Serial.println("Prop at full speed reverse"); 
};

void new_test_motors(){
  Serial.println("Test motors: running up motor1 to full speed forward");
  test_accelerate(motor1);
  delay(10000);
  motor1.brake();
  delay(1000);
  Serial.println("Test motors: running up motor1 to full speed reverse");
  test_raccelerate(motor1);
  delay(10000);
  motor1.brake();
  Serial.println("Test motors: running up motor2 to full speed forward");
  test_accelerate(motor2);
  delay(10000);
  motor2.brake();
  delay(1000);
  Serial.println("Test motors: running up motor2 to full speed reverse");
  test_raccelerate(motor2);
  delay(10000);
  motor2.brake();
}


void accelerate(){
  int interval = 250;  // Sounds better if we slow acceleration as prop turns faster
  for (int i=10; i<256; i+=1){
    if (i > 220){
      interval = 500;  // slow acceleration rate
    };
    // Serial.println(i);
    motor1.drive(i, interval);
    if (i == 64){
      Serial.println("Prop at quarter speed");
    } else if (i == 127){
      Serial.println("Prop at half speed");
    } else if (i == 190){
      Serial.println("Prop at three quarter speed");
    };
  };
  Serial.println("Prop at full speed forward");
};

void raccelerate(){
  int interval = 250;  // Sounds better if we slow acceleration as prop turns faster
  for (int i=-10; i>-256; i-=1){
    if (i < -220){
      interval = 500;  // slow acceleration rate
    };
    // Serial.println(i);
    if (i == -64){
      Serial.println("Prop at quarter reverse speed");
    } else if (i == -127){
      Serial.println("Prop at half reverse speed");
    } else if (i == -190){
      Serial.println("Prop at three quarter reverse speed");
    };
    motor1.drive(i, interval);
  };
  Serial.println("Prop at full speed reverse"); 
};

void test_motors()
{

   Serial.println("Starting test sequence");
   //Use of the drive function which takes as arguements the speed
   //and optional duration.  A negative speed will cause it to go
   //backwards.  Speed can be from -255 to 255.  Also use of the 
   //brake function which takes no arguements.
   Serial.println("  Motor 1: Full speed forward for 10 seconds");
   delay(500);
   motor1.drive(155,10000);
   Serial.println("  Motor 1: Full speed reverse for 10 seconds");
   delay(500);
   motor1.drive(-155,10000);
   Serial.println("  Motor 1: Brake. Delay two seconds");
   delay(500);
   motor1.brake();
   delay(2000);
   
   //Use of the drive function which takes as arguements the speed
   //and optional duration.  A negative speed will cause it to go
   //backwards.  Speed can be from -255 to 255.  Also use of the 
   //brake function which takes no arguements.
   Serial.println("  Motor 2 Full speed forward for 10 seconds");
   delay(500);
   motor2.drive(255,10000);
   Serial.println("  Motor 2 Full speed reverse for 10 seconds");
   delay(500);
   motor2.drive(-255,10000);
   Serial.println("  Motor 2: Brake. Delay two seconds");
   delay(500);
   motor2.brake();
   delay(2000);
   
   //Use of the forward function, which takes as arguments two motors
   //and optionally a speed.  If a negative number is used for speed
   //it will go backwards
   Serial.println("  Motor 1: forward. Motor 2: forward. Both half speed.");
   delay(500);
   forward(motor1, motor2, 150);
   delay(2000);
   
   //Use of the back function, which takes as arguments two motors 
   //and optionally a speed.  Either a positive number or a negative
   //number for speed will cause it to go backwards
   Serial.println("  Motor 1: reverse. Motor 2: reverse. Both half speed.");
   delay(500);
   back(motor1, motor2, -150);
   delay(2000);
   
   //Use of the brake function which takes as arguments two motors.
   //Note that functions do not stop motors on their own.
   Serial.println("  Motor 1: brake. Motor 2: brake.");
   delay(500);
   brake(motor1, motor2);
   delay(2000);
   
   //Use of the left and right functions which take as arguements two
   //motors and a speed.  This function turns both motors to move in 
   //the appropriate direction.  For turning a single motor use drive.
   Serial.println("  Motor 1: left. Motor 2: left. Both third speed.");
   delay(500);
   left(motor1, motor2, 100);
   delay(2000);
   Serial.println("  Motor 1: right. Motor 2: right. Both third speed.");
   delay(500);
   right(motor1, motor2, 100);
   delay(2000);
   
   //Use of brake again.
   Serial.println("  Motor 1: brake. Motor 2: brake.");
   delay(500);
   brake(motor1, motor2);
   delay(2000);

   Serial.println("Testing accelerate function on motor 1");
   delay(500);
   accelerate();
   Serial.println("Running 10 seconds");
   delay(10000);

   //Use of brake again.
   Serial.println("  Motor 1: brake.");
   delay(500);
   brake(motor1, motor2);
   delay(2000);
   
   Serial.println("Testing reverse accelerate function on motor 1");
   delay(500);
   raccelerate();
   Serial.println("Running 10 seconds");
   delay(10000);

   //Use of brake again.
   Serial.println("  Motor 1: brake.");
   delay(500);
   brake(motor1, motor2);
   delay(2000);
};
#endif // MOTOR_CONTROL_H

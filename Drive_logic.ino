void Drive(){

  int joy2_x = data.joystick2_x;
  Serial.print(joy2_x);
  Serial.print(" , ");

  if (joy2_x > 505 && joy2_x < 525) {
    Serial.print(servoMiddlevalue);
    myservo.write(servoMiddlevalue);
  }

  if (joy2_x <= 505) {
    int angle = map(joy2_x, 505, 0, servoMiddlevalue, servoRightvalue);
    // int i = map(joy2_x, 505, 0, 0, 505);
    // int angle = (pow(CONSTANT(505,servoMiddlevalue,servoRightvalue),i)+servoRightvalue);
    // angle = map(angle, servoRightvalue,servoMiddlevalue,servoMiddlevalue,servoRightvalue);
    angle = constrain(angle,servoRightvalue,servoMiddlevalue);
    Serial.print(angle);
    myservo.write(angle);
  }

  if (joy2_x >= 525) {
    int angle = map(joy2_x, 525, 1023, servoMiddlevalue, servoLeftvalue);
    // int i = map(joy2_x, 520, 1023, 0, 503);
    // int angle = (pow(CONSTANT(503,servoLeftvalue,servoMiddlevalue),i)+servoMiddlevalue);
    angle = constrain(angle,servoMiddlevalue,servoLeftvalue);
    Serial.print(angle);
    myservo.write(angle);
  }

  int joy1_y = data.joystick1_y;
  Serial.print(" ; ");
  Serial.print(joy1_y);
  Serial.print(" , ");

  if (joy1_y > 495 && joy1_y < 515) {
    stopCar();
    Serial.print("0 , ");
      lastTime = millis();
      if (firstTime == 0) { firstTime = lastTime; }
      time = lastTime - firstTime;
      if(time>20000) { time = 100; }
      if(time>=100) { brakeCar(); }
      Serial.println(time);             
    pwm = 0;
  }

  if (joy1_y <= 495) {
    stopCar();
    firstTime = 0;
    if(joy1_y<50 && (pwm==0 || pwm<30)){
      stopCar();
      delay(10);
      brakeCar();
      delay(90);
      Serial.println("Brake");
    }else if(joy2_x <= 200 || joy2_x >= 820){
      int i = map(joy1_y, 495, 0, 0, 495);
      //int speed = map(i, 0, 495, 0, 140);
      int speed = (pow(CONSTANT(495,maxPWM,minPWM),i)+(minPWM-1));
      constrain(speed,minPWM,maxPWM);
      Serial.println(speed);
      stopCar();
      rotateMotor(CW,frontandrear,(speed+PWMboost-18));
      pwm = speed;
    }else{
      int i = map(joy1_y, 495, 0, 0, 495);
      //int speed = map(i, 0, 495, 0, 140);
      int speed = (pow(CONSTANT(495,maxPWM,minPWM),i)+(minPWM-1));
      constrain(speed,minPWM,maxPWM);
      Serial.println(speed);
      stopCar();
      rotateMotor(CW,frontandrear,speed);
      if(speed<(minPWM+2) && pwm == 0){
        Serial.println(speed+PWMboost);
        stopCar();
        rotateMotor(CW,frontandrear,speed+PWMboost-15);
        delay(30);
        rotateMotor(CW,frontandrear,speed+PWMboost);
        delay(140);
        rotateMotor(CW,frontandrear,speed+PWMboost-15);
        delay(30);
      }
      pwm = speed;
    }
  }

  if (joy1_y >= 515) {
    stopCar();
    firstTime = 0;
    if(joy1_y>970 && (pwm==0 || pwm<30)){
      stopCar();
      delay(10);
      brakeCar();
      delay(90);
      Serial.println("Brake");
    }else if(joy2_x <= 200 || joy2_x >= 820){
      int i = map(joy1_y, 515, 1023, 0, 508);
      //int speed = map(i, 0, 508, 0, 140);
      int speed = (pow(CONSTANT(508,maxPWM,minPWM),i)+(minPWM-1));
      constrain(speed,minPWM,maxPWM);
      Serial.println(speed);
      stopCar();
      rotateMotor(CCW,frontandrear,(speed+PWMboost-18));
      pwm = speed;
    }else{
      int i = map(joy1_y, 515, 1023, 0, 508);
      //int speed = map(i, 0, 508, 0, 140);
      int speed = (pow(CONSTANT(508,maxPWM,minPWM),i)+(minPWM-1));
      constrain(speed,minPWM,maxPWM);
      Serial.println(speed);
      stopCar();
      rotateMotor(CCW,frontandrear,speed);
      if(speed<(minPWM+2) && pwm == 0){
        Serial.println(speed+PWMboost);
        stopCar();
        rotateMotor(CCW,frontandrear,speed+PWMboost-15);
        delay(30);
        rotateMotor(CCW,frontandrear,speed+PWMboost);
        delay(140);
        rotateMotor(CCW,frontandrear,speed+PWMboost-15);
        delay(30);
      }
      pwm = speed;
    }
  }
}
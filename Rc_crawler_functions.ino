void resetData() {
  data.joystick1_y = 505;
  data.joystick2_x = 517;
}

void stopCar() {
  digitalWrite(D0, LOW);
  digitalWrite(D1, LOW);
  digitalWrite(D2, LOW);
  digitalWrite(D3, LOW);
}

void brakeCar() {
  digitalWrite(D0, HIGH);
  digitalWrite(D1, HIGH);
  digitalWrite(D2, HIGH);
  digitalWrite(D3, HIGH);
}

double CONSTANT(double x, double y, double min_y){
  double value = pow((y+1-min_y), (1/x));
  return value;
}

void printReadings(){
  int x = radio.available();
  Serial.print(x);
  Serial.print(" ");
  Serial.print(currentTime - lastReceiveTime);
  Serial.print(" joy1_y: ");
  Serial.print(data.joystick1_y);
  Serial.print(" joy2_x: ");
  Serial.println(data.joystick2_x);
}

void rotateMotor(bool direction, int motor, int speed){
  if(motor == 1){
    if(direction == true){
      analogWrite(D0, speed);
      digitalWrite(D1, LOW);
      digitalWrite(D2, LOW);
      digitalWrite(D3, LOW);
    }else{
      digitalWrite(D0, LOW);
      analogWrite(D1, speed);
      digitalWrite(D2, LOW);
      digitalWrite(D3, LOW);
    }
  }
  if(motor == 2){
    if(direction == true){
      analogWrite(D2, speed);
      digitalWrite(D3, LOW);
      digitalWrite(D0, LOW);
      digitalWrite(D1, LOW);
    }else{
      digitalWrite(D2, LOW);
      analogWrite(D3, speed);
      digitalWrite(D0, LOW);
      digitalWrite(D1, LOW);
    }
  }
  if(motor == 3){
    if(direction == true){
      analogWrite(D0, speed);
      digitalWrite(D1, LOW);
      analogWrite(D2, speed);
      digitalWrite(D3, LOW);
    }else{
      digitalWrite(D0, LOW);
      analogWrite(D1, speed);
      digitalWrite(D2, LOW);
      analogWrite(D3, speed);
    }
  }
}

// void countPulse() {
//   count++;
// }

// void readRPM() {
//   currentTime = millis()
//   if(currentTime-previousTime > 800){
//     int pulses = count;
//     measuredRPM = (pulses * 60 * 10) / (8 * 5);
//     count = 0;
//     previousTime = millis();
//   }
// }
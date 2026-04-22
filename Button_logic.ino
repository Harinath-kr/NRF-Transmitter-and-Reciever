// void Button(){
//   bool currentState = digitalRead(joy1_button);
//   if(currentState == LOW && lastState_joy1 == HIGH){
//     if (millis() - lastDebounceTime_joy1 > debounceDelay){
//       data.joystick1_button = !data.joystick1_button;
//       Serial.print("joy1_button: ");
//       Serial.println(data.joystick1_button);
//       lastDebounceTime_joy1 = millis();
//     }
//   }
//   lastState_joy1 = currentState;

//   currentState = digitalRead(joy2_button);
//   if(currentState == LOW && lastState_joy2 == HIGH){
//     if (millis() - lastDebounceTime_joy2 > debounceDelay){
//       data.joystick2_button = !data.joystick2_button;
//       Serial.print("joy2_button: ");
//       Serial.println(data.joystick2_button);
//       lastDebounceTime_joy2 = millis();
//     }
//   }
//   lastState_joy2 = currentState;
// }

// void toggleButton1() {
//   if(data.joystick1_button == HIGH){
//     data.joystick1_button = 0;
//   }else{
//     data.joystick1_button = 1;
//   }
// }

// void toggleButton2() {
//   if(data.joystick2_button == HIGH){
//     data.joystick2_button = 0;
//   }else{
//     data.joystick2_button = 1;
//   }
// }

void toggleButton1() {
  if (millis() - lastDebounceTime_joy1 > debounceDelay){
    data.joystick1_button = !data.joystick1_button;
    lastDebounceTime_joy1 = millis();
  }
}

void toggleButton2() {
  if (millis() - lastDebounceTime_joy1 > debounceDelay){
    data.joystick2_button = !data.joystick2_button;
    lastDebounceTime_joy2 = millis();
  }
}
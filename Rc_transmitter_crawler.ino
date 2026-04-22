#include<SPI.h>
#include<nRF24L01.h>
#include<RF24.h>

#define joy1_x A0
#define joy1_y A1
#define joy1_button 3
#define joy2_x A4
#define joy2_y A3
#define joy2_button 2

bool lastState_joy1 = HIGH;
bool lastState_joy2 = HIGH;
unsigned long lastDebounceTime_joy1 = 0;
unsigned long lastDebounceTime_joy2 = 0;
const unsigned long debounceDelay = 500;

RF24 radio(9,10);
const byte address[6] = "00001";


struct Data_Package {
  int joystick1_x;
  int joystick1_y;
  int joystick2_x;
  int joystick2_y; 
  volatile int joystick1_button;
  volatile int joystick2_button;
  // int joystick_x;
  // int joystick_y;
};

Data_Package data;

void setup() {
  Serial.begin(9600);
  pinMode(joy1_x,INPUT);
  pinMode(joy1_y,INPUT);
  pinMode(joy2_x,INPUT);
  pinMode(joy2_y,INPUT);
  pinMode(joy1_button,INPUT_PULLUP);
  pinMode(joy2_button,INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(3),toggleButton1,RISING);
  attachInterrupt(digitalPinToInterrupt(2),toggleButton2,RISING);
  radio.begin();
  // delay(100);
  radio.openWritingPipe(address);
  radio.setAutoAck(false);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening();

  // data.joystick_x = 127;
  // data.joystick_y = 127;
  data.joystick1_x = 510;
  data.joystick1_y = 505;
  data.joystick2_x = 517;
  data.joystick2_y = 501;
  data.joystick1_button = HIGH;
  data.joystick2_button = HIGH; 
}

void loop() {

  // delay(1000);

  // Button();

  // data.joystick_x = map(analogRead(A0), 0,1023, 0,255);
  // data.joystick_y = map(analogRead(A1), 0,1023, 0,255);

  data.joystick1_x = analogRead(joy1_x);
  data.joystick1_y = analogRead(joy1_y);
  data.joystick2_x = analogRead(joy2_x);
  data.joystick2_y = analogRead(joy2_y);

  Serial.print("joy1_x: ");
  Serial.print(data.joystick1_x);
  Serial.print(" joy1_y: ");
  Serial.print(data.joystick1_y);
  Serial.print(" joy2_x: ");
  Serial.print(data.joystick2_x);
  Serial.print(" joy2_y: ");
  Serial.print(data.joystick2_y);
  Serial.print(" joy1_button: ");
  Serial.print(data.joystick1_button);
  Serial.print(" joy2_button: ");
  Serial.println(data.joystick2_button);

  radio.write(&data, sizeof(Data_Package));
  delay(20);
}

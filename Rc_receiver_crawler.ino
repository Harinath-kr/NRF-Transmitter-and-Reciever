#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <ServoTimer2.h>
#include <math.h>

//#define PWMA 6
#define D0 9
#define D1 10
//#define PWMB 3
#define D2 6
#define D3 5
#define servopin 3

unsigned long lastTime = 0;
unsigned long firstTime = 0;
unsigned long presentTime = 0;
unsigned long time = 0;
bool passedTroughCenter = true;
bool CW = true;
bool CCW = false;
int pwm = 0;
int front = 1;
int rear = 2;
int frontandrear = 3;
int servoLeftvalue = 1800;
int servoRightvalue = 1080;
int servoMiddlevalue = 1470;
int minPWM = 25;
int maxPWM = 120;
int PWMboost = 30;
// volatile int count = 0;
// long currentTime = 0;
// long previousTime = 0;
// int measuredRPM = 0;
// int requiredRPM = 0;
// float Kp = 0;
// float Kd = 0;
// float error = 0;
// float previous_error = 0;
// float dt = 0;
// float d_error = 0;

ServoTimer2 myservo;

RF24 radio(7, 8);
const byte address[6] = "00001";

unsigned long lastReceiveTime = 0;
unsigned long currentTime = 0;

struct Data_Package {
  int joystick1_x;
  int joystick1_y;
  int joystick2_x;
  int joystick2_y; 
  int joystick1_button;
  int joystick2_button;
  // int joystick_x;
  // int joystick_y;
};

Data_Package data;

void setup() {

  Serial.begin(9600);
  myservo.attach(servopin);
  pinMode(D0, OUTPUT);
  pinMode(D1, OUTPUT);
  pinMode(D2, OUTPUT);
  pinMode(D3, OUTPUT);

  // pinMode(2, INPUT_PULLUP);
  // attachInterrupt(digitalPinToInterrupt(2),countPulse,RISING);

  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setAutoAck(false);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_HIGH);
  radio.startListening();
  myservo.write(90);
  resetData();

}

void loop() {

  if (radio.available()) {
    radio.read(&data, sizeof(Data_Package));
    lastReceiveTime = millis();
  }
  currentTime = millis();
  if (currentTime - lastReceiveTime > 1000) {
    resetData();
  }

  Drive();
}


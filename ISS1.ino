//Motors
int pinLeftMotorSpeed = 5;
int pinLeftMotorForward = A0;
int pinLeftMotorReverse = A1;
int pinLeftEncoder = 2;

int pinRightMotorSpeed = 6;
int pinRightMotorForward = A2;
int pinRightMotorReverse = A3;
int pinRightEncoder = 3;

volatile long left_encoder_count=0;
volatile long right_encoder_count=0;

int speed = 0;

//Sensors
#define TRIGER_PIN 11
#define ECHO_PIN 12

int pinAnalogIRLeft = A4;
int pinDigitalIRLeft = 7;

int pinAnalogIRRight = A5;
int pinDigitalIRRight = 8;

long duration;
int distance;

volatile bool b_ = false;
volatile bool i_ = false;

#define SERIAL_BAUD_RATE 9600

void setup() {

  Serial.begin(SERIAL_BAUD_RATE);
  Serial.println("Arduino ready for communication!");

  //Motors
  pinMode(pinLeftMotorSpeed, OUTPUT);
  analogWrite(pinLeftMotorSpeed, 0);
  pinMode(pinLeftMotorForward, OUTPUT);
  pinMode(pinLeftMotorReverse, OUTPUT);

  pinMode(pinRightMotorSpeed, OUTPUT);
  analogWrite(pinRightMotorSpeed, 0);
  pinMode(pinRightMotorForward, OUTPUT);
  pinMode(pinRightMotorReverse, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(pinLeftEncoder), left_encoder, RISING);
  attachInterrupt(digitalPinToInterrupt(pinRightEncoder), right_encoder, RISING);

  //Sensors
  pinMode(TRIGER_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(pinAnalogIRLeft, INPUT);
  pinMode(pinDigitalIRLeft, INPUT);

  pinMode(pinAnalogIRRight, INPUT);
  pinMode(pinDigitalIRRight, INPUT);

}

void left_encoder(){
  left_encoder_count++;  
}

void right_encoder(){
  right_encoder_count++;  
}

void swap_motors() {

  analogWrite(pinLeftMotorSpeed, 0);
  analogWrite(pinRightMotorSpeed, 0);

  detachInterrupt(digitalPinToInterrupt(pinLeftEncoder));
  detachInterrupt(digitalPinToInterrupt(pinRightEncoder));

  int temp;
  temp = pinLeftMotorSpeed;
  pinLeftMotorSpeed = pinRightMotorSpeed;
  pinRightMotorSpeed = temp;

  temp = pinLeftMotorForward;
  pinLeftMotorForward = pinRightMotorForward;
  pinRightMotorForward = temp;

  temp = pinLeftMotorReverse;
  pinLeftMotorReverse = pinRightMotorReverse;
  pinRightMotorReverse = temp;

  temp = pinLeftEncoder;
  pinLeftEncoder = pinRightEncoder;
  pinRightEncoder = temp;

  attachInterrupt(digitalPinToInterrupt(pinLeftEncoder), left_encoder, RISING);
  attachInterrupt(digitalPinToInterrupt(pinRightEncoder), right_encoder, RISING);

}

void swap_sensors() {
  int temp;

  temp = pinAnalogIRLeft;
  pinAnalogIRLeft = pinAnalogIRRight;
  pinAnalogIRRight = temp;

  temp = pinDigitalIRLeft;
  pinDigitalIRLeft = pinDigitalIRRight;
  pinDigitalIRRight = temp;
}

void front_back_swap(){
  swap_motors();
  swap_sensors();
}

void left_foward(){
  digitalWrite(pinLeftMotorReverse, LOW);
  digitalWrite(pinLeftMotorForward, HIGH);
}

void right_foward(){
  digitalWrite(pinRightMotorForward, LOW);
  digitalWrite(pinRightMotorReverse, HIGH);
}

void left_backward(){
  digitalWrite(pinLeftMotorForward, LOW);
  digitalWrite(pinLeftMotorReverse, HIGH);
}


void right_backward(){
  digitalWrite(pinRightMotorReverse, LOW);
  digitalWrite(pinRightMotorForward, HIGH);
}

void reset_counter(){
  left_encoder_count=0;
  right_encoder_count=0;
}

void M(long dist){
  reset_counter();

  if (dist >= 0){
    left_foward();
    right_foward();
  }
  else{
    dist = dist *(-1);
    left_backward();
    right_backward();
  }

  char s;
  while(right_encoder_count < dist && left_encoder_count < dist){

    if (b_){
      B(0);
    }

    if (i_){
      I(0);
    }

    if(Serial.available()){
      s = Serial.read();
      if(s == 'S'){
        Serial.println("Stopped");
        break;
      }
    }

    delay(5);
  }
  
  S();
}

void R(long deg){
  reset_counter();

  if (deg >= 0){
    left_foward();
    right_backward();
  }
  else{
    deg = deg *(-1);
    left_backward();
    right_foward();
  }

  char s;
  while(right_encoder_count < deg && left_encoder_count < deg){

    if (b_){
      B(0);
    }

    if (i_){
      I(0);
    }

    if(Serial.available()){
      s = Serial.read();
      if(s == 'S'){
        Serial.println("Stopped");
        break;
      }
    }

    delay(5);
  }
  
  S();
}

void V(long speed) {
  speed = constrain(speed, 0, 255);
  analogWrite(pinLeftMotorSpeed, speed);
  analogWrite(pinRightMotorSpeed, speed);
}

void S() {
  digitalWrite(pinLeftMotorForward, LOW);
  digitalWrite(pinLeftMotorReverse, LOW);
  digitalWrite(pinRightMotorForward, LOW);
  digitalWrite(pinRightMotorReverse, LOW);
}

void B(long x){
  if(x == 0){
    digitalWrite(TRIGER_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIGER_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIGER_PIN, LOW);
    duration = pulseIn(ECHO_PIN, HIGH, 500000);
    distance = duration * 0.034 / 2;
    Serial.print("D: ");
    Serial.println(distance);
  }
  else if (x == 1){
    if (b_) {
      b_ = false;
      Serial.println("B - off");
    }
    else {
      b_ = true;
      Serial.println("B - on");
    }
  }
}

void I(long x) {
  if(x == 0){
    Serial.print("a L: ");
    Serial.print(analogRead(pinAnalogIRLeft));
    Serial.print(" R: ");
    Serial.print(analogRead(pinAnalogIRRight));
    Serial.print(" | d L: ");
    Serial.print(digitalRead(pinDigitalIRLeft));
    Serial.print(" R: ");
    Serial.println(digitalRead(pinDigitalIRRight));
  }
  else if (x == 1){
    if (i_) {
      i_ = false;
      Serial.println("I - off");
    }
    else {
      i_ = true;
      Serial.println("I - on");
    }
  }
}

void loop() {

  if (Serial.available() > 0) {
    volatile char command = Serial.read();
    delay(5);
    volatile long val = Serial.parseInt();
  
    Serial.print("Recieved: "); 
    Serial.print(command); 
    Serial.print(" ");
    Serial.println(val);
    

    if (command == 'M') {
      Serial.print("Executing M" );
      Serial.println(val);
      M(val);
      Serial.println("Executed");
    }
    else if (command == 'R') {
      Serial.print("Executing R ");
      Serial.println(val);
      R(val);
      Serial.println("Executed");
    }
    else if (command == 'V') {
      Serial.print("Executing V ");
      Serial.println(val);
      V(val);
      Serial.println("Executed");
    }
    else if (command == 'S') {
      Serial.println("Executing S");
      S();
      Serial.println("Executed");
    }
    else if (command == 'B') {
      Serial.print("Executing B ");
      Serial.println(val);
      B(val);
      Serial.println("Executed");
    } 
    else if (command == 'I') {
      Serial.print("Executing I ");
      Serial.println(val);
      I(val);
      Serial.println("Executed");
    } 

    else if (command == 'X') {
      Serial.println("Swapping motors");
      swap_motors();
      Serial.println("Executed");
    } 
    else if (command == 'Y') {
      Serial.println("Swapping sensors");
      swap_sensors();
      Serial.println("Executed");
    } 
    else if (command == 'Z') {
      Serial.println("Swapping front/back");
      front_back_swap();
      Serial.println("Executed");
    } 
  }

}

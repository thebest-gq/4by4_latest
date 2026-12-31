#include <SoftwareSerial.h>

// Bluetooth pins
SoftwareSerial BT(2, 3); // RX, TX

// Maker Drive motor pins (PWM capable)
#define IN1 6    // Left motor backward
#define IN2 5    // Left motor forward
#define IN3 10   // Right motor backward
#define IN4 11   // Right motor forward

// IR sensor pins
#define IR_FRONT 7
#define IR_LEFT 8
#define IR_RIGHT 12

int leftSpeed = 255;
int rightSpeed = 255;
int minSpeed = 80;

bool autonomousMode = false; // track autonomous mode

char lastTurn = 'R'; // stores last successful turn

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(IR_FRONT, INPUT);
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);

  Serial.begin(9600);
  BT.begin(9600);

  Serial.println("Car Ready! Bluetooth + Autonomous Mode");
}

// ====================
// Movement functions
// ====================

void forward() {
  analogWrite(IN1, 0);
  analogWrite(IN2, leftSpeed);
  analogWrite(IN3, 0);
  analogWrite(IN4, rightSpeed);
}

void backward() {
  analogWrite(IN1, leftSpeed);
  analogWrite(IN2, 0);
  analogWrite(IN3, rightSpeed);
  analogWrite(IN4, 0);
}

void left() {
  // Left motor forward, right motor backward
  analogWrite(IN1, leftSpeed);
  analogWrite(IN2, 0);
  analogWrite(IN3, 0);
  analogWrite(IN4, rightSpeed);
}

void right() {
  // Left motor backward, right motor forward
  analogWrite(IN1, 0);
  analogWrite(IN2, leftSpeed);
  analogWrite(IN3, rightSpeed);
  analogWrite(IN4, 0);
}

void stopCar() {
  analogWrite(IN1, 0);
  analogWrite(IN2, 0);
  analogWrite(IN3, 0);
  analogWrite(IN4, 0);
}

// ====================
// Diagonal movement
// ====================

void forwardRight() {
  analogWrite(IN1, 0);
  analogWrite(IN2, leftSpeed);
  analogWrite(IN3, max(rightSpeed / 2, minSpeed));
  analogWrite(IN4, 0);
}

void forwardLeft() {
  analogWrite(IN1, 0);
  analogWrite(IN2, max(leftSpeed / 2, minSpeed));
  analogWrite(IN3, 0);
  analogWrite(IN4, rightSpeed);
}

void backwardRight() {
  analogWrite(IN1, leftSpeed);
  analogWrite(IN2, 0);
  analogWrite(IN3, 0);
  analogWrite(IN4, max(rightSpeed / 2, minSpeed));
}

void backwardLeft() {
  analogWrite(IN1, 0);
  analogWrite(IN2, max(leftSpeed / 2, minSpeed));
  analogWrite(IN3, rightSpeed);
  analogWrite(IN4, 0);
}

// ====================
// Autonomous function
// ====================

void autonomous() {

  int front = digitalRead(IR_FRONT);
  int leftSensor = digitalRead(IR_LEFT);
  int rightSensor = digitalRead(IR_RIGHT);

  leftSpeed = 120;
  rightSpeed = 120;

  // if (front == LOW) {
  //   backward();
  //   delay(300);
  //   right();
  //   delay(300);
  // }else {
  //   forward();
  // }

  // if (left == LOW) {
  //   backward();
  //   delay(300);
  //   right();
  //   delay(300);
  // }else {
  //   forward();
  // }

  // if (right == LOW) {
  //   backward();
  //   delay(300);
  //   left();
  //   delay(300);
  // }else {
  //   forward();
  // }
  // delay(50);

  if (front == LOW) { // obstacle ahead
    Serial.println("front");
    stopCar();
    delay(50);

    // Step 1: Back up slightly
    backward();
    delay(100);

    stopCar();
    delay(50);

    // Step 2: Turn based on last turn
    if (lastTurn == 'R') {

      if (rightSensor == LOW) {
        left();
        delay(100);
        lastTurn = 'L';

      }else if (leftSensor == LOW) {
        right();
        delay(100);
        lastTurn = 'R';

      }else { // both blocked
        backward();
        delay(100);

        left();
        delay(100);

        lastTurn = 'L';
      }

    }else if (lastTurn == 'L') {

      if (leftSensor == LOW) {
        right();
        delay(100);
        lastTurn = 'R';

      }else if (rightSensor == LOW) {
        left();
        delay(100);
        lastTurn = 'L';

      }else { // both blocked
        backward();
        delay(100);

        right();
        delay(100);

        lastTurn = 'L';
      }
    }

    stopCar();
    delay(100);

  }else if (rightSensor == LOW) {
    left();
    delay(200);
    lastTurn = 'L';

  }else if (leftSensor == LOW) {
    right();
    delay(200);
    lastTurn = 'R';

  }
  else {
    forward(); // path clear 
  }
}

// ====================
// Main loop
// ====================

void loop() {
  
  if (BT.available()) {

    char command = BT.read();

    if (command == '\n' || command == '\r') {
      return;
    }

    Serial.print("Command: ");
    Serial.println(command);

    // Speed modes
    if (command == '1') {
      leftSpeed = 255;
      rightSpeed = 255;
      Serial.println("Mode 1");
    }
    else if (command == '2') {
      leftSpeed = 180;
      rightSpeed = 180;
      Serial.println("Mode 2");
    }
    else if (command == '3') {
      leftSpeed = 120;
      rightSpeed = 120;
      Serial.println("Mode 3");
    }

    // Activate autonomous mode
    else if (command == '4') {
      autonomousMode = true;
      Serial.println("Autonomous Mode Activated");
    }

    // Stop / deactivate autonomous mode
    else if (command == 'S') {
      autonomousMode = false;
      stopCar();
      Serial.println("Autonomous Mode Deactivated / Stop");
    }

    // Manual control only if autonomous mode is disabled
    else if (!autonomousMode) {

      Serial.println(command);

      switch (command) {

        case 'F':
          forward();
          break;
        case 'B':
          backward();
          break;
        case 'L':
          left();
          break;
        case 'R':
          right();
          break;
        case 'H':
          forwardRight();
          break;
        case 'G':
          forwardLeft();
          break;
        case 'I':
          backwardRight();
          break;
        case 'J':
          backwardLeft();
          break;
        default:
          stopCar();
          break;
      }
    }
  }

  // Autonomous control loop
  if (autonomousMode) {
    autonomous();
  }
}
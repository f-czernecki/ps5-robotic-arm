#include <Wire.h>
#include "PCA9685.h"

ServoDriver servo;

const int startAngles[4] = {100, 100, 120,180};
int currentAngles[4] = {0, 0, 0, 0};
const int homingAngles[4] = {0, 90, 95, 130};
const int resetAngles[4] = {0, 90, 90, 180};
//Limits of used servos
const int low_limits[4] = {0, 0, 0, 130};
const int high_limits[4] = {270, 180, 180,180};

void setup() {
  Wire.begin();
  Serial.begin(9600);
  servo.init(0x7f);
  //Moving to starting positions
  for (int i = 0; i < 4; i++) {
    servo.setAngle(i + 1, startAngles[i]);
    currentAngles[i] = startAngles[i];
    delay(60);
  }
}
//Helper function for moving servos
void moveServo(int servoIndex, int inc_point){
  currentAngles[servoIndex] += inc_point;
  currentAngles[servoIndex] = constrain(currentAngles[servoIndex], low_limits[servoIndex], high_limits[servoIndex]);
  servo.setAngle(servoIndex + 1, currentAngles[servoIndex]);
}
//Helper function for homing/reset
void moveTo(const int targetAngles[]){
  for (int i = 0; i < 4; i++){
    servo.setAngle(i + 1, targetAngles[i]);
    currentAngles[i] = targetAngles[i];
    delay(60);
  }
}

void loop() {
  while (Serial.available() > 0) {
    String x = Serial.readStringUntil('\n');
    x.trim(); 

    if (x == "exit") {
      moveTo(homingAngles);
    }
    else if (x == "reset") {
      moveTo(resetAngles);
    }
    else if (x == "1") {
      moveServo(0, 1);  
    }
    else if (x == "-1") {
      moveServo(0, -1); 
    }
    else if (x == "2") {
      moveServo(1, 1);  
    }
    else if (x == "-2") {
      moveServo(1, -1); 
    }
    else if (x == "3") {
      moveServo(2, 1); 
    }
    else if (x == "-3") {
      moveServo(2, -1); 
    }
    else if (x == "4") {
      moveServo(3, 1); 
    }
    else if (x == "-4") {
      moveServo(3, -1); 
    }
  }
}




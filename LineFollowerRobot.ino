#include "define.h"

RobotState state     = {0};
LogValues  log_value = {0};
RobotMode  mode      = STOPPED;

bool isCalibrated = false;

void setup() {
    Serial.begin(9600);
    
    pinMode(LED, OUTPUT);
    pinMode(BUZZER, OUTPUT);
    pinMode(BTN, INPUT_PULLUP);

    setupMotors();
}

void loop() {
  checkState();
  
  switch (mode) {
    case STOPPED:
      handleStopped();
    break;
    case CALIBRATING:
      handleCalibration();
    break;
    case RUNNING:
      handleLineFollowing();
    break;
  }

  delay(5);
}

void switchState() {
  if (!isCalibrated) {
    mode = CALIBRATING;
  } else {
    mode = RUNNING;
  }
}

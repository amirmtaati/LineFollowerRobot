void handleStopped() {
  if (lap_start_ms != 0) {
    writeLogger(log_value);
  }
  
  setLED(255);
  stopMotors();
}

void handleCalibration() {
  setLED(10);
  
  if (!isCalibrated) {
    calibrateSensorValues();
    isCalibrated = true;
  }
}

void handleLineFollowing() {
  if (lap_start_ms == 0) {
    lap_start_ms = millis();
  }
   
  readSensorValues();    
  normalizeSensorValues();

  state.base_speed = 130;
  state.kP = getKp();
  //state.kP = 10;
  state.last_error = state.error;
  state.error = getError();

  float derivative = state.error - state.last_error;
  state.kD = state.kP * 2.0;
  state.correction = (state.kP * state.error) + (state.kD * derivative);

  setLED(map(state.error, 0.0, 1.0, 0, 255)); 
      
  updateMotors();
  updateLogger();
}

void handleLineLost() {
  
}

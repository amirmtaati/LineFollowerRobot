bool btn_old_val = LOW;
bool btn_val     = LOW;

/* This will return the normalized  value of the sensor at index 'idx'. A value between 0,0 and 1.0 */
float getNormalizedSensorValue(int idx) {
  if (white_values[idx] - black_values[idx] == 0) return 0;

  float normalized_value = (state.ir_values[idx] - black_values[idx]) / float(white_values[idx] - black_values[idx]);

  return constrain(normalized_value, 0.0, 1.0);
}

/* This will automatically normalize all the values of all the sensors */
void normalizeSensorValues() {
  for (int i = 0; i < N_SENSORS; i++) {
    state.normalized_values[i] = constrain(getNormalizedSensorValue(i), 0.0f, 1.0f);
  }
}

//void checkState() {
//  btn_val = digitalRead(BTN);
//
//  if ((btn_val == HIGH) && (btn_old_val == LOW)) {
//    switch (mode) {
//      case STOPPED:
//      mode = CALIBRATING;
//      break;
//      case CALIBRATING:
//      mode = RUNNING;
//      break;
//      case RUNNING:
//      mode = STOPPED;
//      break;
//    }
//    
//    delay(10);
//  }
//
//  btn_old_val = btn_val;
//}

void checkState() {
  static unsigned long lastDebounceTime = 0;
  static int debouncedState = HIGH; // Tracks the clean, stable state
  const unsigned long debounceDelay = 50; // 50ms threshold

  int currentReading = digitalRead(BTN);

  // If the switch changed (due to noise or pressing), reset the timer
  if (currentReading != btn_old_val) {
    lastDebounceTime = millis();
  }

  // If the reading has been stable longer than the debounce delay
  if ((millis() - lastDebounceTime) > debounceDelay) {
    
    // If the stabilized state is different from what we've recorded
    if (currentReading != debouncedState) {
      debouncedState = currentReading;

      // Trigger the state change ONLY on the transition to HIGH
      if (debouncedState == HIGH) {
        switch (mode) {
          case STOPPED:
            mode = CALIBRATING;
            break;
          case CALIBRATING:
            mode = RUNNING;
            break;
          case RUNNING:
            mode = STOPPED;
            break;
        }
      }
    }
  }

  // Save the raw reading for the next loop
  btn_old_val = currentReading; 
}


void setLED(int val) {
  analogWrite(LED, val);
}

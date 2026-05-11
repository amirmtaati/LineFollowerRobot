void readSensorValues() {
  for (int i = 0; i < N_SENSORS; i++) {
    state.ir_values[i] = analogRead(IR_sensors[i]);
  }
}

void calibrateSensorValues() {
    unsigned long startTime;
    long white_sum[N_SENSORS] = {0}; 
    long black_sum[N_SENSORS] = {0};
    int read_count = 0;

    // ========== 1. WHITE CALIBRATION ==========
    // Place the robot completely on the white background
    tone(BUZZER, 2000);
    startTime = millis();
    
    while (millis() - startTime < 2000) {
        readSensorValues();
        for (int i = 0; i < N_SENSORS; i++) {
            white_sum[i] += state.ir_values[i];
        }
        read_count++;
        delay(2); // Tiny delay to avoid reading faster than the ADC can handle
    }
    
    // Calculate the average
    for (int i = 0; i < N_SENSORS; i++) {
        white_values[i] = white_sum[i] / read_count;
    }
    noTone(BUZZER);

    // ========== 2. SILENCE (MOVE THE ROBOT) ==========
    // You have 3 seconds to move the sensors completely over the black line!
    delay(3000); 

    // ========== 3. BLACK CALIBRATION ==========
    tone(BUZZER, 1000);
    startTime = millis();
    read_count = 0;

    while (millis() - startTime < 2000) {
        readSensorValues();
        for (int i = 0; i < N_SENSORS; i++) {
            black_sum[i] += state.ir_values[i];
        }
        read_count++;
        delay(2);
    }
    
    // Calculate the average
    for (int i = 0; i < N_SENSORS; i++) {
        black_values[i] = black_sum[i] / read_count;
    }
    noTone(BUZZER);
}

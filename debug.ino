void printRawSensorValues() {
  Serial.print("Raw IR1 Value: "); Serial.print(state.ir_values[0]); Serial.print(", ");
  Serial.print("Raw IR2 value: "); Serial.print(state.ir_values[1]); Serial.print(", ");
  Serial.print("Raw IR3 value: "); Serial.print(state.ir_values[2]); Serial.print(", ");
  Serial.print("Raw IR4 value: "); Serial.println(state.ir_values[3]);
}

void printNormalizedSensorValues() {
  Serial.print("Normalized IR1 Value: "); Serial.print(state.normalized_values[0]); Serial.print(", ");
  Serial.print("Normalized IR2 value: "); Serial.print(state.normalized_values[1]); Serial.print(", ");
  Serial.print("Normalized IR3 value: "); Serial.print(state.normalized_values[2]); Serial.print(", ");
  Serial.print("Normalized IR4 value: "); Serial.println(state.normalized_values[3]);
}

void printMotorsSpeeds() {
   Serial.print("Left Motor Speed: "); Serial.print(state.left_speed); Serial.print(", ");
   Serial.print("Right Motor Speed: "); Serial.println(state.right_speed);
}

void printMotorsPWM() {
   Serial.print("Left Motor PWM: "); Serial.print(state.left_pwm); Serial.print(", ");
   Serial.print("Right Motor PWM: "); Serial.println(state.right_pwm);
}

void printControlParameters() {
    Serial.print("kP: "); Serial.print(state.kP); Serial.print(", ");
    Serial.print("error: "); Serial.print(state.error); Serial.print(", ");
    Serial.print("correction: "); Serial.println(state.correction);
}

void printMode() {
  Serial.print("current mode: "); Serial.println(mode);
}

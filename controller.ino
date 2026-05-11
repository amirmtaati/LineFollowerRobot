float getError() {
  float numerator = 0;
  float denominator = 0;

  for (int i = 0; i < N_SENSORS; i++) {
    float s = state.normalized_values[i];
    numerator += weights[i] * s;
    denominator += s;
  }

  if (denominator == 0) {
    return state.last_error;   
  }

  return numerator / denominator;
}

float getKp() {
  float poten_value = analogRead(POTEN);
  return (poten_value / 1023.0) * 250.0;
}

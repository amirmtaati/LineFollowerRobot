void updateLogger() {
  error_sum += state.error;
  left_speed_sum += state.left_speed;
  right_speed_sum += state.right_speed;
  if ((state.last_error > 0.05 && state.error < -0.05) || (state.last_error < -0.05 && state.error > 0.05)) {
    log_value.oscillation_count++;
   }
   float current_abs_error = abs(state.error);
   if (current_abs_error > log_value.max_error) {
        log_value.max_error = current_abs_error;
   }
  sample_count++;
}

void writeLogger(LogValues& log_values) {
  log_values.avg_error = error_sum / sample_count;
  log_values.avg_left_speed = left_speed_sum / sample_count;
  log_values.avg_right_speed = right_speed_sum / sample_count;
  log_values.kP = state.kP;
  log_values.base_speed = state.base_speed;
  log_values.lap_time_ms = millis() - lap_start_ms;

  EEPROM.put(0, log_values);
}

void printLogger(LogValues& log_value) {
  Serial.print("lap time: "); Serial.print(log_value.lap_time_ms / 1000.0); Serial.println("s");
  Serial.print("avg error: "); Serial.println(log_value.avg_error);
  Serial.print("base speed: "); Serial.println(log_value.base_speed);
  Serial.print("avg right speed: "); Serial.println(log_value.avg_right_speed);
  Serial.print("avg left speed: "); Serial.println(log_value.avg_left_speed);
}

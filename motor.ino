const int RAMP_STEP = 5;
const int MAX_PWM = 160;
const int MIN_PWM = 70;

Motor leftMotor  = {ENABLE_A, INP_1, INP_2};
Motor rightMotor = {ENABLE_B, INP_3, INP_4};   

Motor getMotor(MotorType m) {
    if (m == LEFT) {
	    return leftMotor;
    } else {
    	return rightMotor;
    }
}

void setupMotors() {
    Motor L = getMotor(LEFT);
    Motor R = getMotor(RIGHT);

    pinMode(L.enable, OUTPUT);
    pinMode(L.inp_1, OUTPUT);
    pinMode(L.inp_2, OUTPUT);

    pinMode(R.enable, OUTPUT);
    pinMode(R.inp_1, OUTPUT);
    pinMode(R.inp_2, OUTPUT);
}

void setMotorSpeed(MotorType mType, int speed) {
    Motor motor = getMotor(mType);

    speed = constrain(speed, -255, 255);
    if (speed >= 0) {
      /* Go forward */
	    analogWrite(motor.enable, speed);
	    digitalWrite(motor.inp_1, LOW);
	    digitalWrite(motor.inp_2, HIGH);
    } else {
      /* Go backward */
	    analogWrite(motor.enable, -speed);
	    digitalWrite(motor.inp_1, HIGH);
	    digitalWrite(motor.inp_2, LOW);
    }
}

void stopMotors() {
  Motor L = getMotor(LEFT);
  Motor R = getMotor(RIGHT);
  
  analogWrite(L.enable, 0);
  digitalWrite(L.inp_1, LOW);
  digitalWrite(L.inp_2, LOW);

  analogWrite(R.enable, 0);
  digitalWrite(R.inp_1, LOW);
  digitalWrite(R.inp_2, LOW);
}

int ramp(int current, int target, int step) {
  return current + constrain(target - current, -step, step); 
}

void applyMotorState(int left, int right) { 
  left  = constrain(left, -255, 255);
  right = constrain(right, -255, 255);

  setMotorSpeed(LEFT, left);
  setMotorSpeed(RIGHT, right);
}

void updateMotors() {
  int left  = state.base_speed + state.correction;
  int right = state.base_speed - state.correction; 
  
  applyMotorState(left, right);
}

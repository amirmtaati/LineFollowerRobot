#ifndef DEFINE_H
#define DEFINE_H
#include <EEPROM.h>

/* Pins on L298N which are related to motors */
/* Left motor */
const int ENABLE_A = 9;  
const int INP_1 = 3;
const int INP_2 = 4;

/* Right motor */
const int ENABLE_B = 10; 
const int INP_3 = 6;
const int INP_4 = 7;

/* Potentiameter will be used to set kP parameter */
const int POTEN = A5;

/* A push-button is used to indicate the start of the robot */
const int BTN = 13;

/* A red LED will indicate the value of error */
const int LED = 11; 

const int BUZZER = 5;

enum RobotMode {
  STOPPED,
  CALIBRATING,
  RUNNING
};

/* These variables used to eventually compute desired values to take a log of */
//bool          lap_running = false;
float         error_sum = 0;
float         left_speed_sum = 0;
float         right_speed_sum = 0;
float         last_error = 0;
unsigned long lap_start_ms = 0;
unsigned long sample_count = 0;

/* Pins related to IR sensors */
const int N_SENSORS = 4;
const int IR_1 = A0;
const int IR_2 = A1;
const int IR_3 = A2;
const int IR_4 = A4;
const int IR_sensors[4] = {IR_1, IR_2, IR_3, IR_4};

/* We have two motors, right and left */
enum MotorType {
    LEFT,
    RIGHT
};

/* Each motor on L298N has three pins, enable and two input pins. */
struct Motor {
    int enable;
    int inp_1;
    int inp_2;
};

/* This struct keeps track of the whole state of the robot */
struct RobotState {
  float ir_values[N_SENSORS];         // sensor values will be stored and accessed here.
  float normalized_values[N_SENSORS]; // Normalized values between 0.0 and 1.0 will be stored here and accessed from here. 
  float error;  
  float last_error;
  float correction;
  float kP;
  float kD;
  int   base_speed;                   // This value will be later adjusted based on "correction" value
  int   base_pwm;
  int   left_speed;
  int   right_speed;
  int   left_pwm;
  int   right_pwm;
};

/* We will log the values stored inside this struct */
struct LogValues {
  float avg_error;
  float avg_left_speed;
  float avg_right_speed;
  float kP;
  float base_speed;
  unsigned long lap_time_ms;
  unsigned long oscillation_count;
  float max_error;
  float min_error;
};

/* These values were read during calibration process */
float black_values[4];
float white_values[4];

/* Weights will be used during computing error value */
float weights[4] = {-1.0, -0.5, 0.5, 1.0};

#endif

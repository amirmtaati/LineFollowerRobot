# Arduino Line Follower Robot

A line follower robot built on Arduino UNO with a PID controller, 4 IR sensors, L298N motor driver, and EEPROM lap logging. This was the original version of the project before it was ported to ESP32 with FreeRTOS.

## Hardware

| Component | Details |
|---|---|
| Microcontroller | Arduino UNO |
| Motor driver | L298N |
| IR sensors | Analog IR sensors x 4 |
| Motors | DC gear motors x 2 |
| Indicators | LED (PWM brightness) + buzzer + push button |
| Tuning | Potentiometer for live kP adjustment |

### Wiring

**IR Sensors**

| Sensor | Pin |
|---|---|
| IR1 | A0 |
| IR2 | A1 |
| IR3 | A2 |
| IR4 | A4 |

**L298N Motor Driver**

| Signal | Pin |
|---|---|
| ENA (left enable) | 9 |
| IN1 | 3 |
| IN2 | 4 |
| ENB (right enable) | 10 |
| IN3 | 6 |
| IN4 | 7 |

**Other**

| Component | Pin |
|---|---|
| LED | 11 |
| Buzzer | 5 |
| Button | 13 |
| Potentiometer | A5 |

## How It Works

The main loop runs three phases depending on the current mode: STOPPED, CALIBRATING, or RUNNING. The button cycles through them in order. On first press, the robot enters calibration. Once calibrated, pressing again starts line following. Pressing during a run stops it and writes the lap log to EEPROM.

```
STOPPED -> (button) -> CALIBRATING -> (auto) -> STOPPED
STOPPED -> (button, already calibrated) -> RUNNING
RUNNING -> (button) -> STOPPED
```

The LED brightness is mapped to the current error value so you can see how hard the robot is correcting at a glance.

## Calibration

Calibration is a two-phase process using the buzzer as an audio cue.

1. **White phase** (2 seconds, high tone) — hold the robot over the white surface
2. **3 second gap** — move it so all sensors are over the black line
3. **Black phase** (2 seconds, low tone) — hold still over the black line

Averaged readings from each phase are stored in `white_values[]` and `black_values[]` and used to normalize sensor output to a 0.0 to 1.0 range during the run.

## PID Controller

The error is computed as a weighted centroid across the four sensors:

```
error = sum(weight[i] * normalized[i]) / sum(normalized[i])
```

Weights are `{-1.0, -0.5, 0.5, 1.0}`. The kP value is read live from a potentiometer, and kD is set to `kP * 2.0`. The correction drives the two motors in opposite directions to steer the robot back onto the line.

```
correction = (kP * error) + (kD * derivative)

left  = base_speed + correction
right = base_speed - correction
```

## Lap Logger

Every run is logged and written to EEPROM when the robot stops. The logger tracks average error, average left and right speed, oscillation count, max error, lap time, kP, and base speed. This makes it easier to compare runs and tune behavior over multiple laps without needing a serial connection.

## Project Structure

The project is split across multiple `.ino` files that Arduino compiles together:

```
LineFollowerRobot.ino   main setup and loop, state machine
define.h                pin definitions, structs, enums, globals
sensors.ino             IR sensor reading and calibration
controller.ino          error calculation, potentiometer kP reading
motor.ino               L298N motor driver, speed control
robot.ino               state handlers for stopped, calibrating, running
logger.ino              lap logging and EEPROM write
debug.ino               serial print helpers
utils.ino               normalization, button debounce, LED
```

## Building

Open `LineFollowerRobot.ino` in the Arduino IDE. All the other `.ino` files in the same folder are included automatically. Select Arduino UNO as the board, choose the correct port, and upload.

No external libraries are needed beyond the built-in `EEPROM.h`.

## Notes

This version was later ported to ESP32 with FreeRTOS, a TB6612FNG motor driver, and a live WiFi dashboard. The core PID logic and calibration routine carried over mostly unchanged. The main differences are the concurrency model, PWM resolution (8-bit here vs 12-bit on ESP32), and the addition of the web interface for runtime tuning.

The potentiometer on A5 lets you tune kP live without reflashing. Turn it up for more aggressive corrections, down if the robot oscillates. kD follows automatically at 2x kP.

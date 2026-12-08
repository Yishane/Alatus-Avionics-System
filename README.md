# Alatus-Flight-System

The flight system for the Alatus-X1 plane. It's made of two Arduino Nanos that talk to each other over nRF24L01 radios:

- **The controller** (in your hands) reads a joystick, a throttle knob and an autofly button, and sends those commands to the plane.
- **The avionics** (in the plane) reads an MPU-6050 (gyro + accelerometer) to find the plane's roll, pitch and yaw, then moves four servos (rudder, left aileron, right aileron, elevator) and runs the motor.

## PlatformIO environments

Board: `nanoatmega328new`, framework: Arduino, serial monitor at 115200 baud.

| Environment | Source folder | Port | What it does |
|---|---|---|---|
| `Avionics` | `src/Avionics/` | COM12 | The flight code that goes on the plane |
| `Controller` | `src/Controller/` | COM8 | The code for the hand controller |
| `mpu6050_Gyro_test` | `src/MPU6050_sample_codes/Gyro_testing/` | Auto | Gyro only: adds up the spin rate into angles |
| `mpu6050_accel_test` | `src/MPU6050_sample_codes/Accel_Testing/` | Auto | Accelerometer only: roll and pitch from gravity |
| `mpu6050_combined_test` | `src/MPU6050_sample_codes/MPU6050_Combined_Sample/` | Auto | Gyro + accelerometer with a complementary filter |
| `nRF_Test_Transmitter` | `src/nRF_test_codes/transmitter/` | COM8 | Radio test: sends 90 and 0 back and forth |
| `nRF_Test_Receiver` | `src/nRF_test_codes/Receiver/` | COM12 | Radio test: moves the rudder to whatever it receives |

The port numbers are set in `platformio.ini`, so change them there if your computer gives your boards different ones.

## Radio (both sides have to match)

| Item | Value |
|---|---|
| CE / CSN pins | 9 / 10 |
| Address | `"00001"` |
| Channel | `0x2F` (47) |
| Data rate / power | 2 Mbps / `RF24_PA_LOW` |

The controller sends a `Packet` every 20 ms:

| Field | Range | What it is |
|---|---|---|
| `roll_angle` | -90 to 90 | The roll angle you want, in degrees |
| `pitch_angle` | -90 to 90 | The pitch angle you want, in degrees |
| `throttle` | 1000 to 2000 | Motor power, as a pulse width in µs (1000 is off) |

## The controller

| Part | Arduino Nano pin |
|---|---|
| Joystick X (roll) | A0 |
| Joystick Y (pitch) | A1 |
| Throttle potentiometer | A2 |
| Autofly button (other leg to GND) | D3 |

- **Startup safety:** nothing gets sent until the throttle is turned all the way down (below 1010).
- **Deadband:** roll and pitch within 5° of center count as 0, so a joystick that doesn't rest perfectly in the middle doesn't steer the plane.
- **Autofly:** press the button once to turn it on, and again to turn it off. While it's on, the controller sends roll 0° and pitch 15°. If the throttle knob is above 1010, it also sends a throttle of 1500.

## The avionics

| Part | Arduino Nano pin |
|---|---|
| MPU-6050 SDA / SCL | A4 / A5 |
| Rudder servo | D3 |
| Left aileron servo | D4 |
| Right aileron servo | D5 |
| Elevator servo | D6 |
| ESC (motor) | D7 |

All servos start at 90°, since they have to be centered when installed on the plane.

### Finding the angles

The MPU code is the same as in `MPU6050_Combined.cpp`, so anything tested with the combined sample behaves the same in the flight code.

- **Keep the plane flat and still when you turn it on**, while the sensor calibrates.
- The angles update every 2 ms. Roll and pitch blend the gyro with the accelerometer (a complementary filter). Yaw comes from the gyro only, so it slowly drifts.

### Moving the surfaces

| Surface | How it's controlled | Limits (around 90°) |
|---|---|---|
| Elevator | PID on pitch | -27 / +17 |
| Ailerons | PID on roll, right one mirrored (`180 - response`) | -14 / +20 |
| Rudder | Yaw damper, `-Kd * yaw` | -20 / +20 |

Gains are `Kp = 0.5`, `Ki = 0.1`, `Kd = 0.5`.

### Fail safes

The motor gets turned off if either of these happens:

- No packet has arrived for 0.5 s (`RADIO_TIMEOUT`).
- The MPU fails to read 20 times in a row (`MAX_FAILED_READS`). A good read from either the gyro or the accelerometer resets the count.

These only cut the motor. The servos keep being controlled.

## Documentation

| File | What's in it |
|---|---|
| [Gyro test](src/MPU6050_sample_codes/Gyro_testing/documentation.md) | The gyro program, step by step |
| [Accelerometer test](src/MPU6050_sample_codes/Accel_Testing/documentation.md) | The accelerometer program, step by step |
| [Combined test](src/MPU6050_sample_codes/MPU6050_Combined_Sample/documentation.md) | How the two sensors get combined |
| [Radio test](src/nRF_test_codes/documentation.md) | Getting the two radios to talk |
| [Flight code functions](src/Avionics/Functions%20used/) | A copy of each function from `Avionics_code.cpp`. Re-copy them if the code changes |
| [Raw Notes](Raw%20Notes/) | Design notes (PDFs) |

# Alatus-Avionics-System
Avionics System For Alatus-X1

An Arduino Nano flight controller for the Alatus-X1 plane. It reads an MPU-6050 (gyro + accelerometer) to find the plane's roll, pitch and yaw, and receives control commands over an nRF24L01 radio to move four servos (rudder, left aileron, right aileron, elevator) and run the throttle.

## PlatformIO environments

Board: `nanoatmega328new`, framework: Arduino, serial monitor at 115200 baud.

| Environment | Source folder | What it does |
|---|---|---|
| `Avionics` | `src/Avionics/` | The main flight code: IMU angles (complementary filter) + nRF receiver + PID + servos + throttle |
| `mpu6050_Gyro_test` | `src/MPU6050_sample_codes/Gyro_testing/` | Gyro only: integrates the spin rate into angles |
| `mpu6050_accel_test` | `src/MPU6050_sample_codes/Accel_Testing/` | Accelerometer only: roll and pitch from gravity |
| `mpu6050_combined_test` | `src/MPU6050_sample_codes/MPU6050_Combined_Sample/` | Gyro + accelerometer with a complementary filter (the same MPU code as `Avionics`, without the radio and servos) |
| `nRF_Test_Transmitter` | `src/nRF_test_codes/transmitter/` | Sends servo angles over the radio |
| `nRF_Test_Receiver` | `src/nRF_test_codes/Receiver/` | Receives angles and moves the servos |

## How the IMU code works

The MPU code in `Avionics_code.cpp` and `MPU6050_Combined.cpp` is kept identical, so anything tested with the combined sample behaves the same in the flight code.

- Gyro range is ±2000 °/s (16.4 LSB per °/s), accelerometer range is ±8 g (4096 LSB per g), and the MPU's low pass filter is set to `0x03`.
- `setup()` wakes the MPU (clock locked to the gyro), calibrates for 200 samples with the sensor flat and still, then seeds roll and pitch from the accelerometer.
- `loop()` runs once every 2 ms (`SAMPLE_PERIOD_US = 2000`) and calls `readIMU()`, which integrates the gyro with the trapezoidal rule and blends in the accelerometer with a complementary filter (`comp_filter = 0.5 / (0.5 + dt)`). Yaw comes from the gyro only. Angles are printed every 20 ms.
- A failed I2C read sets `Gyro_OK` / `Accel_OK` to false and counts in `failedReads`, and that sample is skipped (if only the accelerometer fails, the last good values get used).

## Radio and servos (Avionics only)

| Item | Value |
|---|---|
| Radio CE / CSN pins | 9 / 10 |
| Pipe address | `"00001"` |
| Channel | `0x2F` (47) |
| Data rate / power | 2 Mbps / `RF24_PA_LOW` |
| Servo pins | rudder 3, left aileron 4, right aileron 5, elevator 6 |
| Throttle (ESC) pin | 7 |

All servos start at 90°, since they have to be centered when installed on the plane. The radio receives a `Packet` with `roll_angle`, `pitch_angle` and `throttle`.

## Control (Avionics only)

| Surface | How it's controlled | Limits (around 90°) |
|---|---|---|
| Elevator | PID on pitch | -27 / +17 |
| Ailerons | PID on roll, right one mirrored (`180 - response`) | -14 / +20 |
| Rudder | Yaw damper, `-Kd * yaw` | -20 / +20 |

Gains are `Kp = 0.5`, `Ki = 0.1`, `Kd = 0.5`.

The throttle gets set to 0 if:

- no packet has arrived for 0.5 s (`RADIO_TIMEOUT`)
- the IMU fails to read 20 times in a row (`MAX_FAILED_READS`)

## Documentation

- `src/Avionics/Functions used/` holds a copy of each function used in the flight code (`readIMU`, `readAccel`, `readGyro`, `calculate_IMU_ERROR`, `calculateAccel`, `readRadio`, `throttle_control`). These are copied from `Avionics_code.cpp`, so re-copy them if the code changes.
- `src/MPU6050_sample_codes/Gyro_testing/documentation.md` explains the gyro program step by step.
- `src/MPU6050_sample_codes/Accel_Testing/documentation.md` explains the accelerometer program step by step.
- `src/MPU6050_sample_codes/MPU6050_Combined_Sample/documentation.md` explains how the two get combined.
- `src/nRF_test_codes/documentation.md` explains the radio test.
- `Raw Notes/` holds the design notes (PDFs).

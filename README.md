# Alatus-Avionics-System
Avionics System For Alatus-X1

An Arduino Nano flight controller for the Alatus-X1 plane. It reads an MPU-6050 (gyro + accelerometer) to find the plane's roll, pitch and yaw, and receives control commands over an nRF24L01 radio to move four servos (rudder, left aileron, right aileron, elevator).

## PlatformIO environments

Board: `nanoatmega328new`, framework: Arduino, serial monitor at 115200 baud.

| Environment | Source folder | What it does |
|---|---|---|
| `Avionics` | `src/Avionics/` | The main flight code: IMU angles (complementary filter) + nRF receiver + servos |
| `mpu6050_Gyro_test` | `src/MPU6050_sample_codes/Gyro_testing/` | Gyro only: integrates the spin rate into angles |
| `mpu6050_accel_test` | `src/MPU6050_sample_codes/Accel_Testing/` | Accelerometer only: roll and pitch from gravity |
| `mpu6050_combined_test` | `src/MPU6050_sample_codes/MPU6050_Combined_Sample/` | Gyro + accelerometer with a complementary filter (the same MPU code as `Avionics`, without the radio and servos) |
| `nRF_Test_Transmitter` | `src/nRF_test_codes/transmitter/` | Sends servo angles over the radio |
| `nRF_Test_Receiver` | `src/nRF_test_codes/Receiver/` | Receives angles and moves the servos |

## How the IMU code works

The MPU code in `Avionics_code.cpp` and `MPU6050_Combined.cpp` is kept identical, so anything tested with the combined sample behaves the same in the flight code.

- Gyro range is ±2000 °/s (16.4 LSB per °/s), accelerometer range is ±8 g (4096 LSB per g), and the MPU's low pass filter is set to `0x03`.
- `setup()` wakes the MPU (clock locked to the gyro), calibrates for 200 samples with the sensor flat and still, then seeds roll and pitch from the accelerometer.
- `readIMU()` runs once every 2 ms (`SAMPLE_PERIOD_US = 2000`). It integrates the gyro with the trapezoidal rule and blends in the accelerometer with a complementary filter (`comp_filter = 0.5 / (0.5 + dt)`). Yaw comes from the gyro only. Angles are printed every 20 ms.
- A failed I2C read sets `Gyro_OK` / `Accel_OK` to false and counts in `failedReads`, and that sample is skipped.

## Radio and servos (Avionics only)

| Item | Value |
|---|---|
| Radio CE / CSN pins | 9 / 10 |
| Pipe address | `"00001"` |
| Channel | `0x2F` (47) |
| Data rate / power | 2 Mbps / `RF24_PA_LOW` |
| Servo pins | rudder 3, left aileron 4, right aileron 5, elevator 6 |

All servos start at 90°, since they have to be centered when installed on the plane. The radio is set to receive in `setup()`, but reading commands and driving the servos in `loop()` is not written yet.

## Documentation

- `src/Avionics/Functions used/` holds a copy of each IMU function used in the flight code (`readIMU`, `readAccel`, `readGyro`, `calculate_IMU_ERROR`, `calculateAccel`). These are copied from `Avionics_code.cpp`, so re-copy them if the code changes.
- `src/MPU6050_sample_codes/Gyro_testing/documentation.md` explains the gyro program step by step.
- `src/MPU6050_sample_codes/Accel_Testing/documentation.md` explains the accelerometer program step by step.
- `Raw Notes/` holds the design notes (PDFs).

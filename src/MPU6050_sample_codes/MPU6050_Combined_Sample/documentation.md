# Combined Testing: Gyro + Accelerometer on the MPU-6050

This program puts the gyro and accelerometer tests together and prints roll, pitch and yaw to the Serial Monitor. The MPU code is the same as the flight code (`Avionics_code.cpp`), just without the radio, servos and PID.

The output looks like this:

```
Roll: 0.12   |Pitch: -0.05   |Yaw: 0.00
```

All angles are in degrees. Read the [gyro](../Gyro_testing/documentation.md) and [accelerometer](../Accel_Testing/documentation.md) docs first, this one only covers what's new.

---

## 1. Why combine them

The gyro is smooth but drifts over time. The accelerometer doesn't drift but gets thrown off by movement. So we let the gyro do most of the work and use the accelerometer to keep it in check. This is a **complementary filter**.

```cpp
float comp_filter = 0.5/(0.5 + dt);

roll = comp_filter * (roll + (gyroX + prevGyroX) * (dt / 2)) + (1.00 - comp_filter) * accelAngleX;
```

At `dt` = 2 ms, `comp_filter` is about 0.996. So each step we trust the gyro 99.6% and the accelerometer 0.4% (not the usual 96/4), which still adds up since it happens 500 times a second.

Yaw is gyro only, so it still drifts. Gravity doesn't change when you turn left or right.

---

## 2. What changed from the two tests

| | Gyro/accel tests | Combined |
|---|---|---|
| Sample period | 1 ms | 2 ms |
| I2C clock | 100 kHz (default) | 400 kHz |
| Power register `0x6B` | `0x00` (internal 8 MHz clock) | `0x01` (gyro's clock) |
| Low pass filter `0x1A` | not set | `0x03` (values are on the register map) |
| Failed reads | not checked | checked |

The starting roll and pitch also come from the accelerometer instead of being set to 0.

Pitch from the accelerometer has a minus sign here that the accelerometer test doesn't, so that it agrees with the gyro on which way is positive. The full reason is in the comment inside `calculateAccel()`.

---

## 3. Failed reads

If the MPU sends back fewer than 6 bytes, `Gyro_OK` or `Accel_OK` goes false and `failedReads` goes up by 1. Any good read sets `failedReads` back to 0.

- Gyro read fails: that whole angle update is skipped.
- Accelerometer read fails: the last good accelerometer values get used.

In the flight code, 20 failed reads in a row turns the throttle off. Since a good gyro read also resets the counter, this doesn't catch the case where only the accelerometer is failing.

---

## 4. Running it

1. Wire it the same way as the other tests (SCL to A5, SDA to A4).
2. In PlatformIO, pick the **`mpu6050_combined_test`** environment and upload.
3. Open the Serial Monitor at **115200 baud**.
4. **Leave the sensor flat and still for the first second** while it calibrates.
5. Tilt it around and watch the numbers change.

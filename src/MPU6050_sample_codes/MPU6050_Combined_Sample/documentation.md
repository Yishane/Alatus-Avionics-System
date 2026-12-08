# Combined Testing: Gyro + Accelerometer on the MPU-6050

This program reads both the gyroscope and the accelerometer on an MPU-6050, blends them together, and prints the roll, pitch and yaw angles to the Serial Monitor.

The output looks like this:

```
Roll: 0.12   |Pitch: -0.05   |Yaw: 0.00
Roll: 4.93   |Pitch: -0.11   |Yaw: 0.02
Roll: 12.38   |Pitch: -0.27   |Yaw: 0.09
```

All angles are in degrees.

It's the [gyro test](../Gyro_testing/documentation.md) and the [accelerometer test](../Accel_Testing/documentation.md) put together, so read those two first if you haven't. The MPU code here is the same as the MPU code in the flight code.

---

## 1. The big idea

Each sensor is good at one thing and bad at another:

| | Short term (a fraction of a second) | Long term (minutes) |
|---|---|---|
| **Gyro** | Smooth and accurate | Drifts away |
| **Accelerometer** | Noisy, thrown off by movement | Stays correct, no drift |

So we use both. Think about walking with your eyes closed. You can count your steps and have a pretty good idea of where you are, but the longer you go, the more wrong you get. If you peek for a split second every so often, you can correct yourself before you get lost.

The **gyro** is the step counting, and the **accelerometer** is the peeking. The gyro does most of the work, and the accelerometer gently pulls the angle back to the truth. This is called a **complementary filter**.

---

## 2. Roll, pitch and yaw

With the board sitting flat and the X arrow pointing at the nose of the plane:

| Axis | Name | What it looks like on a plane | Which sensor we use |
|---|---|---|---|
| X | **Roll** | One wing goes up, the other goes down | Gyro + accelerometer |
| Y | **Pitch** | Nose goes up or down | Gyro + accelerometer |
| Z | **Yaw** | Nose turns left or right (like shaking your head "no") | Gyro only |

Yaw only gets the gyro because gravity doesn't change when you turn left or right, so the accelerometer has nothing to say about it.

---

## 3. Wiring

Same as the other two tests, since it's the same chip.

| MPU-6050 | Arduino Nano |
|---|---|
| VCC | 5V |
| GND | GND |
| SCL | A5 |
| SDA | A4 |

---

## 4. What the program does, in order

**Once, when it turns on (`setup()`):**

1. Start the Serial Monitor connection and the I2C bus, and speed the bus up to 400 kHz.
2. **Wake up the MPU-6050**, then wait 100 ms for it to get ready.
3. **Set the gyro range** to ±2000 °/s and the **accelerometer range** to ±8 g.
4. Turn on the sensor's built-in **low pass filter** (section 5).
5. **Calibrate** both sensors (`calculate_IMU_ERROR()`). The sensor has to sit **flat and perfectly still** here, for about a second.
6. Set the starting roll and pitch from the accelerometer, and set yaw to 0.

**Indefinitely after that (`loop()`):**

1. Wait until 2 milliseconds have passed.
2. Call `readIMU()`, which does the rest:
   - Read the gyro and subtract the calibration error.
   - Read the accelerometer and turn it into angles (`calculateAccel()`).
   - Blend the two together (section 9).
   - Every 20 ms, print the angles.

Notice that roll and pitch **don't start at 0** like they did in the gyro test. The accelerometer can tell where "down" is right away, so we use that as the starting point. Yaw starts at 0 because whatever direction you're facing at startup counts as "straight ahead".

---

## 5. The registers we use

| Register | What it's for | What we do |
|---|---|---|
| `0x6B` | Power management | Write `0x01` to wake it up and use the gyro's clock |
| `0x1B` | Gyro settings | Write `0x18` to set the range to ±2000 °/s |
| `0x1C` | Accelerometer settings | Write `0x10` to set the range to ±8 g |
| `0x1A` | Low pass filter | Write `0x03` |
| `0x3B` to `0x40` | The accelerometer readings | Read these every 2 ms |
| `0x43` to `0x48` | The gyro readings | Read these every 2 ms |

### Two things that are new here

**The clock.** The other tests wrote `0x00` to `0x6B`, which uses the sensor's internal 8 MHz clock. This one writes `0x01`, which uses the gyro's own clock instead. It's steadier.

**The low pass filter.** A motor and servos make the whole plane buzz, and the sensor feels every bit of that. A **low pass filter** lets slow changes through (the plane actually tilting) and blocks fast ones (vibration). It's like turning the bass up and the treble all the way down. The setting `0x03` cuts off at around 40 Hz, and the other options are listed in the MPU-6050 register map.

---

## 6. Reading the sensors (`readGyro()` and `readAccel()`)

These work the same way as in the other two tests: tell the sensor which register to start at, ask for 6 bytes, glue them into 3 numbers, and divide by the sensitivity.

| Sensor | Starts at | Divide by | Result is in |
|---|---|---|---|
| Accelerometer | `0x3B` | `4096` | g |
| Gyro | `0x43` | `16.4` | °/s |

The new part is that **we check if the read actually worked**. `Wire.requestFrom()` tells us how many bytes came back. We asked for 6, so anything else means something went wrong, like a loose wire.

```cpp
if(Wire.requestFrom(MPU, 6, true) != 6){
    failedReads++;
    Gyro_OK = false;
}
```

What happens after a bad read:

| What failed | What the program does |
|---|---|
| Gyro | Skips the angle math for this round |
| Accelerometer | Uses the last good accelerometer values |

`failedReads` counts the bad reads in a row, and any good read sets it back to 0. In this test nothing acts on that number yet, it just gets counted. Also keep in mind that because both sensors share the one counter, a working gyro keeps resetting it even if the accelerometer is failing.

---

## 7. Calibration (`calculate_IMU_ERROR()`)

No sensor is perfect, so right after startup we measure how wrong each one is while it's sitting still:

1. Take **200 accelerometer readings**, 2 ms apart.
2. Take **200 gyro readings**, 2 ms apart.
3. Average them for each axis and save those as the errors.

If a reading fails, the code does `c--`, which takes 1 off the loop counter so that reading gets done again. That way the average is always out of 200 real readings.

Just like in the accelerometer test, **Z is special**. Sitting flat, Z *should* read 1 g because gravity is pulling on it, so only the part beyond 1 g counts as error:

```cpp
accelErrorZ = accelErrorZ/CALIBRATION_STEPS - 1.0;
```

**The sensor has to be flat and completely still during calibration.** If it's tilted or you bump it, that gets treated as the sensor's normal error and subtracted from every reading after that.

---

## 8. Accelerometer angles (`calculateAccel()`)

This reads the accelerometer, removes the error, and uses trig to get roll and pitch from gravity:

```cpp
accelAngleX = atan2(accelY,accelZ) * 180 / PI;
accelAngleY = -atan2(accelX, sqrt(square(accelZ) + square(accelY))) * 180 / PI;
```

The trig is explained in the [accelerometer docs](../Accel_Testing/documentation.md). There's one difference: **pitch has a minus sign here**.

### Why pitch gets a minus sign

The two sensors have to agree on which direction counts as "positive", or they'd fight each other.

The gyro uses the **right-hand rule**: point your right thumb along the axis arrow on the board, and the way your fingers curl is positive. The accelerometer just reads +1 g on whichever axis is pointing at the ceiling.

| | Do the positive gyro motion | What the accelerometer sees | Do they agree? |
|---|---|---|---|
| **Roll** (thumb on X) | The Y end of the board goes **up** | `accelY` is positive | Yes, leave it alone |
| **Pitch** (thumb on Y) | The X end of the board goes **down** | `accelX` is negative | No, flip the sign |

Neither sensor is wrong, they just count differently, so we flip one to match.

---

## 9. The complementary filter (blending the two)

This is the main part of the program, and it lives in `readIMU()`.

```cpp
float comp_filter = 0.5/(0.5 + dt);

roll = ((comp_filter) * (roll + (gyroX + prevGyroX) * (dt / float(2))))
     + (1.00 - comp_filter) * accelAngleX;
```

It looks messy, but it's only 2 pieces added together:

| Piece | What it is | How much we trust it |
|---|---|---|
| `roll + (gyroX + prevGyroX) * (dt / 2)` | The gyro's guess: old angle plus how far we turned (trapezoidal rule) | `comp_filter` |
| `accelAngleX` | The accelerometer's guess: where gravity says we are | `1 - comp_filter` |

### How much is that?

With `dt` = 2 ms = 0.002 s:

```
comp_filter = 0.5 / (0.5 + 0.002) = 0.996
```

So every step we trust the **gyro 99.6%** and the **accelerometer 0.4%**. 0.4% sounds like nothing, but it happens 500 times a second, so it adds up. Any drift gets pulled back out, while a quick bump barely moves the angle.

(You'll often see 96% / 4% used for this filter. We trust the gyro a lot more than that, so the accelerometer doesn't yank the angle around.)

### Example

Old roll is 10°. The last gyro reading was 30 °/s and this one is 32 °/s. The accelerometer says 10.5°.

```
gyro's guess = 10 + (32 + 30) × (0.002 / 2) = 10.062°

roll = 0.996 × 10.062  +  0.004 × 10.5
     = 10.064°
```

The answer lands very close to the gyro's guess, nudged a tiny bit toward the accelerometer.

Pitch works exactly the same way with `gyroY` and `accelAngleY`. Yaw is just the trapezoidal rule on its own:

```cpp
yaw += (dt / float(2)) * (prevGyroZ + gyroZ);
```

---

## 10. Timing

The loop runs every **2 ms** (`SAMPLE_PERIOD_US = 2000`) instead of every 1 ms like the other tests. There's more to do each time now, since we're reading two sensors and doing more math.

To go along with that, the I2C bus runs at 400 kHz instead of the default 100 kHz, which makes each read 4 times faster.

`dt` is still **measured** with `micros()` instead of assumed, so the math stays right even if a loop runs a bit late. If you want to see the real value, there are two commented out lines at the bottom of `readIMU()` that print it.

Printing only happens every 20 ms, because sending text is slow.

---

## 11. Running it

1. Plug in the Nano.
2. In PlatformIO, pick the **`mpu6050_combined_test`** environment and upload.
3. Open the Serial Monitor and set it to **115200 baud**.
4. **Leave the sensor flat and still for the first couple of seconds** while it calibrates.
5. Tilt it around and watch the numbers change.

**Nothing printing at all?** Check your wiring. Calibration redoes every failed read, so if the sensor isn't answering, it'll sit there forever and never reach `loop()`.

---

## 12. Known limitations

- **Yaw still drifts.** There's nothing to correct it with. That would need a compass.
- **Hard maneuvers still affect it a bit.** The accelerometer can't tell gravity apart from the plane speeding up or turning hard. The filter hides most of this because the accelerometer only gets 0.4%, but if the acceleration lasts a while, the angle will slowly get pulled the wrong way.

---

## 13. Function cheat sheet

### Wire.h functions

All of these come from `#include <Wire.h>` and get called on the `Wire` object.

| Function | What it does | Parameters | Returns | Used here? |
|---|---|---|---|---|
| `Wire.begin()` | Starts the I2C bus with the Arduino in charge. | None | Nothing | Yes |
| `Wire.setClock(frequency)` | Sets how fast the I2C bus runs. | `frequency`: in Hz. We use 400000. | Nothing | Yes |
| `Wire.beginTransmission(address)` | Starts a message to one device. Nothing gets sent yet. | `address`: the MPU-6050 is `0x68` | Nothing | Yes |
| `Wire.write(value)` | Adds a byte to the message. The first byte is the register, the next is the value for it. | `value`: one byte | How many bytes got queued | Yes |
| `Wire.endTransmission(stop)` | Actually sends the message. | `stop`: `true` lets go of the bus, `false` keeps it so we can read right after | A status number, 0 = it worked | Yes |
| `Wire.requestFrom(address, quantity, stop)` | Asks the device to send bytes back. | `address`, `quantity` (we ask for 6), `stop` | How many bytes actually came back (we check this) | Yes |
| `Wire.read()` | Takes the next byte that came back. | None | The byte, or -1 if there's nothing left | Yes |
| `Wire.available()` | Checks how many bytes are waiting to be read. | None | Number of bytes waiting | No |

### Everything else

| Function | What it does | Parameters | Returns |
|---|---|---|---|
| `Serial.begin(baud)` | Starts the connection to the computer. | `baud`: speed, we use 115200 | Nothing |
| `Serial.print(thing)` | Sends text or a number to the Serial Monitor. | `thing`: what to print | How many bytes were sent |
| `Serial.println(thing)` | Same, then starts a new line. | `thing`: what to print | How many bytes were sent |
| `micros()` | Time since the Arduino started, in microseconds. | None | A number |
| `millis()` | Time since the Arduino started, in milliseconds. | None | A number |
| `delay(ms)` | Pauses the program. | `ms`: how long, in milliseconds | Nothing |
| `atan2(y, x)` | The angle whose tangent is y / x, and it knows which quadrant you're in. | `y`, `x`: the two sides of the triangle | Angle in radians |
| `sqrt(x)` | Square root. | `x`: a number | Square root of `x` |
| `square(x)` | Multiplies a number by itself. | `x`: a number | x² |

---

## 14. Quick reference

| Name in code | Value | What it means |
|---|---|---|
| `MPU` | `0x68` | I2C address of the sensor |
| `CALIBRATION_STEPS` | `200` | Readings averaged for each sensor |
| `ACCELEROMETER_SENSITIVITY` | `4096` | LSB per g at ±8 g |
| `GYRO_SENSITIVITY` | `16.4` | LSB per °/s at ±2000 °/s |
| `SAMPLE_PERIOD_US` | `2000` | Update the angles every 2000 µs (2 ms) |
| `PRINT_PERIOD_MS` | `20` | Print every 20 ms |
| `roll`, `pitch`, `yaw` | | The final angles in degrees |
| `gyroX/Y/Z` | | Current spin rate in °/s |
| `prevGyroX/Y/Z` | | Spin rate from the last reading |
| `accelX/Y/Z` | | Current acceleration in g |
| `accelAngleX`, `accelAngleY` | | Roll and pitch according to the accelerometer |
| `gyroErrorX/Y/Z`, `accelErrorX/Y/Z` | | Calibration errors |
| `dt` | | Real time between updates, in seconds |
| `comp_filter` | about `0.996` | How much we trust the gyro |
| `Gyro_OK`, `Accel_OK` | | `false` if the last read failed |
| `failedReads` | | Bad reads in a row |

| Function | What it does |
|---|---|
| `readAccel()` | Reads the accelerometer and turns it into g |
| `readGyro()` | Reads the gyro and turns it into °/s |
| `calculate_IMU_ERROR()` | Averages still readings to find each sensor's error |
| `calculateAccel()` | Turns the accelerometer readings into roll and pitch |
| `readIMU()` | Blends both sensors into roll, pitch and yaw, and prints them |

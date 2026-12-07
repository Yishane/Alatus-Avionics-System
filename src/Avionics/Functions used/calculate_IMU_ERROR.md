```cpp

// Averages the readings while the plane sits flat and still, that average is the error we subtract later
void calculate_IMU_ERROR(){
    accelErrorX = 0;                            // Start every total at 0 before we add to it
    accelErrorY = 0;
    accelErrorZ = 0;

    gyroErrorX = 0;                             // Same for the gyro totals
    gyroErrorY = 0;
    gyroErrorZ = 0;

    // Calibrate the accelerometer
    for(c = 0; c < CALIBRATION_STEPS; c++){     // Repeat 200 times, c counts how many we've done
        readAccel();                            // Take a reading

        if(Accel_OK == false){                  // If it failed
            c--;                                // Redo this one (c-- takes 1 off the counter)
        }

        else{                                   // If it worked
            accelErrorX += accelX;              // Add it to the total (+= means add onto)
            accelErrorY += accelY;              // Same for Y
            accelErrorZ += accelZ;              // Same for Z
        }

        delay(2); // Wait 2ms before taking another sample (same as dt)
    }

    // Callibrate the gyroscope
    for(c = 0; c < CALIBRATION_STEPS; c++){     // Another 200, this time for the gyro
        readGyro();                             // Take a reading
        if(Gyro_OK == false){                   // If it failed
            c--;                                // Redo this one
        }

        else{                                   // If it worked
            gyroErrorX += gyroX;                // Add it to the total
            gyroErrorY += gyroY;                // Same for Y
            gyroErrorZ += gyroZ;                // Same for Z
        }

        delay(2); // Wait 2ms before taking another sample (same as dt)
    }

    accelErrorX /= CALIBRATION_STEPS;           // Total / 200 = average (/= means divide and save)
    accelErrorY /= CALIBRATION_STEPS;           // Same for Y
    accelErrorZ = accelErrorZ/CALIBRATION_STEPS - 1.0;  // Need to subtract one since the gyro sitting flat on a desk
                                                        // reads +1.0g, so we subtract 1.0 to get the proper error.

    gyroErrorX /= CALIBRATION_STEPS;            // Average gyro error for X
    gyroErrorY /= CALIBRATION_STEPS;            // Same for Y
    gyroErrorZ /= CALIBRATION_STEPS;            // Same for Z
}

```

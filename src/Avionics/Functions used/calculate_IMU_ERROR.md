```cpp

void calculate_IMU_ERROR(){
    accelErrorX = 0;
    accelErrorY = 0;
    accelErrorZ = 0;

    gyroErrorX = 0;
    gyroErrorY = 0;
    gyroErrorZ = 0;

    // Calibrate the accelerometer
    for(c = 0; c < CALIBRATION_STEPS; c++){
        readAccel();

        if(Accel_OK == false){
            c--;
        }

        else{
        accelErrorX += accelX;
        accelErrorY += accelY;
        accelErrorZ += accelZ;

        }

        delay(2); // Wait 2ms before taking another sample (same as dt)

    }

    // Callibrate the gyroscope
        for(c = 0; c < CALIBRATION_STEPS; c++){
        readGyro();
        if(Gyro_OK == false){
            c--;
        }

        else{

        gyroErrorX += gyroX;
        gyroErrorY += gyroY;
        gyroErrorZ += gyroZ;

        }

        delay(2); // Wait 2ms before taking another sample (same as dt)
        
    }

    accelErrorX /= CALIBRATION_STEPS;
    accelErrorY /= CALIBRATION_STEPS;
    accelErrorZ = accelErrorZ/CALIBRATION_STEPS - 1.0;  // Need to subtract one since the gyro sitting flat on a desk
                                                        // reads +1.0g, so we subtract 1.0 to get the proper error.

    gyroErrorX /= CALIBRATION_STEPS;
    gyroErrorY /= CALIBRATION_STEPS;
    gyroErrorZ /= CALIBRATION_STEPS;

}

```

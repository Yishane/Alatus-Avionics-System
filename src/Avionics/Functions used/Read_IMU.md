```cpp

// Gets the roll, pitch, and yaw of the plane, and prints them every PRINT_PERIOD_MS
void readIMU(){
    // Calibrate the GyroX, Y, Z values to account for error
    readGyro();                                 // Take a gyro reading
    if(Gyro_OK == false){}                      // If it failed, skip the angle math this time
    else{
        gyroX -= gyroErrorX;                    // Take the error out of X
        gyroY -= gyroErrorY;                    // Same for Y
        gyroZ -= gyroErrorZ;                    // Same for Z


        // Calculate the angles that the accelerometer gives us
        calculateAccel();

        /* Use the trapezoidal rule + a complementary filter to calculate the Angles
         *
         *
         * The complementary filter can be calculated using this formula:
         * comp_filter = 0.5/(0.5 + dt); where the 1.00 - comp_filter is the value we multiply the
         * accelerometer by. Usually we use 0.96(Gyro) and 0.04(Accel), meaning we trust the Gyro 96%
         * and the Accelerometer 4%, here we trust the gyro a lot more so the accelerometer doesn't
         * pull our angle too often.
         *
         * We can only apply the complementary filter for pitch and roll.
         * We need to account for the fact that the roll is the gyroscope corrected by the accelerometer,
         * so we need to use the corrected roll rather than just the previous gyroscope angle.
         */

        float comp_filter = 0.5/(0.5 + dt);     // How much we trust the gyro (close to 1)

        roll = ((comp_filter) * (roll + (gyroX + prevGyroX) * (dt / float(2))))  // Old roll + how far we turned (rate x time),
             + (1.00 - comp_filter) * accelAngleX;  // plus a tiny nudge toward the accelerometer

        pitch = ((comp_filter) * (pitch + (gyroY + prevGyroY) * (dt / float(2))))  // Same thing for pitch,
              + (1.00-comp_filter) * accelAngleY;  // with the pitch angle from the accelerometer

        yaw += (dt / float(2)) * (prevGyroZ + gyroZ);  // Yaw is gyro only, gravity can't tell us which way we're facing

        prevGyroX = gyroX;                      // Save these rates for next time
        prevGyroY = gyroY;                      // Same for Y
        prevGyroZ = gyroZ;                      // Same for Z
    }


    // Only print every so often, printing every loop would slow everything down
    if(millis() - lastPrintTime >= PRINT_PERIOD_MS){  // Has it been 20 ms since the last print
        lastPrintTime = millis();               // Remember when we printed

        Serial.print("Roll: ");                 // print() writes text to the Serial Monitor
        Serial.print(roll);                     // Then the number
        Serial.print("   |Pitch: ");
        Serial.print(pitch);
        Serial.print("   |Yaw: ");
        Serial.println(yaw);                    // println() also starts a new line
        /*Serial.print("dt: ");
         *Serial.println(dt*1000000); use this to check for the sampling period
         */
    }
}

```

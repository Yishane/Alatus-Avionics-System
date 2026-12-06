```cpp

void readIMU(){
    
    currentTime = micros();
    if(currentTime - previousTime < SAMPLE_PERIOD_US){
        return; // Restart void loop repeatedly until we reach 2ms (2000 microseconds)
    }

    dt = (currentTime - previousTime) / 1000000.0; //time between samples, dt.
    previousTime = currentTime;


    // Calibrate the GyroX, Y, Z values to account for error
    readGyro();
    if(Gyro_OK == false){}
    else{
        gyroX -= gyroErrorX;
        gyroY -= gyroErrorY;
        gyroZ -= gyroErrorZ;
    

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

    float comp_filter = 0.5/(0.5 + dt);

    roll = ((comp_filter) * (roll + (gyroX + prevGyroX) * (dt / float(2))))
         + (1.00 - comp_filter) * accelAngleX;
    
    pitch = ((comp_filter) * (pitch + (gyroY + prevGyroY) * (dt / float(2))))
          + (1.00-comp_filter) * accelAngleY;

    yaw += (dt / float(2)) * (prevGyroZ + gyroZ);

    prevGyroX = gyroX;
    prevGyroY = gyroY;
    prevGyroZ = gyroZ;

    }



    if(millis() - lastPrintTime >= PRINT_PERIOD_MS){

        lastPrintTime = millis();

        Serial.print("Roll: ");
        Serial.print(roll);
        Serial.print("   |Pitch: ");
        Serial.print(pitch);
        Serial.print("   |Yaw: ");
        Serial.println(yaw);
        /*Serial.print("dt: ");
         *Serial.println(dt*1000000); use this to check for the sampling period
         */

    }
}
```

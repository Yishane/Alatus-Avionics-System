```cpp

// Reads the gyro and stores the values in gyroX, gyroY, gyroZ (degrees/second)
void readGyro(){
    Wire.beginTransmission(MPU);                // Start a message to the MPU
    Wire.write(0x43);                           // 0x43 is where the gyro data starts
    Wire.endTransmission(false);                // Keep the line open so we can read

    if(Wire.requestFrom(MPU, 6, true) != 6){    // Ask for 6 bytes, did we get fewer
        failedReads++;                          // Count the failure
        Gyro_OK = false;                        // Mark this read as bad
    }
    else{                                       // We got all 6 bytes
        int16_t gyro_rawX = Wire.read() << 8 | Wire.read();  // Raw X
        int16_t gyro_rawY = Wire.read() << 8 | Wire.read();  // Raw Y
        int16_t gyro_rawZ = Wire.read() << 8 | Wire.read();  // Raw Z

        gyroX = gyro_rawX / GYRO_SENSITIVITY;   // Convert the raw number into degrees/second
        gyroY = gyro_rawY / GYRO_SENSITIVITY;   // Same for Y
        gyroZ = gyro_rawZ / GYRO_SENSITIVITY;   // Same for Z

        Gyro_OK = true;                         // Mark this read as good
        failedReads = 0;                        // Reset the failure count
    }
}

```

```cpp

// Reads the accelerometer and stores the values in accelX, accelY, accelZ (g)
void readAccel(){
    Wire.beginTransmission(MPU);                // Start a message to the MPU
    Wire.write(0x3B);                           // 0x3B is where the accelerometer data starts
    Wire.endTransmission(false);                // false means keep the line open, we want to read next

    // Wire.requestFrom(address, quantity, stop): asks for this many bytes, returns how many we actually got
    if(Wire.requestFrom(MPU, 6, true)!= 6){     // Ask for 6 bytes (2 each for X, Y, Z), != 6 means something went wrong
        failedReads++;                          // Count the failure (++ adds 1)
        Accel_OK = false;                       // Mark this read as bad
        return;                                 // Leave the function early
    }

    else{                                       // We got all 6 bytes
        // Wire.read(): takes the next byte, high byte first, so we shift it 8 bits and add the low byte
        int16_t accel_rawX = Wire.read() << 8 | Wire.read();  // Raw X
        int16_t accel_rawY = Wire.read() << 8 | Wire.read();  // Raw Y
        int16_t accel_rawZ = Wire.read() << 8 | Wire.read();  // Raw Z

        accelX = accel_rawX / ACCELEROMETER_SENSITIVITY;  // Convert the raw number into g (1 g is gravity)
        accelY = accel_rawY / ACCELEROMETER_SENSITIVITY;  // Same for Y
        accelZ = accel_rawZ / ACCELEROMETER_SENSITIVITY;  // Same for Z

        Accel_OK = true;                        // Mark this read as good
        failedReads = 0;                        // Reset the failure count
    }
}

```

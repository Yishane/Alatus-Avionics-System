```cpp

void readAccel(){
    Wire.beginTransmission(MPU);
    Wire.write(0x3B);
    Wire.endTransmission(false);

    if(Wire.requestFrom(MPU, 6, true)!= 6){

        failedReads++;
        Accel_OK = false;
        return;

    }

    else{
    int16_t accel_rawX = Wire.read() << 8 | Wire.read();
    int16_t accel_rawY = Wire.read() << 8 | Wire.read();
    int16_t accel_rawZ = Wire.read() << 8 | Wire.read();

    accelX = accel_rawX / ACCELEROMETER_SENSITIVITY;
    accelY = accel_rawY / ACCELEROMETER_SENSITIVITY;
    accelZ = accel_rawZ / ACCELEROMETER_SENSITIVITY;

    Accel_OK = true;
    }


}

```

```cpp

void readGyro(){
    Wire.beginTransmission(MPU);
    Wire.write(0x43);
    Wire.endTransmission(false);

    if(Wire.requestFrom(MPU, 6, true) != 6){
        
        failedReads++;
        Gyro_OK = false;
        
    }
    else{

    int16_t gyro_rawX = Wire.read() << 8 | Wire.read();
    int16_t gyro_rawY = Wire.read() << 8 | Wire.read();
    int16_t gyro_rawZ = Wire.read() << 8 | Wire.read();

    gyroX = gyro_rawX / GYRO_SENSITIVITY;
    gyroY = gyro_rawY / GYRO_SENSITIVITY;
    gyroZ = gyro_rawZ / GYRO_SENSITIVITY;

    Gyro_OK = true;
    }

}

```

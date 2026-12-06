``` cpp 

void calculateAccel(){

    readAccel();
    if(Accel_OK == false){}
    else{
        accelX -= accelErrorX;
        accelY -= accelErrorY;
        accelZ -= accelErrorZ;
    }


    /* Why pitch has a minus sign but roll doesn't:
     *
     * The gyro decides which direction is "positive" using the right-hand rule: point your right
     * thumb along the axis arrow on the board, and the way your fingers curl is a positive rotation.
     * The accelerometer just measures which way is "up" (+1 g on whichever axis points at the ceiling).
     *
     * Roll (rotation about X):
     *   Thumb along the X arrow, curl your fingers -> the Y end of the board goes UP.
     *   Y pointing up makes accelY positive, so atan2(accelY, accelZ) is positive.
     *   Gyro says +, accelerometer says +  -> they agree, no minus needed.
     *
     * Pitch (rotation about Y):
     *   Thumb along the Y arrow, curl your fingers -> the X end of the board goes DOWN.
     *   X pointing toward the floor makes accelX negative, so atan2(accelX, ...) is negative.
     *   Gyro says +, accelerometer says -  -> they disagree, so we flip the accelerometer's sign.
     *
     * Neither sensor is wrong. For X the finger curl lifts Y, for Y the finger curl drops X, and the
     * complementary filter needs both sensors to agree on which way is positive.
     */
    accelAngleX = atan2(accelY,accelZ) * 180 / PI;
    accelAngleY = -atan2(accelX, sqrt(square(accelZ) + square(accelY))) * 180 / PI;

}

```

```cpp

// Reads the accelerometer, removes the error, then calculates the roll and pitch angles from gravity
void calculateAccel(){
    readAccel();                                // Take a reading
    if(Accel_OK == false){}                     // If it failed, do nothing and keep the old values
    else{
        accelX -= accelErrorX;                  // Take the error out of X
        accelY -= accelErrorY;                  // Same for Y
        accelZ -= accelErrorZ;                  // Same for Z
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
    // atan2(y, x): the angle in radians, we multiply by 180/PI to get degrees
    accelAngleX = atan2(accelY,accelZ) * 180 / PI;  // Roll, from how gravity splits between Y and Z
    accelAngleY = -atan2(accelX, sqrt(square(accelZ) + square(accelY))) * 180 / PI;  // Pitch, from how much gravity lands on X
}

```

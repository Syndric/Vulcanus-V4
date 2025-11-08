#include <MPU6050_tockn.h>
#include <Wire.h>

MPU6050 mpu6050(Wire);

void setup() {
  Serial.begin(9600);
  Wire.begin();
  mpu6050.begin();
  Serial.println("Calculating gyro offsets. DO NOT MOVE MPU6050...");
  mpu6050.calcGyroOffsets(true); // Calculates offsets and prints status
  Serial.println("MPU6050 Gyro Test Ready.");
}

void loop() {
  mpu6050.update();
  // Prints X, Y, Z angular rates (in degrees/second)
  Serial.print("Angle: X=");
  Serial.print(mpu6050.getAngleX());
  Serial.print(" | Y=");
  Serial.print(mpu6050.getAngleY());
  Serial.print(" | Z=");
  Serial.println(mpu6050.getAngleZ());
  Serial.print("Offsets: X=");
  Serial.print(mpu6050.getGyroXoffset());
  Serial.print(" | Y=");
  Serial.print(mpu6050.getGyroYoffset());
  Serial.print(" | Z=");
  Serial.println(mpu6050.getGyroZoffset());
  delay(100);
}
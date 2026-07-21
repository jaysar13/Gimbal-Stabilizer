#include <Wire.h>
#include <ESP32Servo.h>

#define MPU_ADDR 0x68
#define ACCEL_XOUT_H 0x3B
#define PWR_MGMT_1 0x6B
#define ROLL_CENTER 80
#define PITCH_CENTER 98

Servo rollServo;
Servo pitchServo;

float smoothedRoll = 0;
float smoothedPitch = 0;
float alpha = 0.2;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(PWR_MGMT_1);
  Wire.write(0);
  Wire.endTransmission();

  rollServo.attach(18);
  pitchServo.attach(19);
}

void loop() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(ACCEL_XOUT_H);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);

  int16_t rawX = Wire.read() << 8 | Wire.read();
  int16_t rawY = Wire.read() << 8 | Wire.read();
  int16_t rawZ = Wire.read() << 8 | Wire.read();

  float accelX = rawX / 16384.0;
  float accelY = rawY / 16384.0;
  float accelZ = rawZ / 16384.0;

  float roll = atan2(accelY, accelZ) * 180.0 / PI;
  float pitch = atan2(-accelX, sqrt(accelY * accelY + accelZ * accelZ)) * 180.0 / PI;

  smoothedRoll = alpha * roll + (1 - alpha) * smoothedRoll;
  smoothedPitch = alpha * pitch + (1 - alpha) * smoothedPitch;

  int rollCommand = ROLL_CENTER - smoothedRoll;
  int pitchCommand = PITCH_CENTER + smoothedPitch;

  rollServo.write(rollCommand);
  pitchServo.write(pitchCommand);

  delay(20);
}

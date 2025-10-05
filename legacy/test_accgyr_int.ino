#include <Arduino.h>
#include "src/include/accgyrtpr.h"

float Ax, Ay, Az;
float Gx, Gy, Gz;

SensorType INT_mode = SENSOR_GYRO;

void setup() {
  // Force INT1 of LSM6DSOX low in order to enable I2C
  pinMode(AGT_INT_1, OUTPUT);
  digitalWrite(AGT_INT_1, LOW);
  delay(200);

  Serial.begin(9600);
  while(!Serial);

  if (!AGT_IMU.begin(INT_mode)) {
    Serial.println("Failed to initialize IMU!");
    while (1);
  }

  pinMode(AGT_INT_1, INPUT);
  attachInterrupt(AGT_INT_1, AGT_INT_1_cb, RISING);
}

void loop() {
  if (AGT_ready == 1U){
    AGT_ready = 0U;
    if (INT_mode = SENSOR_GYRO){
      AGT_IMU.readGyroscope(Gx, Gy, Gz);
      Serial.println("Gyroscope data: ");
      Serial.print(Gx);
      Serial.print('\t');
      Serial.print(Gy);
      Serial.print('\t');
      Serial.println(Gz);
      Serial.println();
    }else if (INT_mode = SENSOR_ACCEL){
      AGT_IMU.readAcceleration(Ax, Ay, Az);
      Serial.println("Accelerometer data: ");
      Serial.print(Ax);
      Serial.print('\t');
      Serial.print(Ay);
      Serial.print('\t');
      Serial.println(Az);
      Serial.println();
    }
  }

}
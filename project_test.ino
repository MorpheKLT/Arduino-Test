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


// #include <WiFiNINA.h>
// #include <PDM.h>

// bool LED_SWITCH = false;

// // default number of output channels
// static const char channels = 1;

// // default PCM output frequency
// static const int frequency = 20000;

// // Buffer to read samples into, each sample is 16-bits
// short sampleBuffer[512];

// // Number of audio samples read
// volatile int samplesRead;

// void setup() {
//   Serial.begin(9600);
//   pinMode(LEDB, OUTPUT);
//   while (!Serial);
//   // Configure the data receive callback
//   PDM.onReceive(onPDMdata);

//   // Optionally set the gain
//   // Defaults to 20 on the BLE Sense and -10 on the Portenta Vision Shields
//   // PDM.setGain(30);

//   // Initialize PDM with:
//   // - one channel (mono mode)
//   // - a 16 kHz sample rate for the Arduino Nano 33 BLE Sense
//   // - a 32 kHz or 64 kHz sample rate for the Arduino Portenta Vision Shields
//   if (!PDM.begin(channels, frequency)) {
//     Serial.println("Failed to start PDM!");
//     while (1);
//   }
// }

// void loop() {
//   // Wait for samples to be read
//   if (samplesRead) {

//     // Print samples to the serial monitor or plotter
//     for (int i = 0; i < samplesRead; i++) {
//       if (channels == 2) {
//         Serial.print("L:");
//         Serial.print(sampleBuffer[i]);
//         Serial.print(" R:");
//         i++;
//       }
//       Serial.println(sampleBuffer[i]);

//       if (sampleBuffer[i] > 10000 || sampleBuffer[i] <= -10000) {
//         LED_SWITCH = !LED_SWITCH;
//         if (LED_SWITCH) {
//           Serial.println();
//           digitalWrite(LEDB, HIGH);
//           Serial.println("ON!");
//           Serial.println();
//           delay(1000);
//         }
//         else {
//           Serial.println();
//           digitalWrite(LEDB, LOW);
//           Serial.println("OFF!");
//           Serial.println();
//           delay(1000);
//         }
//       }
//     }

//     // Clear the read count
//     samplesRead = 0;
//   }
// }

// /**
//    Callback function to process the data from the PDM microphone.
//    NOTE: This callback is executed as part of an ISR.
//    Therefore using `Serial` to print messages inside this function isn't supported.
//  * */
// void onPDMdata() {
//   // Query the number of available bytes
//   int bytesAvailable = PDM.available();

//   // Read into the sample buffer
//   PDM.read(sampleBuffer, bytesAvailable);

//   // 16-bit, 2 bytes per sample
//   samplesRead = bytesAvailable / 2;
// }
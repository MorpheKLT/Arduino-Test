#include <Arduino_LSM6DSOX.h>
#include <MadgwickAHRS.h>
#include <Arduino_Threads.h>
Madgwick filter;
unsigned long microsPerReading, microsPrevious;
float gx, gy, gz, ax, ay, az;

void setup(void) {
  Serial.begin(9600);
  while(!Serial);

  if (!IMU.begin()) {
    Serial.println("Failed to initialize IMU!");
    while (1);
  }
  filter.begin(104);
  microsPerReading = 1000000 / 104; // 100Hz
  microsPrevious = micros();
  Thread_1.start();
  Serial.println("IMU ready");
}

void loop() {
  // float roll, pitch, heading;
  unsigned long microsNow;
  microsNow = micros();
  static int displayCounter = 0;
  displayCounter++;
  if (microsNow - microsPrevious >= microsPerReading) {
    if (IMU.gyroscopeAvailable() && IMU.accelerationAvailable()) {
      IMU.readGyroscope(gx, gy, gz);
      IMU.readAcceleration(ax, ay, az);
      filter.updateIMU(gx, gy, gz, ax, ay, az);

      // print the heading, pitch and roll
      if (displayCounter >= 10){
        displayCounter = 0;
        roll.push(filter.getRoll());
        pitch.push(filter.getPitch());
      }
      // heading = filter.getYaw();
      // Serial.print("Orientation: ");
      // Serial.print(heading);
      // Serial.print(" ");
      // Serial.print(pitch);
      // Serial.print(" ");
      // Serial.println(roll);
      microsPrevious = microsPrevious + microsPerReading;
    }
  }
  // delay(10);
}

// #include <SD.h>
// #include <Arduino_Threads.h>
// File audioFile;
// const int chipSelect = 10; // 你的 SD 模块片选引脚

// void setup() {
//   Serial.begin(9600);
//   while (!Serial);

//   if (!SD.begin(chipSelect)) {
//     Serial.println("SD init failed!");
//     while (1);
//   }

//   audioFile = SD.open("test.bin", FILE_WRITE);
//   if (!audioFile) {
//     Serial.println("File open failed!");
//     while (1);
//   }
//   f.push(audioFile);
//   Thread_1.start();
// }

// void loop() {
//   audioFile.write(Sample_queue.pop());
// }

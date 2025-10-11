#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7789.h> // Hardware-specific library for ST7789
#include <SPI.h>
#include <Arduino_LSM6DSOX.h>
#include <MadgwickAHRS.h>

#define TFT_CS        5
#define TFT_RST       8 // Or set to -1 and connect to Arduino RESET pin
#define TFT_DC        9
#define TFT_MOSI      11  // Data out
#define TFT_SCLK      13  // Clock out
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

Madgwick filter;
unsigned long microsPerReading, microsPrevious;
float gx, gy, gz, ax, ay, az;

void setup(void) {
  Serial.begin(9600);
  while(!Serial);
  // OR use this initializer (uncomment) if using a 2.0" 320x240 TFT:
  // tft.init(240, 320);           // Init ST7789 320x240
  // tft.setRotation(1);
  // tft.setTextWrap(false);
  // tft.fillScreen(ST77XX_BLACK);
  // tft.setTextColor(ST77XX_BLUE);
  // tft.setTextSize(3);
  // tft.setCursor(0, 30);
  // tft.print("Roll:");
  // tft.setCursor(0, 60);
  // tft.print("Pitch:");
  // tft.setCursor(0, 90);
  // tft.print("Yaw:");

  if (!IMU.begin()) {
    Serial.println("Failed to initialize IMU!");
    while (1);
  }
  filter.begin(104);
  microsPerReading = 1000000 / 104; // 100Hz
  microsPrevious = micros();
  Serial.println("IMU ready");
}

void loop() {
  float roll, pitch, heading;
  unsigned long microsNow;
  microsNow = micros();
  if (microsNow - microsPrevious >= microsPerReading) {
    if (IMU.gyroscopeAvailable() && IMU.accelerationAvailable()) {
      IMU.readGyroscope(gx, gy, gz);
      IMU.readAcceleration(ax, ay, az);
      filter.updateIMU(gx, gy, gz, ax, ay, az);
      // tft.fillRect(110, 30, 150, 90, ST77XX_BLACK);
      // tft.setCursor(110, 30);
      // tft.print(filter.getRoll());
      // tft.setCursor(110, 60);
      // tft.print(filter.getPitch());
      // tft.setCursor(110, 90);
      // tft.print(filter.getYaw());

      // print the heading, pitch and roll
      roll = filter.getRoll();
      pitch = filter.getPitch();
      heading = filter.getYaw();
      // Serial.print("Orientation: ");
      Serial.print(heading);
      Serial.print(" ");
      Serial.print(pitch);
      Serial.print(" ");
      Serial.println(roll);

      microsPrevious = microsPrevious + microsPerReading;
    }
  }
  // delay(10);
}
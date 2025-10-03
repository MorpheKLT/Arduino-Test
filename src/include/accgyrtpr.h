#ifndef ACCGYRTPR_H
#define ACCGYRTPR_H

#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>

//reg Address
#define LSM6DSOX_ADDRESS            0x6A  //as slave address for I2C

#define LSM6DSOX_WHO_AM_I_REG       0X0F
#define LSM6DSOX_CTRL1_XL           0X10
#define LSM6DSOX_CTRL2_G            0X11

#define LSM6DSOX_STATUS_REG         0X1E  //last 3 bit indicates T G XL data avaliable

#define LSM6DSOX_CTRL6_C            0X15
#define LSM6DSOX_CTRL7_G            0X16
#define LSM6DSOX_CTRL8_XL           0X17

#define LSM6DSOX_OUT_TEMP_L         0X20
#define LSM6DSOX_OUT_TEMP_H         0X21

#define LSM6DSOX_OUTX_L_G           0X22
#define LSM6DSOX_OUTX_H_G           0X23
#define LSM6DSOX_OUTY_L_G           0X24
#define LSM6DSOX_OUTY_H_G           0X25
#define LSM6DSOX_OUTZ_L_G           0X26
#define LSM6DSOX_OUTZ_H_G           0X27

#define LSM6DSOX_OUTX_L_XL          0X28
#define LSM6DSOX_OUTX_H_XL          0X29
#define LSM6DSOX_OUTY_L_XL          0X2A
#define LSM6DSOX_OUTY_H_XL          0X2B
#define LSM6DSOX_OUTZ_L_XL          0X2C
#define LSM6DSOX_OUTZ_H_XL          0X2D

#define LSM6DSOX_INT1_CTRL          0X0D
// #define LSM6DSOX_INT2_CTRL       0X0E  //INT2 disabled
#define LSM6DSOX_ALL_INT_SRC        0X1A

#define AGT_INT_1 INT_IMU        //IMU interrupt(GPIO PIN21)

enum SensorType {
    SENSOR_ACCEL,
    SENSOR_GYRO
};


class AccGyrTpr{
  public:
    AccGyrTpr(TwoWire& wire, uint8_t slaveAddress);
    AccGyrTpr(SPIClass& spi, int csPin, int irqPin);
    ~AccGyrTpr();
    int begin(SensorType sensor);
    void end();
    int readGyroscope(float& x, float& y, float& z);
    int readAcceleration(float& x, float& y, float& z);

  private:
    int readRegister(uint8_t address);
    int readRegisters(uint8_t address, uint8_t* data, size_t length);
    int writeRegister(uint8_t address, uint8_t value);

  private:
    TwoWire* _wire;
    SPIClass* _spi;
    uint8_t _slaveAddress;
    int _csPin;
    int _irqPin;
    SPISettings _spiSettings;
};

extern volatile uint8_t AGT_ready;
void AGT_INT_1_cb();

extern AccGyrTpr AGT_IMU_LSM6DSOX;
#undef AGT_IMU
#define AGT_IMU AGT_IMU_LSM6DSOX

#endif
#include "accgyrtpr.h"

//Constructor of I2C
AccGyrTpr::AccGyrTpr(TwoWire& wire, uint8_t slaveAddress):
    _wire(&wire),
    _spi(NULL),
    _slaveAddress(slaveAddress){}
//Constructor of SPI
AccGyrTpr::AccGyrTpr(SPIClass& spi, int csPin, int irqPin):
    _wire(NULL),
    _spi(&spi),
    _csPin(csPin),
    _irqPin(irqPin),
    _spiSettings(1e7, MSBFIRST, SPI_MODE0){} //speedMaximum， dataOrder， dataMode
//Deconstructor
AccGyrTpr::~AccGyrTpr(){}

int AccGyrTpr::readRegister(uint8_t address){    //only read 1 Byte from the reg address
    uint8_t value;
    if (readRegisters(address, &value, sizeof(value)) != 1){    //read into value by the following function
        return -1;
    }
    return value;
}

int AccGyrTpr::readRegisters(uint8_t address, uint8_t* data, size_t length){
    if(_spi != NULL){   //SPI mode
        _spi->beginTransaction(_spiSettings);
        digitalWrite(_csPin, LOW);  //activate Chip Select
        _spi->transfer(0x80 | address); //MSB 1(read Mode) + 7 bit reg address
        _spi->transfer(data, length);   //read MISO into data, write data into MOSI 
        digitalWrite(_csPin, HIGH); //deactivate Chip Select
        _spi->endTransaction();
    }else{  //I2C mode
        _wire->beginTransmission(_slaveAddress);    //choose slave(7bit address)
        _wire->write(address);  //choose reg address
        if (_wire->endTransmission(false)!=0){  //(stop)false: restart, not release
            return -1;
        }
        if (_wire->requestFrom(_slaveAddress, length, true) != length){   //request ${length} bytes, which can be accessed by read()
            return 0;                                                     // (stop) default true: release after the request
        }
        for (size_t i=0; i<length; i++){
            *data++ = _wire->read();    //read 1 byte, then move the pointer further
        }
    }
    return 1;
}

int AccGyrTpr::writeRegister(uint8_t address, uint8_t value){   //write 1 byte
    if (_spi != NULL){  //SPI mode
        _spi->beginTransaction(_spiSettings);
        digitalWrite(_csPin, LOW);
        _spi->transfer(address);    //address: MSB 0(write Mode) + 7 bit reg address
        _spi->transfer(value);  //write 1 byte into reg
        digitalWrite(_csPin, HIGH);
        _spi->endTransaction();
    }else{  //I2C mode
        _wire->beginTransmission(_slaveAddress);
        _wire->write(address);
        _wire->write(value);
        if (_wire->endTransmission()!=0){   //（stop)default true
            return 0;
        }
    }
    return 1;
}

int AccGyrTpr::begin(SensorType sensor){
    if (_spi != NULL){  //SPI mode
        pinMode(_csPin, OUTPUT);
        digitalWrite(_csPin, HIGH); //deactivate Chip Select
        _spi->begin();  //call begin() in SPI.h
    }else{  //I2C mode
        _wire->begin(); //call begin() in Wire.h
    }
    if (!(readRegister(LSM6DSOX_WHO_AM_I_REG) == 0x6C || readRegister(LSM6DSOX_WHO_AM_I_REG) == 0x69 )){    //check chip type(fixed at 6Ch)
        end();
        return 0;
    }
                                            //ODR:output data rate      FS:full-scale selection
    writeRegister(LSM6DSOX_CTRL2_G, 0x4C);  //gyroscope control register 0100(ODR:104Hz) 11(FS_G:2000dps) 0(FS_125:not used) 0(fixed)
    writeRegister(LSM6DSOX_CTRL7_G, 0x00);  //gryroscope 0(high-performance mode:enabled)   0(HP_EN_G:HP disabled)  00(HPM_G:16mHz,disabled) 0(fixed)...  
    writeRegister(LSM6DSOX_CTRL1_XL, 0x4A); //accelerometer control register 0100(ODR:104Hz) 10(FS_XL:4g) 1(LPF2_XL_EN:second filter stage) 0(fixed)
    writeRegister(LSM6DSOX_CTRL8_XL, 0x09); //accelerometer 000(bandwidth:ODR/4) 0 1(fast-settling mode:enabled) 0(LP) 0 1(LPF2 output to 6D interrupt function)
    if (sensor == SENSOR_GYRO){
        writeRegister(LSM6DSOX_INT1_CTRL, 0x02);//Enable data-ready interrupt on INT1 000000 1(gyroscope) 0(accelerometer)
    }else if (sensor == SENSOR_ACCEL){
        writeRegister(LSM6DSOX_INT1_CTRL, 0x01);
    }
    return 1;
}

void AccGyrTpr::end(){
  if (_spi != NULL) {
    _spi->end();
    digitalWrite(_csPin, LOW);
    pinMode(_csPin, INPUT);
  } else {
    writeRegister(LSM6DSOX_CTRL2_G, 0x00);
    writeRegister(LSM6DSOX_CTRL1_XL, 0x00);
    _wire->end();
  }
}

int AccGyrTpr::readGyroscope(float& x, float& y, float& z){
    int16_t data[3];
    if (!readRegisters(LSM6DSOX_OUTX_L_G, (uint8_t*)data, sizeof(data))){
        x = NAN;
        y = NAN;
        z = NAN;
        return 0;
    }
    x = (data[0] / 32768.0) * 2000.0; //range from -32768(2^15) - +32767 (FS:2000dps, degrees per second)
    y = (data[1] / 32768.0) * 2000.0;
    z = (data[2] / 32768.0) * 2000.0;
    return 1;
}

int AccGyrTpr::readAcceleration(float& x, float& y, float& z){
    int16_t data[3];
    if (!readRegisters(LSM6DSOX_OUTX_L_XL, (uint8_t*)data, sizeof(data))){
        x = NAN;
        y = NAN;
        z = NAN;
        return 0;
    }
    x = (data[0] / 32768.0) * 4.0; //range from -32768(2^15) - +32767 (Full Scale:4g, 1g=9.8m/s^2)
    y = (data[1] / 32768.0) * 4.0;
    z = (data[2] / 32768.0) * 4.0;
    return 1;
}

volatile uint8_t AGT_ready = 0U; 
void AGT_INT_1_cb() {
  AGT_ready = 1U;
}

#ifdef LSM6DS_DEFAULT_SPI
AccGyrTpr AGT_IMU_LSM6DSOX(LSM6DS_DEFAULT_SPI, PIN_SPI_SS1, LSM6DS_INT);
#else
AccGyrTpr AGT_IMU_LSM6DSOX(Wire, LSM6DSOX_ADDRESS);
#endif
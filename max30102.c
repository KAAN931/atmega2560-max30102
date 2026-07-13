#include "max30102.h"
#include "i2c.h"
 void MAX30102_write(uint8_t reg, uint8_t data){
    I2Cstart();
    I2Csend(I2CaddrW);
    I2Csend(reg);
    I2Csend(data);
    I2Cstop();
}
 uint8_t MAX30102_read(uint8_t reg){
    I2Cstart();
    I2Csend(I2CaddrW);
    I2Csend(reg);
    I2Cstart();
    I2Csend(I2CaddrR);
    uint8_t data = I2CreadNACK();
    I2Cstop();
    return data;
}
 uint32_t MAX30102_read_3b(uint8_t reg){
    I2Cstart();
    I2Csend(I2CaddrW);
    I2Csend(reg);
    I2Cstart();
    I2Csend(I2CaddrR);
    uint8_t data1 = I2CreadACK();
    uint8_t data2 = I2CreadACK();
    uint8_t data3 = I2CreadNACK();
    uint32_t data=(((uint32_t)data1<<16)|((uint32_t)data2<<8)|(data3))& 0x03FFFF;
    I2Cstop();
    return data;
}
void MAX30102init()
{
MAX30102_write(SpO2_Config, 0x27);//readied sp02 for 18 bit resolution
MAX30102_write(ModeControl,0x02);
MAX30102_write(LED_PA_1,0XFF);
MAX30102_write(IE1,0x40);//interrupt is never used,the PRG_READY is polled
MAX30102_write(0x04,0x00);
MAX30102_write(0x05,0x00);
MAX30102_write(0x06,0x00);
}












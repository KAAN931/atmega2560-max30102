#include <avr/io.h>

#define	I2CaddrW 0xAE
#define I2CaddrR 0xAF

#define IE1         0x02
#define FIFO_DATA   0x07
#define ModeControl 0x09
#define SpO2_Config 0x0A
#define LED_PA_1    0x0C
#define LED_PA_2    0x0D

void MAX30102init(void);
uint8_t MAX30102_read(uint8_t reg);
void MAX30102_write(uint8_t reg, uint8_t data);
uint32_t MAX30102_read_3b(uint8_t reg);



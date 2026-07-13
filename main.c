#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include "display.h"
#include "max30102.h"
#include "i2c.h"
#include "usart0.h"
#include "keypad.h"

int main(void)
{
    init_display();
    init_I2C();
    init_USART0();
    init_keypad();
    
    sei();  // enable global interrupts
    
    _delay_ms(1000);
    MAX30102init();
    _delay_ms(1000);

    // loop forever
    while(1){
    while(!(MAX30102_read(0x00)&0x40));
    uint32_t data= MAX30102_read_3b(FIFO_DATA);
    USART0_send_num(data);
    } // while(1)
}


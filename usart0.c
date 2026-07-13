#include <avr/io.h>
#include <avr/interrupt.h>

volatile uint8_t buff, bp = 0, newqnh = 0;

uint8_t qnh[4]={"1013"};

void init_USART0()
{
    UBRR0H = 0;
    UBRR0L = 103;           // 9600 at 16MHz
    //UBRR1H = 0;
    //UCSR0B |= (1<<RXEN0)|(1<<TXEN0)|(1<<RXCIE0);   // RX, TX, RXI enable
    UCSR0B |= (1<<RXEN0)|(1<<TXEN0); // RX, TX enable
    //UCSR0B |= (1<<RXEN0)|(1<<RXCIE0);   // RX, RXI enable
    //UCSR1C |= (1<<UCSZ11)|(1<<UCSZ10);  // 8 bits DATA
    UCSR0C = 0x06;
    //DDRD |= (1<<3);
}
void USART0_send(uint8_t c){
    while(!(UCSR0A&(1<<UDRE0)));
    UDR0=c;
}
void USART0_send_num(uint32_t val){
    uint8_t state=0;
    uint8_t buff[6];
    buff[0]=val%10;
    buff[1]=(val/10)%10;
    buff[2]=(val/100)%10;
    buff[3]=(val/1000)%10;
    buff[4]=(val/10000)%10;
    buff[5]=(val/100000)%10;
    if(val==0){
        USART0_send('0');
    }
    else{
    for(int i=5;i>=0;i--){
        if(buff[i]!=0){
            state=1;
        }
        if(state==1){
            USART0_send(buff[i]+'0');
        }
       
    }
    }
    USART0_send('\n');
}
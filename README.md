# atmega2560-max30102

Bare-metal AVR firmware that reads a MAX30102 pulse-oximetry / heart-rate sensor over I2C
on an ATmega2560, streams the raw FIFO samples out over UART, and drives a character LCD
and a matrix keypad.

Written in C against `avr-libc` with no Arduino layer — registers are configured directly.

## Hardware

| Part | Connection |
| --- | --- |
| ATmega2560 | 16 MHz |
| MAX30102 | I2C (TWI) at 10 kbit/s, address `0xAE` / `0xAF` |
| Character LCD | PORTA (data), PORTC (control), refreshed from a Timer0 overflow ISR |
| Matrix keypad | PORTL nibble, latched on a PCINT0 pin-change interrupt |
| UART | USART0 at 9600 baud, 8N1 |

## Layout

| File | Purpose |
| --- | --- |
| `main.c` | Init, then poll the sensor's `PPG_RDY` flag and send each sample over UART |
| `max30102.c` / `.h` | Sensor register read/write and the 18-bit FIFO 3-byte read |
| `i2c.c` / `.h` | TWI primitives: start, stop, send, read with ACK/NACK |
| `display.c` / `.h` | LCD init and the timer-driven character-shift-out ISR |
| `keypad.c` / `.h` | Pin-change ISR that latches a keycode; `getkey()` consumes it |
| `usart0.c` / `.h` | UART init, byte send, and unsigned-integer send |

## Build

Requires `avr-gcc`, `avr-objcopy`, and `avrdude`.

```sh
make            # produces main.hex
make program    # flashes over stk500v2
make clean
```

The programmer port and MCU are set at the top of the `Makefile`:

```make
PORT=/dev/cu.usbserial-110
MCU=atmega2560
```

## Sensor configuration

`MAX30102init()` puts the device in heart-rate mode (`ModeControl = 0x02`) with the SpO2
config set for 18-bit resolution, LED1 pulse amplitude at full scale, and the FIFO pointers
cleared. The `PPG_RDY` interrupt is enabled in the status register but the line is not wired —
`main()` polls bit 6 of the interrupt-status register instead.

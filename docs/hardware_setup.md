# Hardware setup

Power off before changing wiring. Use common ground and 3.3 V logic.

| Function | LaunchPad pin | Connection |
|---|---|---|
| MPU6050 SCL | PB2 | SCL |
| MPU6050 SDA | PB3 | SDA |
| MPU6050 power | 3.3 V / GND | VCC / GND (compatible breakout) |
| MPU6050 address | — | AD0 low, address 0x68 |
| Potentiometer | PE3 / AIN0 | Wiper; outer terminals to 3.3 V and GND |
| Red LED / PWM | PF1 | Onboard LED |
| Blue LED | PF2 | Onboard LED |
| Green LED | PF3 | Onboard LED |
| SW1 | PF4 | Onboard active-low button |
| UART0 | PA0 / PA1 | RX / TX, onboard virtual COM |
| SPI0 | PA2 / PA3 / PA4 / PA5 | SCLK / FSS / MISO / MOSI |

```text
3.3 V ----+---- MPU6050 VCC
          +---- Pot outer terminal
GND ------+---- MPU6050 GND
          +---- Pot other outer terminal
PB2 ----------- MPU6050 SCL
PB3 ----------- MPU6050 SDA
PE3 ----------- Pot wiper
```

Ensure I2C pull-ups to 3.3 V are present (many breakout boards include them). For an isolated SPI loopback test, connect PA5 to PA4 with power off; the normal application does not transmit SPI test bytes.

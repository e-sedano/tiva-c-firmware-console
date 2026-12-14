# Firmware Foundation — TM4C123 Embedded Firmware Console

A bare-metal C firmware application for the TI Tiva C TM4C123GXL LaunchPad. It integrates register-level peripheral drivers, a cooperative scheduler, an interrupt-driven UART receive path, persistent configuration and sensor fault recovery.

## Features
- 80 MHz PLL and 1 ms SysTick timebase.
- UART CLI at 9600 baud (8N1), RX interrupts and ring buffer.
- GPIO RGB LED and polled SW1 button events.
- SPI master (1 MHz, mode 0), I2C master (50 kHz), MPU6050 six-axis raw measurements.
- 12-bit ADC and 1 kHz PWM with manual or potentiometer-controlled brightness.
- EEPROM-backed blink settings and exclusive GPIO/PWM ownership of PF1.
- Sensor initialization retries, invalid-data handling and I2C controller reset.

## Build and run
1. Install Keil MDK with Arm Compiler 6 (original build: 6.19), ARM CMSIS 6.2.0 and Keil TM4C_DFP 1.1.0.
2. Open `FirmwareFoundation.uvprojx` in the existing project directory. Preserve source paths and RTE startup files.
3. Connect the hardware as described in [Hardware setup](docs/hardware_setup.md).
4. Build and download to the LaunchPad using its onboard debugger.
5. Open the board's virtual COM port at 9600 baud, 8 data bits, no parity, one stop bit, no flow control. Enter `help`.

```text
led mode gpio
blink red 500
led mode pwm
brightness 50
led mode adc
led status
```

## Documentation
- [Architecture](docs/architecture.md)
- [Hardware setup](docs/hardware_setup.md)
- [Command reference](docs/command_reference.md)
- [Testing and fault recovery](docs/testing.md)
- [Review notes](docs/review.md)

## Validation
The supplied Keil build log reports zero errors and zero warnings (before removal of the temporary fault injection hook). Hardware regression and simulated recovery were reported successful by the project author. No independent rebuild or hardware measurements were performed for this documentation.

## Scope
Educational firmware, not a production RTOS or safety-critical system. Cooperative tasks and polling transactions have timing limitations. Vendor headers and startup files retain their original notices; review their redistribution terms before publishing. No new license is assigned here.

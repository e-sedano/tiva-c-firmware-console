# Final review and known limitations

- The uploaded project uses a flat source layout; keep it to preserve Keil paths.
- The final button implementation polls SW1; UART RX and SysTick use interrupts. Do not describe the final button path as interrupt-driven.
- Remove the temporary fault injection hook using the supplied replacement source, then rebuild.
- `Configuration_Save()` and scheduler registration return values are ignored in the current application.
- SPI transfers and some peripheral initialization waits are unbounded; cooperative task timing is not guaranteed.
- UART ring buffer push failure is ignored; overflow diagnostics are a future improvement.
- No automated unit test suite or UART system-health command was found in the archive.
- Exclude generated output and personal IDE settings. Preserve required RTE files and vendor notices; check redistribution terms before public release.

## Resume entry
**Bare-Metal Embedded Firmware Console | ARM Cortex-M4, C, Keil MDK**
- Developed register-level UART, SPI, I2C, ADC, PWM and EEPROM interfaces on a TM4C123 LaunchPad with centralized 80 MHz clock configuration.
- Implemented cooperative scheduling, interrupt-driven UART buffering, event-based button handling and a CLI with persistent configuration.
- Designed exclusive GPIO/PWM resource ownership and an MPU6050 recovery state machine; validated fault isolation and simulated recovery on hardware.

# Firmware architecture

```mermaid
flowchart TD
  Main[main.c] --> S[Cooperative scheduler]
  S --> CLI[CLI / command parser]
  S --> B[Button polling]
  B --> E[Event queue / manager]
  S --> A[App events]
  E --> A
  CLI --> L[LED controller]
  A --> L
  L --> BL[Blink service / GPIO]
  L --> P[PWM driver]
  S --> ADC[ADC driver]
  ADC --> L
  S --> M[MPU6050 driver]
  M --> I[I2C driver]
  CLI --> C[Configuration / EEPROM]
  U[UART RX interrupt] --> R[Ring buffer]
  R --> CLI
```

The clock is initialized before peripherals. SysTick supplies the scheduler timebase. SPI is initialized but has no periodic task. The application starts in GPIO mode using saved blink settings.

| Task | Requested interval |
|---|---:|
| CLI_Update | 1 ms |
| Button_Update | 10 ms |
| App_Update | 10 ms |
| MPU6050_Update | 100 ms |
| ADC_Update | 20 ms |
| LEDController_Update | 10 ms |

The scheduler supports eight task slots; six are registered. Tasks run cooperatively, not preemptively; intervals are targets rather than hard real-time guarantees.

GPIO mode enables blinking; manual PWM mode retains a commanded duty cycle; ADC mode converts the latest 12-bit sample to an integer percentage. Invalid ADC samples turn PWM off. PF1 is reassigned between GPIO and M1PWM5 by the controller and PWM driver.

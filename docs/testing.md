# Validation and fault recovery

## Evidence and reproduction
The author reported completion of the final 13-item regression checklist. The uploaded build log records ArmClang 6.19, 0 errors, 0 warnings, Code=8106, RO-data=1330, RW-data=8, ZI-data=1080 bytes. These are historical build results, not a new build of the cleaned source.

| Test | Reproduction / expected result |
|---|---|
| Clock | clockStatus=0; clockFrequency=80000000 (configured, not measured) |
| UART | help at 9600 8N1 |
| GPIO / button | blink red 500; SW1 toggles blinking |
| Scheduler | ADC and MPU sample counters increase |
| EEPROM | Set blink color/interval, power cycle, verify restored settings |
| SPI | Separate loopback harness, PA5 to PA4; compare transmitted/received bytes |
| I2C / MPU | mpuState=1, sample count increases, errors remain zero |
| ADC | Rotate potentiometer; readings 0–4095 |
| Manual PWM | led mode pwm; brightness 0, 50, 100 |
| ADC PWM | led mode adc; rotate potentiometer |
| Ownership | blink rejected in PWM mode; GPIO mode restores blinking |
| Fault isolation | Power off, disconnect sensor, restart; retries increase while ADC/LED continue |
| Software recovery | Temporary debug hook forces init/read failures; clear hook without reset and verify sampling resumes |

## Recovery state machine
```mermaid
stateDiagram-v2
  [*] --> Initializing
  Initializing --> Running: identity and wake succeed
  Initializing --> Recovery: initialization fails
  Running --> Recovery: three consecutive read failures
  Recovery --> Initializing: ten recovery ticks / reset I2C
```

The 100 ms task waits approximately one second in recovery before resetting the I2C controller. Data becomes invalid on failed reads. The debug hook was used for testing and is removed in the supplied cleanup replacement. Physical stuck-bus recovery is not guaranteed; individual transactions still use polling. Rebuild and repeat normal-operation tests after cleanup.

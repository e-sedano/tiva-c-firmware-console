# CLI reference

| Command | Behavior |
|---|---|
| `help` | Lists commands |
| `led status` | Reports current mode |
| `led mode gpio` | Selects GPIO mode |
| `led mode pwm` | Selects manual PWM |
| `led mode adc` | Selects potentiometer control |
| `brightness 50` | Sets duty cycle, 0–100, manual mode only |
| `blink red 500` | Starts blinking and attempts to save color/interval |
| `blink stop` | Stops blinking in GPIO mode |

Colors: red, blue, green, yellow, purple, cyan, white. Interval is a positive integer in milliseconds. SW1 toggles blinking in GPIO mode (starts red at 500 ms if stopped). Blink commands are rejected in PWM modes. Mode changes stop previous activity; mode and brightness are not persisted. EEPROM save errors are not currently reported by the CLI.

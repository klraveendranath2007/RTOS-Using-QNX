# Testing and validation checklist

Recorded actual observations from the target hardware and noted a test as passed if desired output is obtained.

| Test | LDR state | PIR state | Expected LED | Actual result |
|---|---|---|---|---|
| 1 | Bright / LOW | No motion / LOW | OFF | OFF |
| 2 | Bright / LOW | Motion / HIGH | OFF | OFF |
| 3 | Dark / HIGH | No motion / LOW | OFF | OFF |
| 4 | Dark / HIGH | Motion / HIGH | ON | ON |

## Additional checks

- [ ] Confirm GPIO17, GPIO27, and GPIO18 numbering matches the GPIO library.
- [ ] Confirm the LDR module produces a digital output and verify its HIGH/LOW polarity.
- [ ] Verify PIR output polarity and allow the sensor its specified warm-up time.
- [ ] Confirm all GPIO signals are 3.3 V-compatible.
- [ ] Confirm the LED has a current-limiting resistor or use a suitable driver/module.
- [ ] Verify the application reports initialization failures.
- [ ] Verify sensor read errors force the LED output LOW.
- [ ] Press Ctrl+C and confirm the application turns the LED off and releases GPIO resources.
- [ ] Repeat tests under different ambient light and motion conditions.

The source code's 200 ms `nanosleep()` is a nominal delay between loop iterations. Actual sampling frequency depends on GPIO call duration and operating-system scheduling.

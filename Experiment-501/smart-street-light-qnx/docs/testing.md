# Testing and validation checklist

Record actual observations from the target hardware. Do not mark a test as passed until it has been performed.

| Test | LDR state | PIR state | Expected LED | Actual result |
|---|---|---|---|---|
| 1 | Bright / LOW | No motion / LOW | OFF | Not yet recorded |
| 2 | Bright / LOW | Motion / HIGH | OFF | Not yet recorded |
| 3 | Dark / HIGH | No motion / LOW | OFF | Not yet recorded |
| 4 | Dark / HIGH | Motion / HIGH | ON | Not yet recorded |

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

## Results record

| Date | QNX image/BSP | GPIO library version | Test conditions | Observations |
|---|---|---|---|---|
| To be filled | To be filled | To be filled | To be filled | To be filled |

The source code's 200 ms `nanosleep()` is a nominal delay between loop iterations. Actual sampling frequency depends on GPIO call duration and operating-system scheduling.

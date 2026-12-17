# System architecture

## Functional block diagram

```text
          Ambient light
               |
               v
          +---------+
          |   LDR   | ---- digital level ----+
          +---------+                        |
                                             v
                                      +-------------+
          +---------+                 | Raspberry   |
          |   PIR   | -- motion ----> | Pi 4 running|
          +---------+                 | QNX Neutrino|
                                      |             |
                                      | C polling   |
                                      | application |
                                      +------+------+
                                             |
                                      GPIO18 output
                                             |
                                             v
                                        +--------+
                                        |  LED   |
                                        +--------+
```

## Application sequence

1. Install SIGINT and SIGTERM handlers.
2. Configure GPIO17 as the LDR input.
3. Configure GPIO27 as the PIR input with pull-down.
4. Configure GPIO18 as the LED output and initialize it LOW.
5. Read the LDR and PIR input levels.
6. Set the LED HIGH only when both inputs match the configured dark and motion levels.
7. Print sensor and output status.
8. Wait for the nominal 200 ms sampling interval and repeat.
9. On a termination signal, leave the loop, switch the LED off, release GPIO resources, and exit.

## Important implementation boundary

The application is a single-threaded, polling-based program. Sensor reads and LED writes use the `rpi_gpio` API. The source does not create threads, attach GPIO interrupts, or use QNX channel/message-passing calls.

# Smart Street Light Automation Using LDR and PIR Sensors on QNX Neutrino

A Raspberry Pi 4-based smart street light prototype that switches an LED on only when **darkness and motion are both detected**. The application is written in C and targets QNX Neutrino RTOS.

## Project overview

The system reads:
- **LDR sensor — GPIO17:** `GPIO_HIGH` is interpreted as dark; `GPIO_LOW` as bright.
- **PIR motion sensor — GPIO27:** `GPIO_HIGH` means motion detected; `GPIO_LOW` means no motion.
- **LED — GPIO18:** switched on only when both sensor conditions are true.

The application polls both inputs at a nominal 200 ms interval and prints the current sensor and output status to the console.

## Hardware

- Raspberry Pi 4
- LDR module with a digital output compatible with the GPIO input
- PIR motion sensor module with a 3.3 V-compatible output
- LED with a suitable current-limiting resistor, or a compatible LED module
- Breadboard and jumper wires
- Appropriate power supply

### GPIO allocation

| Component | Raspberry Pi BCM GPIO | Code constant | Direction |
|---|---:|---|---|
| LDR digital output | GPIO17 | `LDR_GPIO` | Input |
| PIR digital output | GPIO27 | `PIR_GPIO` | Input |
| LED control | GPIO18 | `LED_GPIO` | Output |

**Important:** Confirm the Raspberry Pi 4 header pin mapping, the sensor module's output voltage, and the GPIO library's pin-numbering convention before wiring. Do not apply 5 V to a Raspberry Pi GPIO. Use a current-limiting resistor for a bare LED. The LDR interface must provide a digital logic level; this program does not perform analog-to-digital conversion.

## Software requirements

- Raspberry Pi 4 running a compatible QNX Neutrino image/BSP
- QNX development environment and `qcc` compiler
- The `rpi_gpio` library/header used by the target QNX environment
- A target-side GPIO driver/service configured to support the library

This repository includes the application source. It does **not** include QNX SDP, a BSP, the GPIO library implementation, or a bootable QNX image.

## Control logic

| LDR input | PIR input | Interpreted condition | LED |
|---|---|---|---|
| LOW | LOW | Bright, no motion | OFF |
| LOW | HIGH | Bright, motion detected | OFF |
| HIGH | LOW | Dark, no motion | OFF |
| HIGH | HIGH | Dark, motion detected | ON |

The program uses a single-threaded polling loop. It is not interrupt-driven and does not implement multithreading or message-passing IPC.

## Repository structure

```text
smart-street-light-qnx/
├── src/
│   └── smart_street_light.c
├── docs/
│   ├── architecture.md
│   └── testing.md
├── .gitignore
├── LICENSE
└── README.md
```

## Build

The exact compiler target and library flags depend on the installed QNX SDP, BSP, and GPIO library. A representative command is:

```sh
qcc -Wall -Wextra -O2 -o smart_street_light src/smart_street_light.c
```

If the GPIO library requires additional include paths or libraries, add the corresponding `-I`, `-L`, and `-l` options supplied by that library's documentation. The include in the source file:

```c
#include "../include/public/rpi_gpio.h"
```

assumes the GPIO header is available at that relative path. If your installed library places it elsewhere, update the include path or compiler include options accordingly.

## Run

Copy the executable to the QNX target and run:

```sh
./smart_street_light
```

The console refreshes with sensor states and LED output. Press `Ctrl+C` to request a controlled shutdown. The application then switches the LED off and calls `rpi_gpio_cleanup()`.

## QNX concepts demonstrated

- A C application running as a QNX process
- POSIX signal handling using `SIGINT` and `SIGTERM`
- A `volatile sig_atomic_t` flag for requesting loop termination
- Periodic delay using `nanosleep()`
- GPIO input and output through the supplied GPIO library
- Initialization checks, runtime error handling, and cleanup

The 200 ms delay is a requested polling interval; it is not a guarantee of a hard real-time deadline. QNX microkernel architecture, priority-based scheduling, threads, and message-passing IPC are useful related platform concepts, but they are not implemented explicitly by this program.

## Safety and validation

Test with the LED output disconnected or safely current-limited before connecting the final circuit. Verify each sensor's output polarity independently. The source assumes `GPIO_HIGH` means dark for the LDR interface and motion for the PIR interface; adjust `DARK_LEVEL` or `MOTION_LEVEL` if your modules behave differently.

See [docs/testing.md](docs/testing.md) for a test checklist and [docs/architecture.md](docs/architecture.md) for the application flow.

## License

See [LICENSE](LICENSE). Replace the placeholder copyright holder before publishing if required.

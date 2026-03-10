# Gemini Project Context: STM32F412xx Drivers and Application

## Project Overview

This is an embedded C firmware project for an STM32F412xx microcontroller. The project is developed on a bare-metal level (no RTOS) and focuses on creating and using custom peripheral drivers. The codebase is structured to separate low-level hardware drivers from higher-level application logic.

*   **MCU:** STM32F412ZGTX
*   **IDE:** The presence of `.cproject`, `.project`, and `.launch` files indicates an Eclipse-based IDE, most likely **STM32CubeIDE**.
*   **Core Technologies:** Embedded C
*   **Architecture:**
    *   `drivers/`: Contains custom-built source and header files for MCU peripherals (e.g., GPIO, SPI).
    *   `Src/` & `Inc/`: Contain the main application logic. Multiple `main` files (e.g., `001_led_toggle.c`, `009_spi_message_rcv_it.c`) suggest this is a workspace for various exercises or application tests.
    *   `Startup/`: Contains the ARM Cortex-M startup file (`.s`).
    *   `Debug/`: Contains the build outputs (makefile, .elf, .map files).

## Building and Running

### Building

The project is built using `make`. The build process is managed by the Eclipse IDE, which executes `make` within the `Debug` directory.

To build from the command line, you can likely run:
```sh
# Navigate to the Debug directory
cd Debug
# Run the make command
make all
```

### Running / Flashing

This is firmware designed to run on the STM32 microcontroller. The `.launch` file contains configurations for running and debugging the code on the target hardware from within the IDE.

*   **TODO:** Document the specific command-line tool and commands for flashing the device outside of the IDE (e.g., using STM32_Programmer_CLI).

## Development Conventions

*   **Driver-Application Separation:** The code maintains a clear distinction between the peripheral drivers (`drivers/`) and the main application logic (`Src/`).
*   **Driver API:** The drivers are built around handle structures (e.g., `SPI_Handle_t`) and an `init` function, which is a common and effective pattern.
*   **Callbacks:** The SPI driver uses a weakly-defined `SPI_ApplicationEventCallback` function. This allows the application layer to easily implement custom logic to handle driver events (like transaction completion) without modifying the driver source code itself. This is a best practice for creating reusable drivers.
*   **Code Style:** Naming conventions appear consistent, using CamelCase for types (`SPI_Handle_t`) and functions (`SPI_PeripheralControl`), and uppercase with underscores for macros and constants (`SPI_BUSY_IN_RX`).
*   **Interrupts:** The application logic makes use of peripheral interrupts for efficient, non-blocking I/O, as seen in the SPI message handling example.

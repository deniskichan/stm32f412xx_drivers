# STM32F412 Bare-Metal Drivers

This repository is my practice project for STM32 bare-metal development in C.
I am writing peripheral drivers directly through registers (without HAL and without RTOS) and testing them in small app examples.

Target MCU: `STM32F412ZGTX`

## What is inside

- `drivers/Inc` and `drivers/Src`
GPIO, SPI, I2C, USART and RCC helper drivers.

- `bsp`
Board support modules built on top of drivers (`lcd` for HD44780 16x2 and `ds1307` RTC over I2C).

- `Src` and `Inc`
Small examples / test mains for specific topics (LED, SPI transfer, IRQ flow, etc.).

- `Startup`
Startup code and vector table.

- `Debug`
Generated build output from IDE/make.

## Driver status

- `GPIO`
Init/deinit, read/write/toggle, EXTI + NVIC config.

- `SPI`
Blocking TX/RX, interrupt TX/RX, callback hook.

- `I2C`
Master TX/RX (blocking + interrupt), slave data path, event/error IRQ handling.

- `USART`
Config (baud, parity, stop bits, word length), blocking + interrupt TX/RX.

- `RCC`
Peripheral clock helper functions.

## Build

```sh
cd Debug
make all
```

I usually build/debug from STM32CubeIDE, but command-line build works from `Debug`.

## Flash / Debug

ST-LINK + STM32CubeIDE launch configuration (`.launch` is included in the repo).

## Why this repo

I use this project to practice:

- register-level peripheral programming
- interrupt-driven communication
- writing reusable driver APIs instead of one-file demos
- keeping driver code separate from application code

## Notes

- This is an active learning project, so code style and APIs are being cleaned up as I go.
- Main focus is correctness of low-level logic and driver structure, not production polish yet.

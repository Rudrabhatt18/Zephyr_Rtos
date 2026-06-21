# FRDM-MCXN236 RGB LED Color Cycle

A Zephyr RTOS-based application that cycles through all possible color combinations on the NXP FRDM-MCXN236 development board's onboard RGB LED using physical GPIO pins and additive color mixing physics.

## Project Structure

01_FRDM_LED_BLINK/
├── CMakeLists.txt      # Build configuration script
├── prj.conf            # Project configuration (Kconfig)
├── README.md           # Project documentation
└── src/
    └── main.c          # Application source code

## Hardware Configuration
The application leverages the onboard RGB LED mapped through the Zephyr devicetree via custom or board-native node labels. The colors are mixed using Additive Color Theory:

| State | Red Pin | Green Pin | Blue Pin | Visual Result |
| :---: | :-----: | :-------: | :------: | :------------ |
| **0** |   OFF   |    OFF    |   OFF    | All Off       |
| **1** |   ON    |    OFF    |   OFF    | Pure Red      |
| **2** |   OFF   |    ON     |   OFF    | Pure Green    |
| **3** |   ON    |    ON     |   OFF    | Yellow        |
| **4** |   OFF   |    OFF    |    ON    | Pure Blue     |
| **5** |   ON    |    OFF    |    ON    | Magenta       |
| **6** |   OFF   |    ON     |    ON    | Cyan          |
| **7** |   ON    |    ON     |    ON    | White         |

---

## Prerequisites

Before building, ensure you have initialized your Zephyr development environment (.venv) and are inside your project workspace root.

### Required Configuration (prj.conf)
Ensure the GPIO driver is explicitly enabled in your configuration file:
CONFIG_GPIO=y

---

## Build and Flash Instructions

### 1. Build the Project
Compile the source code using the west toolchain specifying the target board identifier:

west build -b frdm_mcxn236

### 2. Flash to the Target Board
Connect your FRDM-MCXN236 board using the onboard LinkServer debugger USB port, then execute:

west flash

---

## How It Works
1. Initialization: The software sets the pins to GPIO_OUTPUT_INACTIVE. Since the hardware circuit behaves as GPIO_ACTIVE_LOW, Zephyr natively sets the hardware lines high so the LEDs start completely off.
2. Sequential Loop: Inside a non-blocking while(1) super-loop, the program shifts through explicit channel logic and yields the CPU for 1000ms using k_msleep(1000) at every step so the transitions are clear to the human eye.
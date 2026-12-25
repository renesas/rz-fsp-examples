/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    Demonstrates a dual-core application where LED blinking is controlled by two Arm Cortex-R52 cores (CPU0 and CPU1).
    After power-on, CPU0 initializes, copies the program for CPU1 to RAM (when booting from external flash),
    and releases CPU1 from reset. CPU0 controls LED0 and LED1, while CPU1 controls LED2 and LED3.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    -   Target board
        : Renesas Starter Kit+ for RZ/T2M

    -   Target Core
        : Cortex-R52 CPU0 and CPU1

    -   Boot mode
        : RAM execution
        : xSPI0 x1 boot mode
        : 16-bit bus NOR flash boot mode

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication)
        : IAR I-jet (for debugging in IAR EWARM)
        : USB Type-C cable supporting 5VDC (for power supply)
        : AC adapter for USB supporting 5VDC

4. Hardware Configurations:
    - Switch Settings
        RAM Execution (External flash memory must be blank)
        SW4.1 : ON
        SW4.2 : OFF
        SW4.3 : ON
        SW4.4 : ON
        SW6.1 : OFF

        xSPI0 x1 Boot Mode
        SW4.1 : ON
        SW4.2 : ON
        SW4.3 : ON
        SW4.4 : ON
        SW6.1 : OFF

        16-bit Bus NOR Flash Boot Mode
        SW4.1 : ON
        SW4.2 : OFF
        SW4.3 : ON
        SW4.4 : ON
        SW6.1 : ON

    - Jumper Settings
        J9   : Jumper 1-2 short (When using I-jet)
             : Jumper 1-2 open (When using J-Link OB)

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.

6. Verifying Operations:
    When this sample program runs correctly,
    the dual cores (CPU0 and CPU1) control the four LEDs on the board as follows:

    CPU0 Control Verification:
        User LED0 and User LED1 blink.

    CPU1 Control Verification:
        User LED2 and User LED3 blink.

    - EWARM Environment

        - RAM Execution

            Click the [Go] button in the CPU0 project to resume debugging.
            LED0 and LED1 on the board start blinking.

            Click the [Go] button in the CPU1 project to resume debugging.
            LED2 and LED3 on the board start blinking.

        - Flash Boot Mode (NOR Flash / xSPI0)

            Start debugging the CPU0 project using [Debug without Downloading].
            The CPU1 project starts automatically, and LED0, LED1, LED2, and LED3 on the board start blinking.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

3.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

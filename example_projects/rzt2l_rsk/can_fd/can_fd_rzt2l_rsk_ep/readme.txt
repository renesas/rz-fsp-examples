/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This example project performs a loopback by itself.

    In RZ/T2L Self-Test Mode 0 (External Loopback Mode), loopback operation is performed with CANFD 0ch.
    The sent message is ID: 0x20, and the sent data is 0-63, 64 bytes (using FD frames).
    Send in transmit buffer 0 and receive in receive FIFO buffer 0.
    After receiving in loopback, you can check the received data with g_can_rx_frame.
    You can check the CAN signal with the J33 connector.

    After debug connection to RSK board, this sample program initializes CANFD function.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    Terminal Console Application: Tera Term or a similar application (for IAR)


3. Hardware Requirements:
    -   Target board
        : Renesas Starter Kit+ for RZ/T2L

    -   Target Core
        : Cortex-R52 CPU0

    -   Boot mode
        : RAM execution

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication)
        : IAR I-jet (for debugging in IAR EWARM)
        : USB Type-C cable supporting 5VDC (for power supply)
        : AC adapter for USB supporting 5VDC

4. Hardware Configurations:
    -   SW4 settings must be below to start this sample program.
        SW4.1   : ON
        SW4.2   : ON
        SW4.3   : OFF

    -   ATCM wait cycle = 1 wait cycle
        SW4.4   : OFF

    -   This sample program uses Serial USB. Therefore, the following settings are required.
        SW4.7   : OFF
        CN32    : 1-2 short
        CN34    : 1-2 short
        CN35    : 1-2 short

    -   This sample program uses the CAN data transmission/reception function.
        Therefore, the following settings are required.
        SW5.1   : ON
        SW5.2   : OFF
        SW5.3   : OFF
        SW5.4   : OFF
        SW5.5   : OFF
        SW6.1   : ON
        SW6.2   : OFF
        SW6.3   : OFF
        SW6.4   : OFF

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   J33 connector : You can check the CAN signal.
        pin     -   signal
        --------------------
        J33.1   -   CAN_H
        J33.2   -   CAN_L
        J33.3   -   GND

6. Verifying Operations:
    The details of the operation flow are shown below.

    1.  Start the debugging and sample program as hal_entry().

    2.  R_CANFD_Open () initializes the CANFD settings.

    3.  Set R_CANFD_ModeTransition () to Self-Test Mode 0 (External Loopback Mode) mode.

    4.  R_CANFD_Write () is executed and the data is sent.

    5.  Wait for transmission completion and reception completion.

    6.  After the reception is completed, check the data received by loopback.

    -   EWARM environment

    1.  Connect I-Jet to J20 on the board to host PC and start EWARM.

    2.  Open the sample project "can_fd_rzt2l_rsk_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text           : "FSP Smart Configurator"
        Command             : "$RASC_EXE_PATH$"
        Argument            : "--compiler IAR configuration.xml"
        Initial Directory   : "$PROJ_DIR$"

    4.  Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    5.  Generate the code in the Smart Configurator.

    6.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    7.  While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.

    8.  Press the "Go" button again to execute the program.

    -   e²studio environment

    1.  Connect J-Link OB (J10) on the board to host PC and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select can_fd_rzt2l_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();" in startup_core.c .

    7.  Press the "Resume" button.
        The program will break at "main();" in main.c .

    8.  Press the "Resume" button again to execute the application program.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  (e²studio environment only)
    After building the project, the build completes normally,
    but there are times when warning markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "can_fd_rzt2l_rsk_ep"
    in Project Explorer, it can be deleted by "Index" > "Rebuild".

3.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

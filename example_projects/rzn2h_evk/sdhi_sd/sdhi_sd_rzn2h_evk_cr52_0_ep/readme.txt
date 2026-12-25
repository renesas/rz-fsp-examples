/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After a debug connection to the target board is established,
    wait until a card is inserted into the CN21 SD card slot.
    Once the card is inserted, this sample program initializes the SD function.
    Each piece of data read and written is one of the letters A to Z, in ascending alphabetical order.
    This sample program displays SD test results on a PC (terminal software) via a COM port.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    -   Target board
        : RZ/N2H Evaluation board

    -   Target Core
        : Cortex-R52 CPU0

    -   Boot mode
        : RAM execution

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication)
        : USB Type-C cable supporting power delivery(PD) and 15V/3A DC (for power supply)
        : AC adapter for USB supporting 15V/3A
        : SD Card

4. Hardware Configurations:
    -   The operating mode of the RZ/N2H
        DSW3.1  : ON
        DSW3.2  : OFF
        DSW3.3  : ON

    -   CPU0 ATCM wait cycle = 1 wait cycle
        DSW3.4  : OFF

    -   Reception of UART data for USB-to-serial conversion
        DSW5.8  : OFF

        DSW9.5  : ON
        DSW9.6  : OFF

    -   Transmission of UART data for USB-to-serial conversion
        DSW9.7  : ON
        DSW9.8  : OFF

    -   Use SD Slot(CN21)
        DSW5.1  : OFF
        DSW5.2  : ON

        DSW15.1 : OFF
        DSW15.2 : ON
        DSW15.3 : OFF
        DSW15.4 : ON

        DSW17.5 : OFF
        DSW17.6 : ON
        DSW17.7 : OFF
        DSW17.8 : ON

        JP23    : 3-4 short

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
        Connect the CN26 port on the board to the PC using a USB Micro-B cable for J-Link OB debugging.
    -   Serial Terminal Communication
        Connect the CN27 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Connect the SD card to the SD Slot (CN21).

6. Verifying Operations:
    1.  After debug connection to Evaluation board, wait until a card is inserted into the CN21 SD card slot.

    2.  Once the card is inserted, this sample program initializes the SD function.

    3.  Erase sector 3 of the SD card.

    4.  Write data to sector 3 of the SD card.

    5.  Read data from sector 3 of the SD card.

    6.  Verify that the data read matches the data written.

    7.  Wait until the card is removed.

    During operation, a simple message is displayed via USB serial communication (CN27).

    -   EWARM environment

    1.  Connect J-Link OB on the board (CN26) to the PC using a USB Micro-B cable and start EWARM.

    2.  Open the sample project "sdhi_sd_rzn2h_evk_cr52_0_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

            Menu Text           : "FSP Smart Configurator"
            Command             : "$RASC_EXE_PATH$"
            Argument            : "--compiler IAR configuration.xml"
            Initial Directory   : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Generate the code in the Smart Configurator.

    5.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    6.  While the board and J-Link OB are connected, click on the "Download and debug" button in the "Project" toolbar.
        The program will break at the first code in "main".

    7.  Press the "Go" button again to execute the program.
        Initial settings of cores and registers in SSLB and the sample application program will be run.

    -   e²studio environment

    1.  Connect J-Link OB (CN26 USB Micro-B) and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select sdhi_sd_rzn2h_evk_cr52_0_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-LINK are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6.  Press the "Resume" button.
        The program will break at "hal_entry();"in main.c .

    7.  Press the "Resume" button again to execute the application program.

Note:
1.  Each piece of data read and written is a letter from A to Z, in ascending alphabetical order.

2.  This sample program is a program that displays SD test results on a PC (terminal software) via a COM port.
    Set the serial port as follows.
    Port            :   When connected to a PC via a USB serial port, you will see two COM ports.
                        Connect to the higher numbered COM port of the two ports.
                        If no characters are output to the terminal when the program is running,
                        try connecting the other COM.
    Baud rate       :   115200
    Data            :   8bit
    Parity          :   None
    Stop            :   1bit
    Flow control    :   none

3.  when using "printf()" or "gets()" in this sample program,
    uncheck the default "Use newlib-nano" and check "Do not use syscalls".
    These settings are in Properties -> C/C++ Build -> Setting -> Tool Settings.

4.  (e²studio environment only)
    After building the project, the build completes normally,
    but there are times when warning markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "sdhi_sd_rzn2h_evk_cr52_0_ep"
    in Project Explorer, it can be deleted by "Index" > "Rebuild".

5.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

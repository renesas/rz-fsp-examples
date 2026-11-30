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
    GCC ARM A-Profile (AArch64 bare-metal): Version 13.2 rel1
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    -   Target board
        : RZ/N2H Evaluation board

    -   Target Core
        : Cortex-A55 Core0

    -   Boot mode
        : RAM execution

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication)
        : IAR I-jet (for debugging in IAR EWARM)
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
        DSW9.1  : ON
        DSW9.2  : OFF

    -   Transmission of UART data for USB-to-serial conversion
        DSW9.3  : ON
        DSW9.4  : OFF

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

    1.  Connect ICE and start EWARM.

    2.  Select [File]-[Open Workspace] from the EWARM menu,
        and open "sdhi_sd_rzn2h_evk_ca55_0_ep.eww" in the project folder.

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

            Menu Text           : "FSP Smart Configurator"
            Command             : "$RASC_EXE_PATH$"
            Argument            : "--compiler IAR configuration.xml"
            Initial Directory   : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Select [Project]-[Rebuild All] from the EWARM menu.

    5.  Select [Project]-[Download and Debug] from the EWARM menu.

    6.  Select [Debug]-[Go] from the EWARM menu to run the program.

    Note:
        To check memory with EWARM, set it as follows.
        1.  Select [I-jet]-[Memory Configuration] from the EWARM menu.
        2.  Select [New] under "Used ranges" from the Memory Configuration .
        3.  Set the "Start address" and "End address" in "Memory range" from Edit Memory Range as follows.
            Start address : 0x10200000
            End address : 0x103FFFFF

    -   e²studio environment

    1.  Connect ICE and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select sdhi_sd_rzn2h_evk_ca55_0_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Right click the "sdhi_sd_rzn2h_evk_ca55_0_ep" node and select [Build Project] to build the project.

    5.  Right click the "sdhi_sd_rzn2h_evk_ca55_0_ep" node in the [Project Explorer] view
        and select the [Debug As] → [Renesas GDB Hardware Debugging] menu.

    6.  Click "Yes" in the "Proceed with launch?" window.

    7.  Click "Switch" in the "Confirm Perspective Switch" window.

    8.  The program will break at "system_init();"in startup_core.c of "sdhi_sd_rzn2h_evk_ca55_0_ep".
        Press the "Resume" button.

    9.  The program will break at "hal_entry();"in main.c of "sdhi_sd_rzn2h_evk_ca55_0_ep".
        Press the "Resume" button.

Note:
1. Each piece of data read and written is a letter from A to Z, in ascending alphabetical order.

2.  This sample program is a program that displays SD test results on a PC (terminal software) via a COM port.
    Set the serial port as follows.
    Port            :   When connected to a PC via a USB serial port, you will see two COM ports.
                        Connect to the smaller numbered COM port of the two ports.
                        If no characters are output to the terminal when the program is running,
                        try connecting the other COM.
    Baud rate       :   115200
    Data            :   8bit
    Parity          :   None
    Stop            :   1bit
    Flow control    :   none

3.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

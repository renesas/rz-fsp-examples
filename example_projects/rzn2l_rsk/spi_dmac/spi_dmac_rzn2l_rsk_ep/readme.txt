/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    The e²studio project and the EWARM project of this example project are different sample programs.
    Items that differ between the two environments are marked with (e²studio environment) / (EWARM environment).

    -   e²studio environment
        This sample program demonstrates a typical use case of the SPI module on the RZ/N2L microcontroller. The project
        initializes SPI driver and configures 2 SPI channels in Master (Channel 2) and Slave mode (Channel 3) on the
        RZ/N2L microcontroller. After initialization, the master and slave can transmit and receive data based on commands
        from user sent through JLinkRTTViewer.

        On user input via RTT Viewer:
            1: Demonstrate SPI Write and Read individually.
            2: Demonstrate SPI Write Read simultaneously.
            3: Close all opened SPI modules and exits.

        This project supports the DMAC feature. In cases where this feature is not used in the application,
        please disable the DMAC feature by the following steps.
        - Set DMAC on Transmission and Reception to Disabled on the main stack of the driver in FSP Configuration.
        - Remove the DMAC sub-stacks that are linked to the main stack.

    -   EWARM environment
        After debug connection to RSK board, this sample program initializes the SPI.
        Loopback communication is performed using SPI ch2 and ch3.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    SEGGER J-Link RTT Viewer: Version 9.70 (e²studio environment)
    Terminal Console Application: Tera Term or a similar application (EWARM environment)

3. Hardware Requirements:
    -   Target board
        : Renesas Starter Kit+ for RZ/N2L

    -   Target Core
        : Cortex-R52 CPU0

    -   Boot mode
        : RAM execution

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication, EWARM environment)
        : IAR I-jet (for debugging in IAR EWARM)
        : USB Type-C cable supporting 5VDC (for power supply)
        : AC adapter for USB supporting 5VDC

4. Hardware Configurations:
    -   External flash memory must be blank to start this sample program (RAM execution).
        NOR flash memory on this board is blank, so set the operating mode switch for 16-bit bus boot mode (NOR flash).
        SW4.1 : ON
        SW4.2 : OFF
        SW4.3 : ON

    -   Switch Setting
        SW4.6   : OFF
        SW4.7   : ON
        SW8.8   : OFF
        SW8.9   : OFF
        SW8.10  : ON
        SW11.8  : OFF
        SW11.9  : OFF
        SW11.10 : ON
        CN25    : 1-2 short

    -   Jumper Setting
        J9      : Jumper 1-2 short (When using IAR I-jet, EWARM environment)
                : Jumper 1-2 open  (When using J-Link OB, e²studio environment)

5. Hardware Connections:
    (1) Connect IAR I-jet to the J20 (JTAG) connector on RSK board and to the PC for debugging
        (EWARM environment).
    (2) Connect the J10 port on RSK board to the PC using USB Micro-B cable for debugging with J-Link OB
        (e²studio environment).
    (3) Connect the CN16 port on RSK board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term) (EWARM environment).
    (4) Connect the CN5 port on RSK board to a power source using a USB Type-C cable for board
        power supply.
    (5) Connect SPI ch2 and ch3 pins as follows.
        Pins   : SPI ch2    SPI ch3
        ---------------------------
        SSL    : J26.1  -   CN1.6
        MOSI   : J26.2  -   CN1.4
        MISO   : J26.3  -   CN1.3
        SCK    : J26.4  -   CN1.2

6. Verifying Operations:
    The details of the operation flow are shown below.

    -   EWARM environment

        1.  Start the debugging and sample program as hal_entry().

        2.  R_SPI_Open() initializes SPI settings.

        3.  Verify dmac transfer settings are Null.

        4.  R_SPI_WriteRead() is executed, and start a sending and receiving transfer.

        5.  Wait for SPI_EVENT_TRANSFER_COMPLETE callback event.

        6.  Check dmac transfer settings.

        7.  R_SPI_Read() and R_SPI_Write() are executed, and start a master sending and slave receiving transfer.

        8.  Wait for SPI_EVENT_TRANSFER_COMPLETE callback event.

        9.  Check dmac transfer settings.

        10. R_SPI_Write() and R_SPI_Read() are executed, and start a master receiving and slave sending transfer.

        11. Wait for SPI_EVENT_TRANSFER_COMPLETE callback event.

        12. Check dmac transfer settings.

    -   e²studio environment

        Input the commands on J-Link RTT Viewer according to the displayed menu (1: Write and Read individually,
        2: Write Read simultaneously, 3: close all SPI modules). The result is displayed on J-Link RTT Viewer.

    The procedure to run the sample program is shown below.

    -   EWARM environment

    1.  Connect IAR I-jet to the J20 (JTAG) connector on RSK board and start EWARM.

    2.  Select [File]-[Open Workspace] from the EWARM menu,
        and open "spi_dmac_rzn2l_rsk_ep.eww" in the project folder.

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

            Menu Text           : "FSP Smart Configurator"
            Command             : "$RASC_EXE_PATH$"
            Argument            : "--compiler IAR configuration.xml"
            Initial Directory   : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Click "Generate Project Content" in the Smart Configurator to generate the code.

    5.  Select [Project]-[Rebuild All] from the EWARM menu.

    6.  Select [Project]-[Download and Debug] from the EWARM menu.

    7.  Select [Debug]-[Go] from the EWARM menu to run the program.

    -   e²studio environment

    1.  Connect the J10 port (J-Link OB) on RSK board and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select spi_dmac_rzn2l_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas DBG Hardware Debugging] menu.

    6.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();" in startup_core.c .

    7.  Press the "Resume" button.
        The program will break at "main();" in main.c .

    8.  Press the "Resume" button again to execute the application program.

    9.  Start J-Link RTT Viewer to observe the log (see Note 2).

Note:
1.  (EWARM environment only)
    Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  (e²studio environment only)
    Segger RTT block address may be needed to download and observe EP operation using a hex file with RTT-Viewer.
    RTT Block address for hex file committed in repository are as follows:
    a. e2studio: 0x30100000
    If an EP is modified, compiled, and downloaded please find the block address (for the variable in RAM called _SEGGER_RTT)
    in .map file generated in the build configuration folder (Debug/Release).

3.  (e²studio environment only)
    After building the project, the build completes normally, but there are times when warning markers such as "Cannot
    resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "spi_dmac_rzn2l_rsk_ep" in Project Explorer, it can be
    deleted by "Index" > "Rebuild".

4.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

5.  (EWARM environment only)
    In the sample program, MRCLK is selected in the configuration settings (MRCLK/MRIOCLK selection),
    but please check the selection of MRCLK and MRIOCLK depending on the board design.

/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    [IAR project]
    After debug connection to the RSK board, this sample program initializes the SPI.
    Loopback communication is performed using SPI ch0 and ch2.

    [e² studio project]
    This sample program demonstrates a typical use case of the SPI module on the RZ/T2M microcontroller. The project
    initializes SPI driver and configures 2 SPI channels in Master (Channel 0) and Slave mode (Channel 2) on the
    RZ/T2M microcontroller. After initialization, the master and slave can transmit and receive data based on commands
    from user sent through J-Link RTT Viewer.

    On user input via RTT Viewer:
    1: Demonstrate SPI Write and Read individually.
    2: Demonstrate SPI Write Read simultaneously.
    3: Close all opened SPI modules and exits.

    This project supports the DMAC feature. In cases where this feature is not used in the application,
    please disable the DMAC feature by the following steps.
    - Set DMAC on Transmission and Reception to Disabled on the main stack of the driver in FSP Configuration.
    - Remove the DMAC sub-stacks that are linked to the main stack.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    SEGGER J-Link RTT Viewer: Version 9.70 (e² studio project)
    Terminal Console Application: Tera Term or a similar application (IAR project)

3. Hardware Requirements:
    -   Target board
        : Renesas Starter Kit+ for RZ/T2M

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
    -   External flash memory must be blank to start this sample program (RAM execution).
        NOR flash memory on this board is blank, so set the operating mode switch for 16-bit bus boot mode (NOR flash).
        SW4.1 : ON
        SW4.2 : OFF
        SW4.3 : ON
        SW4.4 : ON

    -   This sample program runs on TCM and CPU frequency is set to 800MHz in the start up process.
        Therefore, the following settings (MDW = 1) are required.
        SW4.5 : OFF

    -   Set SW6 following.
        SW6.1 : ON

    -   Jumper Setting
        J9    : Jumper 1-2 short (When using I-jet)
              : Jumper 1-2 open (When using J-Link OB)

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Connect SPI ch0 and ch2 pins following.
        Pins   : SPI ch0    SPI ch2
        ---------------------------
        SSL    : JA3-A.20 - J26.1
        MOSI   : JA3-A.44 - J26.2
        MISO   : JA3-A.21 - J26.3
        SCK    : JA3-A.25 - J26.4

6. Verifying Operations:
    The details of the operation flow are shown below.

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

    -   EWARM environment

    1.  Connect the debugger (I-jet) and start EWARM.

    2.  Open the sample project "spi_dmac_rzt2m_rsk_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text          : "FSP Smart Configurator"
        Command            : "$RASC_EXE_PATH$"
        Argument           : "--compiler IAR configuration.xml"
        Initial Directory  : "$PROJ_DIR$"

    4.  Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    5.  Generate the code in the Smart Configurator.

    6.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    7.  While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.

    8.  Press the "Go" button again to execute the program.

    -   e² studio environment

    1.  Connect the debugger (J-Link OB) and start e² studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e² studio toolbar.
        -   Check the "select root directory" and select spi_dmac_rzt2m_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();"in startup_core.c .

    7.  Press the "Resume" button.
        The program will break at "main();"in main.c .

    8.  Press the "Resume" button again to execute the application program.

    The e² studio project uses the SEGGER J-Link RTT Viewer as its console. Open the RTT Viewer while the program
    is running, then follow the messages and the menu of the program.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows (IAR project):
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  In the sample program, MRCLK is selected in the configuration settings (MRCLK/MRIOCLK selection),
    but please check the selection of MRCLK and MRIOCLK depending on the board design.

3.  (e² studio environment only)
    After building the project, the build completes normally, but there are times when warning markers such as "Cannot
    resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "spi_dmac_rzt2m_rsk_ep" in Project Explorer, it can be
    deleted by "Index" > "Rebuild".

4.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

5.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

6.  (e² studio project only)
    SEGGER RTT block address may be needed to download and observe EP operation using a hex file with RTT Viewer.
    RTT block address for the hex file committed in the repository is as follows:
        e2studio: 0x30180000
    If an EP is modified, compiled, and downloaded, please find the block address (for the variable in RAM called
    _SEGGER_RTT) in the .map file generated in the build configuration folder (Debug/Release).

7.  (e² studio project only)
    User is expected to enter data of size not exceeding 64 bytes.
    As SPI bit width is set to 32 bits, each 4 bytes of user data input will be transferred in a single SPI
    transmission.
    The bytes sent for master should be bigger than the bytes sent for slave when using WriteRead operation.
    Operation is not guaranteed for any user input value other than integer, char (i.e., float, special char)
    through RTT.

8.  In this EP, the TRACE debugging feature has been disabled to allow SPI Channel 2 usage. Developers can still perform
    debugging through standard JTAG or SWD interfaces, which remain fully supported.

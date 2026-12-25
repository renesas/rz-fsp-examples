/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This sample program demonstrates a typical use case of the SPI module on the RZ/T2L microcontroller. The project 
    initializes SPI driver and configures 2 SPI channels in Master (Channel 1) and Slave mode (Channel 3).
    After initialization, the master and slave can transmit and receive data based on commands
    from user sent through JLinkRTTViewer.

    On user input via RTT Viewer:
        1: Demonstrate SPI Write and Read individually.
        2: Demonstrate SPI Write Read simultaneously.
        3: Close all opened SPI modules and exits.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    SEGGER J-Link RTT Viewer: Version 9.70 (for e2studio)
    Terminal Console Application: Tera Term or a similar application (for IAR)

3. Hardware Requirements:
    RZ supported boards: RZ/T2L-RSK.
    1 x RZ board.
    1 x USB Type-C cable.
    1 x IAR I-jet (for debugging in IAR EWARM).
    1 x USB Type-A to Mini-B cable (for serial communication in EWARM).
    1 x USB Type-A to micro USB cable.

4. Hardware Configurations:
    -   SW4 settings must be below to start this sample program.
        SW4.1   : ON
        SW4.2   : ON
        SW4.3   : OFF

    -   ATCM wait cycle = 1 wait cycle
        SW4.4   : OFF

    -   This sample program uses SPI1
        Therefore, the following settings are required.
        SW4.6   : OFF
        SW8.8   : OFF
        CN17    : 1-2 short

    -   This sample program uses the UART data transmission/reception function on SCI1.
        Therefore, the following settings are required.
        SW4.6   : OFF
        CN17    : 1-2 Short
        CN34    : 2-3 Short
        CN35    : 2-3 Short

    -   This sample program uses SPI3
        Therefore, the following settings are required.
        SW5.1   : OFF
        SW5.2   : ON
        SW5.3   : OFF
        SW5.4   : OFF
        SW5.5   : OFF
        SW5.6   : OFF
        SW5.7   : ON
        SW5.8   : OFF
        SW5.9   : OFF
        SW6.1   : OFF
        SW6.2   : ON
        SW6.3   : OFF
        SW6.4   : OFF
        SW6.5   : OFF
        SW6.6   : ON
        SW6.7   : OFF
        SW6.8   : OFF
        E2      : Open
        E3      : Open
        E23     : Short
        E24     : Short

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Configuring the RSK board circuit
        Connect SPI ch1 and ch3 pins
        Pins   : SPI ch1    SPI ch3
        ---------------------------
        SSL    : JA3-A.6  - J26.1
        MOSI   : JA3-A.8  - J26.2
        MISO   : JA3-A.7  - J26.3
        SCK    : JA3-A.48 - J26.4

6. Verifying Operations:
    The details of the operation flow are shown below.

    1.  Start the debugging and sample program as hal_entry().

    2.  R_SPI_Open() initializes SPI settings.

    3.  Verify dmac transfer settings are Null.

    4.  R_SPI_WriteRead() is executed, and start a sending and reciving transfer.

    5.  Wait for SPI_EVENT_TRANSFER_COMPLETE callback event.

    6.  Check dmac transfer settings.

    7.  R_SPI_Read() and R_SPI_Write() are executed, and start a master sending and slave reciving transfer.

    8.  Wait for SPI_EVENT_TRANSFER_COMPLETE callback event.

    9.  Check dmac transfer settings.

    10. R_SPI_Write() and R_SPI_Read() are executed, and start a master reciving and slave sending transfer.

    11. Wait for SPI_EVENT_TRANSFER_COMPLETE callback event.

    12. Check dmac transfer settings.

    -   EWARM environment

    1.  Connect I-Jet to J20 on the board to host PC and start EWARM.

    2.  Open the sample project "spi_dmac_rzt2l_rsk_ep.eww".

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
        -   Check the "select root directory" and select spi_dmac_rzt2l_rsk_ep and push "Finish".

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
1. User is expected to enter data of size not exceeding 64 bytes.
   As SPI bit width is set to 32 bits, each 4 bytes of user data input will be transferred in single SPI transmission.
   The bytes sent for slave should be lesser than the bytes sent for master when using WriteRead operation.
   Operation is not guaranteed for any user input value other than integer, char(i.e. float, special char) through RTT-Viewer.

2. (e²studio environment only)
   Segger RTT block address may be needed to download and observe EP operation using a hex file with RTT-Viewer.
   RTT Block address for hex file committed in repository are as follows:
   a. e2studio: 0x30080000

3. (e²studio environment only)
   If an EP is modified, compiled, and downloaded please find the block address (for the variable in RAM called _SEGGER_RTT) 
   in .map file generated in the build configuration folder (Debug/Release).

4.  (EWARM environment only)
    Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

5.  In the sample program, MRCLK is selected in the configuration settings (MRCLK/MRIOCLK selection),
    but please check the selection of MRCLK and MRIOCLK depending on the board design.

6.  (e²studio environment only)
    After building the project, the build completes normally, 
    but there are times when warning markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "spi_rzt2l_rsk_ep" in Project Explorer, 
    it can be deleted by "Index" > "Rebuild".

7.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

8.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

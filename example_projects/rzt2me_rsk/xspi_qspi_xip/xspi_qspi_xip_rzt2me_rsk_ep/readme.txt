/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This example project demonstrates execution from external Serial Flash memory using xSPI in XiP mode. Initialize
    the xSPI QSPI interface, then enable Quad mode and enter XiP. Run the blinky LED routine while code is fetched from
    the Serial Flash. Exit XiP and disable Quad mode to return to standard SPI operation. Progress and results are
    printed to the RTT Viewer.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    SEGGER J-Link RTT Viewer: Version 9.70 ( for e2studio)
    Terminal Console Application: Tera Term or a similar application ( for IAR)

3. Hardware Requirements:
    RZ supported boards: RZ/T2ME-RSK.
    1 x RZ board.
    1 x USB Type-C cable.
    1 x IAR I-jet (for debugging in IAR EWARM).
    1 x USB Type-A to Mini-B cable (for serial communication in EWARM).
    1 x USB Type-microB cable(when using the J-Link on board).

4. Hardware Configurations:
    (1) Boot Mode:
        xSPI0 boot mode (x1 boot Serial flash).

    (2) Set for DIP switches and jumper as follow:
        +===============+==========================+
        | Board setting | RZ/T2ME-RSK              |
        +===============+==========================+
        | Module board  | SW4-1  : ON              |
        |               | SW4-2  : ON              |
        |               | SW4-3  : ON              |
        |               | SW4-4  : Default         |
        |               | SW4-5  : OFF             |
        +---------------+--------------------------+

        - The user needs to short the jumper CN8 Pin2-3 to use QSPI(IC21).
        - The user needs to open the jumper J9 when using the J-Link OB.

5. Hardware Connections:
    (1) Connect the CN5 port of the RZ board to a 5V power source using a USB Type-C cable for board power supply.
    (2) Connect the J10 port of the RZ board to the PC using a USB Type-microB cable for board debugging when using the
        J-Link OB.
    (3) Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.

6. Verifying Operations:
    1.  Start the debugging and sample program as hal_entry().

    2.  R_XSPI_QSPI_Open() initializes xSPI as QSPI I/F settings.

    3.  qspi_set_Quad_Mode_enable() performs to set the Serial Flash to Quad Mode.

    4.  Enter Xip mode with R_XSPI_QSPI_XipEnter().

    5.  Run LED_blinky() in Xip mode.

    6.  Exit Xip mode with R_XSPI_QSPI_XipExit().

    7.  Exit Quad mode by executing qspi_set_Quad_Mode_disable().

    -   EWARM environment

    1.  Connect I-Jet to J20 on the board to host PC and start EWARM.

    2.  Open the sample project "xspi_qspi_xip_rzt2me_rsk_ep.eww".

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

    -   e²studio environment

    1.  Connect J-Link OB (J10) on board to the host PC and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select xspi_qspi_xip_rzt2me_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Right click the node of the project and select [Build Project] to build the project.

    5.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();" in startup_core.c .

    7.  Press the "Resume" button.
        The program will break at "main();" in main.c .

    8.  Press the "Resume" button again to execute the application program.

Note:
1. (e²studio environment only)
   Segger RTT block address may be needed to download and observe EP operation using a hex file with RTT-Viewer.
   RTT Block address for hex file committed in repository are as follows:
   a. e2studio: 0x30180000
2. (e²studio environment only)
   If an EP is modified, compiled, and downloaded please find the block address (for the variable in RAM called
   _SEGGER_RTT) in .map file generated in the build configuration folder (Debug/Release).

3.  (EWARM environment only)
    Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

4. Before powering on the board, set the boot mode for RAM execution without external flash, then flash the Hex
   file to allow safe flash programming without interference from existing code. After flashing, switch the boot
   mode back to xSPI0, power-cycle the board and attach SEGGER RTT Viewer to the _SEGGER_RTT address.

5.  (e²studio environment only)
    After building the project, the build completes normally, 
    but there are times when warning markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "xspi_qspi_xip_rzt2me_rsk_ep" in Project Explorer,
    it can be deleted by "Index" > "Rebuild".

6.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

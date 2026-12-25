/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    [IAR project]
    This example project demonstrates execution from external Serial Flash memory using xSPI in XiP mode.
    Initialize the xSPI QSPI interface, then enable Quad mode and enter XiP.
    Run the blinky LED routine while code is fetched from the Serial Flash.
    Exit XiP and disable Quad mode to return to standard SPI operation.
    Progress and results are printed to the serial terminal (Tera Term).

    [e² studio project]
    This example project demonstrates execution from external Serial Flash memory using xSPI in XiP mode.
    Initialize the xSPI QSPI interface, then enable Quad mode and enter XiP.
    Run the blinky LED routine while code is fetched from the Serial Flash.
    Exit XiP and disable Quad mode to return to standard SPI operation.
    Progress and results are printed to the RTT Viewer.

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
        : xSPI0 x1 boot mode

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication)
        : IAR I-jet (for debugging in IAR EWARM)
        : USB Type-C cable supporting 5VDC (for power supply)
        : AC adapter for USB supporting 5VDC

4. Hardware Configurations:
    -   Configuration of board by Switches and Jumper Blocks
        The operating mode of the RZ/T2M (xSPI0 boot mode).
        SW4.1 : ON
        SW4.2 : ON
        SW4.3 : ON
        SW4.4 : ON

    -   This sample program runs on TCM and CPU frequency is set to 800MHz in the start up process.
        Therefore, the following settings (MDW = 1) are required.
        SW4.5 : OFF

    -   When using QSPI(IC21) by connecting xSPI,
        short the jumper CN8-Pin2-3.

    -   Jumper Setting
        J9    : Jumper 1-2 short (When using I-jet)
              : Jumper 1-2 open (When using J-Link OB)

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.

6. Verifying Operations:
    1.  Start the debugging and sample program as hal_entry().

    2.  R_XSPI_QSPI_Open() initializes xSPI as QSPI I/F settings.

    3.  qspi_set_Quad_Mode_enable() performs to set the Serial Flash to Quad Mode.

    4.  Enter Xip mode with R_XSPI_QSPI_XipEnter().

    5.  Run LED_blinky() in Xip mode.

    6.  Exit Xip mode with R_XSPI_QSPI_XipExit().

    7.  Exit Quad mode by executing qspi_set_Quad_Mode_disable().

    -   EWARM environment

    1.  Connect the debugger (I-jet) and start EWARM.

    2.  Open the sample project "xspi_qspi_xip_rzt2m_rsk_ep.eww".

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
        -   Check the "select root directory" and select xspi_qspi_xip_rzt2m_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "r_bsp_software_delay_loop();"in bsp_delay_core.c .

    7.  Press the "Resume" button to run the application program.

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

2.  (e² studio environment only)
    After building the project, the build completes normally, but there are times when warning markers such as "Cannot
    resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "xspi_qspi_xip_rzt2m_rsk_ep" in Project Explorer,
    it can be deleted by "Index" > "Rebuild".

3.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

4.  (e² studio project only)
    SEGGER RTT block address may be needed to download and observe EP operation using a hex file with RTT Viewer.
    RTT block address for the hex file committed in the repository is as follows:
        e2studio: 0x30180000
    If an EP is modified, compiled, and downloaded, please find the block address (for the variable in RAM called
    _SEGGER_RTT) in the .map file generated in the build configuration folder (Debug/Release).

5.  (e² studio project only)
    Before powering on the board, set the boot mode for RAM execution without external flash, then flash the Hex
    file to allow safe flash programming without interference from existing code. After flashing, switch the boot
    mode back to xSPI0, power-cycle the board and attach SEGGER RTT Viewer to the _SEGGER_RTT address.

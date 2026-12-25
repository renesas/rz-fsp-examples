/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    [IAR project]
    After debug connection to the RSK board, this sample program initializes the xSPI.
    Performs to set the Serial Flash to Quad mode, and executes the PageProgram command and Read command.
    Then verify the data of PageProgram and Read.
    Finally read the data from Serial Flash by memory-mapped mode(direct-read from memory mapped address) and verify the
    data.

    [e² studio project]
    This Example Project demonstrates typical use of the xSPI_QSPI driver with an external Serial NOR flash.
    Configure xSPI for QSPI operation, enable Quad mode and 4-byte addressing, then erase a test sector.
    Issue Page Program (0x02) and Fast Read (0xEB) at a test address and verify the data.
    Read the same location via the memory-mapped region (direct read) and verify again.
    Finally, write a small buffer and confirm via mapped reads; status is printed to the RTT Viewer.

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

    -   When using QSPI(IC21) by connecting xSPI, short the jumper CN8-Pin2-3.

    -   Jumper Setting
        J9    : Jumper 1-2 short (When using I-jet)
              : Jumper 1-2 open (When using J-Link OB)

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.

6. Verifying Operations:
    The details of the operation flow are shown below.

    1.  Start the debugging and sample program as hal_entry().

    2.  R_XSPI_QSPI_Open() initializes xSPI as QSPI I/F settings.

    3.  qspi_set_Quad_Mode_enable() performs to set the Serial Flash to Quad Mode.

    4.  R_XSPI_QSPI_DirectTransfer() performs to send WriteEnable command("06h") and Quad Page Program command("02h"),
        then write "0x12" data to Serial Flash(address 0x000234).

    5.  R_XSPI_QSPI_DirectTransfer() performs to send Quad Read command("EBh") from Serial Flash address of 0x000234.

    6.  Verify the Program and Read data.

    7.  Read from Serial Flash address of 0x000234 by using memory-mapping mode.

    8.  Verify the Program and Read data.

    9.  R_XSPI_QSPI_Write() writes 8 bytes of data from Serial Flash address 0x0000100.

    10. Verify that the written data matches the data read in Memory-mapping mode.

    Note: After step 3., Chip erase command can be used (The default is commented out).
          It takes about 3 minutes for erasing.

    -   EWARM environment

    1.  Connect the debugger (I-jet) and start EWARM.

    2.  Open the sample project "xspi_qspi_rzt2m_rsk_ep.eww".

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
        -   Check the "select root directory" and select xspi_qspi_rzt2m_rsk_ep and push "Finish".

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

2.  (e² studio environment only)
    After building the project, the build completes normally, but there are times when warning markers such as "Cannot
    resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "xspi_qspi_rzt2m_rsk_ep" in Project Explorer, it can be
    deleted by "Index" > "Rebuild".

3.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

4.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

5.  (e² studio project only)
    SEGGER RTT block address may be needed to download and observe EP operation using a hex file with RTT Viewer.
    RTT block address for the hex file committed in the repository is as follows:
        e2studio: 0x30180000
    If an EP is modified, compiled, and downloaded, please find the block address (for the variable in RAM called
    _SEGGER_RTT) in the .map file generated in the build configuration folder (Debug/Release).

6.  ChipErase is a time-consuming process, so it is commented out when the program is provided.
    How to use Chip Erase
    (1). Comment out the Sector Erase process.
    (2). Uncomment the Chip Erase process

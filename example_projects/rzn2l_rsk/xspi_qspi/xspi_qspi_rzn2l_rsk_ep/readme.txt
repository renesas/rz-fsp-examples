/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This Example Project demonstrates typical use of the xSPI_QSPI driver with an external Serial NOR flash.
    After debug connection to RSK board, this sample program initializes the xSPI.
    Configure xSPI for QSPI operation, enable Quad mode, then erase a test sector (*1).
    Issue Page Program (0x02) and Fast Read (0xEB) at a test address and verify the data.
    Read the same location via the memory-mapped region (direct read) and verify again.
    Finally, write a small buffer and confirm via mapped reads.
    Status is printed on the terminal software (EWARM environment) or J-Link RTT Viewer (e²studio environment).
    *1: Chip Erase is commented out when the program is provided (see Note 5).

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

    -   When using QSPI(IC21) by connecting xSPI.
        CN8     : 2-3 short
        CN24    : 2-3 short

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

    9.  R_XSPI_QSPI_Write() writes 64 bytes of data from Serial Flash address 0x0000100.

    10. Verify that the written data matches the data read in Memory-mapping mode.

    The log is displayed as follows.
        -   EWARM environment    : on the terminal software (Tera Term) via CN16 (COM port).
        -   e²studio environment : on J-Link RTT Viewer (see Note 2).

    -   EWARM environment

    1.  Connect IAR I-jet to the J20 (JTAG) connector on RSK board and start EWARM.

    2.  Select [File]-[Open Workspace] from the EWARM menu,
        and open "xspi_qspi_rzn2l_rsk_ep.eww" in the project folder.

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
        -   Check the "select root directory" and select xspi_qspi_rzn2l_rsk_ep and push "Finish".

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
    If you want to remove the warning mark, after right-clicking "xspi_qspi_rzn2l_rsk_ep" in Project Explorer, it can be
    deleted by "Index" > "Rebuild".

4.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

5.  Chip Erase is a time-consuming process (about 3 minutes), so it is commented out when the program is provided.
    How to use Chip Erase:
    (1). Comment out the "Sector Erase" code block in hal_entry() function.
    (2). Uncomment the "Chip Erase" code block in hal_entry() function.
    (3). Re-build the project.
    (4). Download EP to RZ board and run the project. Then confirm "[CHIP ERASE] done." on the terminal software
         (EWARM environment) or J-Link RTT Viewer (e²studio environment).

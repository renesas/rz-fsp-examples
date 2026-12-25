/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    [IAR project]
    This sample program is dual core operation.
    It is an example of using the shared_memory module to send
    and receive data between the CPUs through the shared memory.
    After debug connection to the RSK board, this sample program initializes shared_memory functions.

    [e² studio project]
    This Example Project demonstrates inter-CPU data exchange using the shared_memory module on RZ/T.
    CPU0 initializes the shared memory field, both CPUs open the driver (peer waits until READY_TO_WRITE).
    CPU0 writes the first half of shared memory and generates interrupt to CPU1.
    CPU1 reads it from the shared memory, writes data to the second half, and generates interrupt to CPU0.
    CPU0 reads back, verifies the expected pattern, reports MATCH/FAIL, and both close the driver.
    The result is displayed on J-Link RTT Viewer at both CPU0 and CPU1 sides.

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

    1.  [CPU0] The shared memory field is initialized to zero.

    2.  [CPU0] R_SHARED_MEMORY_Open() is called.
        [CPU1] R_SHARED_MEMORY_Open() is called.

        The module which first called open function adds the constant value to
        the value of first address of the shared memory.
        After that, the counter module confirms the value is written
        and both modules are ready to write to the shared memory.

    3.  [CPU0] Wait until the module with R_SHARED_MEMORY_StatusGet().

    4.  [CPU0] R_SHARED_MEMORY_Write() is called.
        After the write, this function generates an interrupt to CPU1.
        [CPU1] When interrupted, a callback function created by customer is called.
        In this sample, the callback function sets a flag. CPU1 polls the flag.

        [CPU0] --> [Shared memory] --> [CPU1]

    5.  [CPU1] R_SHARED_MEMORY_Read() is called.

    6.  [CPU1] R_SHARED_MEMORY_Write() is called.
        After the write, this function generates an interrupt to CPU0.
        [CPU0] When interrupted, a callback function created by customer is called.
        In this sample, the callback function sets a flag. CPU0 polls the flag.

        [CPU0] <-- [Shared memory] <-- [CPU1]

    7.  [CPU0] R_SHARED_MEMORY_Read() is called.

    8.  [CPU0][CPU1] R_SHARED_MEMORY_Close() is called.

    -   EWARM environment

    1.  Connect the debugger (I-jet) and start EWARM.

    2.  [CPU0 Project]
        Open the sample projects "shared_memory_rzt2m_rsk_cpu0_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text          : "FSP Smart Configurator"
        Command            : "$RASC_EXE_PATH$"
        Argument           : "--compiler IAR configuration.xml"
        Initial Directory  : "$PROJ_DIR$"

    4.  Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    5.  Generate the code in the Smart Configurator.

    6.  Select the "Rebuild All" item from the "Project" menu to rebuild the CPU0 project.

    7.  [CPU1 Project]
        Open the sample projects "shared_memory_rzt2m_rsk_cpu1_ep.eww".

    8.  Start the Smart Configurator from "Tools". Generate the code for the CPU1 project in the Smart Configurator.

    9.  Select the "Rebuild All" item from the "Project" menu to rebuild the CPU1 project.
        After the rebuild is complete, close the CPU1 project.

    10. While the board and I-jet are connected, click on the "Download and debug" button
        in the "Project" toolbar of CPU0 project.
        After that, the CPU1 project will open and debug connection for CPU1 will also be started automatically.

    11. Press the "Start all cores" button in either CPU0 or CPU1 project to execute the program.

    -   e² studio environment

    1.  Connect the debugger (J-Link OB) and start e² studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e² studio toolbar.
        -   Check the "select root directory" and select shared_memory_rzt2m_rsk_cpu0_ep and
            shared_memory_rzt2m_rsk_cpu1_ep and push "Finish".

    3.  [CPU0 Project]
        Generate the code for the CPU0 project in the Smart Configurator.
        -   Double-click "configuration.xml" from the CPU0 project to start FSP Smart Configurator.
        -   Select [Generate Project Content] to generate code.

    4.  Build the CPU0 project.
        -   Right-click the CPU0 project to be debugged in the [Project Explorer] view.
        -   Select [Build Project] and build the CPU0 project.

    5.  [CPU1 Project]
        Generate the code for the CPU1 project in the Smart Configurator.
        -   Double-click "configuration.xml" from the CPU1 project to start FSP Smart Configurator.
        -   Select [Generate Project Content] to generate code.

    6.  Build the CPU1 project.
        -   Right-click the CPU1 project to be debugged in the [Project Explorer] view.
        -   Select [Build Project] and build the CPU1 project.

    7.  [CPU0 Project]
        While the board and J-Link OB are connected, start debugging in the following order.
        In [Project Explorer] view, right click the node of the CPU0 project to be debugged
        and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    8.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();"in startup_core.c .

    9.  Press the "Resume" button.
        The program will break at "main();"in main.c .

    10. [CPU1 Project]
        Then start debugging the CPU1 project.
        With CPU0 debug-connected, in [Project Explorer] view, right click the node of the CPU1 project to be debugged
        and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    11. The message : "A Renesas GDB debug session is already active" will appear, and select "No".

    12. In [Debug] view, you can see CPU0 project Thread and CPU1 project Thread.
        Click "system_init() at startup.c:X 0xXXXXXXXX" in CPU1 project Thread,
        then switches to the debug screen of CPU1.

    13. While CPU1 debugging screen, press the "Resume" button.
        The program will break at "main();" in main.c .

    14. Press the "Resume" button again to execute the CPU1 application program.

    15. [CPU0 Project]
        Then restart debugging the CPU0 project.

    16. In [Debug] view, Click "main() at main.c:X 0xXXXXXXXX" in CPU0 project Thread,
        then switches to the debug screen of CPU0.
        Press the "Resume" button again to execute the CPU0 application program.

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

2.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

3.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

4.  (e² studio project only)
    SEGGER RTT block address may be needed to download and observe EP operation using a hex file with RTT Viewer.
    RTT block address for the hex file committed in the repository is as follows:
        e2studio: 0x00002b80
    If an EP is modified, compiled, and downloaded, please find the block address (for the variable in RAM called
    _SEGGER_RTT) in the .map file generated in the build configuration folder (Debug/Release).

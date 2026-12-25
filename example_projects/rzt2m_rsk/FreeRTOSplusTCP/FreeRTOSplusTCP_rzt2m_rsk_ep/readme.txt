/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After connecting to the RSK board for debugging,
    this sample program starts by generating RTOS resources and initializing the system.
    It then starts the TCP/IP stack. Once the network is ready, the TCP/IP echo server task starts.
    The program also responds to ping requests.

    -   LED blinking : `src/blinky_thread_entry.c`
        -   Start LED blinking.
    -   Network Initialization : `src/net_thread_entry.c`
        -   Start FreeRTOS+TCP with own IP address settings.
            -   DHCP client is disabled.Fixed IP address(Default=192.168.0.100).
            -   Own IP address definition: `ucIPAddress`
    -   UDP echo Server: `src/udp_echo_server_thread_entry.c`
        -   Send UDP packet to the Device(Destination is Devcice IP address & Port No.10000) 
            will result in an echo response.
    -   TCP echo Server: `src/tcp_echo_server_thread_entry.c`
        -   Send TCP packet to the Device(Destination is Devcice IP address & Port No.10000) 
            will result in an echo response.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    Terminal Console Application: Tera Term or a similar application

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

    -   This sample program runs on TCM and CPU frequency is set to 800MHz in the start up process.
        Therefore, the following settings (MDW = 1) are required.
        SW4.5  : OFF

    -   Set SW6 following.
        SW6.1 : ON

    -   Set Jumper as following
        CN17 2-3 short
        CN18 1-2 short
        CN19 1-2 short
        CN20 1-2 short

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Connect the PC to the RZ/T2M ethernet connector0(ETH0 CN14) with a LAN cable.

6. Verifying Operations:
    The details of the operation flow are shown as below.

    1.  main()
        Generates resources for task initialization, creates tasks, and starts RTOS (scheduler).
    2.  blinky_thread_entry()
        Start LED blinking task.
    3.  net_thread_entry()
        Network Initialization.
        Startup FreeRTOS+TCP stack.
        Default IP address is defined.
    4.  udp_echo_server_thread_entry()
        Start UDP echo Server
    5.  tcp_echo_server_thread_entry()
        Start TCP echo Server

    -   EWARM environment

    1.  Connect ICE and start EWARM.

    2.  Open the sample project "FreeRTOSplusTCP_rzt2m_rsk_ep.eww".

    3.  Start the Smart Configurator from "Tools". Generate the code in the Smart Configurator.
        The Smart Configurator must be registered in advance under "Tools" > "Configure Tools".

        -   In "Tools" -> "Configure Tools", enter the following and select "New".
            Menu Text         : "RZ Smart Configurator"
            Command           : Describe the absolute path of your rasc.exe installation.
            Argument          : "--compiler IAR configuration.xml"
            Initial Dirrectory: "$PROJ_DIR$"

    4.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    5.  While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.
        The program will break at the first code in "main".

    6.  Press the "Go" button again to execute the program.
        Initial settings of cores and registers in SSLB and the sample application program will be run.

    -   e2studio environment

    1.  Connect ICE and start e2studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e2studio toolbar.
        -   Check the "select root directory" and select FreeRTOSplusTCP_rzt2m_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-LINK are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();"in startup_core.c .

    7.  Press the "Resume" button.
        The program will break at "main();"in main.c .

    8.  Press the "Resume" button again to execute the application program.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

3.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

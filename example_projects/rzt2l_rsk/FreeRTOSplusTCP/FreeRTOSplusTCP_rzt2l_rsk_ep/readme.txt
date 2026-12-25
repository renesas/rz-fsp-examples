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
    Terminal Console Application: Tera Term or a similar application (for IAR)

3. Hardware Requirements:
    -   Target board
        : Renesas Starter Kit+ for RZ/T2L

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
    -   SW4 settings must be below to start this sample program.
        SW4.1   : ON
        SW4.2   : ON
        SW4.3   : OFF

    -   ATCM wait cycle = 1 wait cycle
        SW4.4   : OFF

    -   Supply 1.8V power to VCC1833_2
        SW4.6   : ON
        CN17    : 2-3 short

    -   Supply 3.3V power to VCC1833_3
        SW4.7   : OFF
        CN32    : 1-2 short

    -   This sample program uses Serial USB. Therefore, the following settings are required.
        CN34    : 1-2 short
        CN35    : 1-2 short

    -   Use P22_3 as GMAC_RESETOUT# for Ethernet Port2
        SW8.1   : ON
        SW8.2   : OFF
        SW8.3   : OFF

    -   Use P22_1 as ETH2_INT# for Ethernet Port2
        SW8.4   : OFF
        SW8.5   : ON

    -   This sample program uses LED.
        Therefore, the following settings are required.
        SW7.4   : OFF
        SW7.5   : OFF
        SW7.6   : ON
        SW7.7   : OFF
        SW7.8   : OFF
        SW7.9   : OFF
        SW7.10  : ON
        SW8.10  : OFF
        CN18    : short
        CN23    : short

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Connect the PC to the RZ/T2L ethernet connector CN7 (ETH2) with a LAN cable.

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

    1.  Connect I-Jet to J20 on the board to host PC and start EWARM.

    2.  Open the sample project "FreeRTOSplusTCP_rzt2l_rsk_ep.eww".

    3.  Start the Smart Configurator from "Tools". Generate the code in the Smart Configurator.
        The Smart Configurator must be registered in advance under "Tools" > "Configure Tools".
        -   In "Tools" -> "Configure Tools", enter the following and select "New".
            Menu Text           : "RZ Smart Configurator"
            Command             : Describe the absolute path of your rasc.exe installation.
            Argument            : "--compiler IAR configuration.xml"
            Initial Directory   : "$PROJ_DIR$"

    4.  Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    5.  Generate the code in the Smart Configurator.

    6.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    7.  While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.

    8.  Press the "Go" button again to execute the program.

    -   e2studio environment

    1.  Connect J-Link OB (J10) on board to the host PC and start e2studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e2studio toolbar.
        -   Check the "select root directory" and select FreeRTOSplusTCP_rzt2l_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();" in startup_core.c .

    7.  Press the "Resume" button.
        The program will break at "main();" in main.c .

    8.  Press the "Resume" button again to execute the application program.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2. The host PC must have one Ethernet interface configured with static IP on the same subnet as the board:
   ETH <-> 192.168.0.1 (PC side), board = 192.168.0.100

3. How to set on the host PC (generic steps):
    (1) Open the operating system network settings and identify the Ethernet adapter that is physically connected to 
    the board.
    (2) Edit that adapter’s IPv4 settings and configure the following:
        IP address: 192.168.0.1
        Subnet mask: 255.255.255.0
        Default gateway: leave empty (not required for local ping test)

4. Ping verification from host PC
    From the host PC, perform a ping test to `192.168.0.100` via Command Prompt and confirm the board is reachable.

5. UDP/TCP packet verification from host PC
    (1) Download the Packet Sender Software (https://packetsender.com/download#show) and install it on the Host PC.
    (2) Configure a UDP packet with the following settings:
        - Protocol: UDP
        - Address: `192.168.0.100`
        - Port: `10000`
        - Payload: any ASCII text (for example, Hello_UDP_RZT2L)
    (3) Send the UDP packet to the board.
    (4) Verify on the host PC that the same payload is echoed back from the board.
    (5) Configure a TCP packet with the following settings:
        - Protocol: TCP
        - Address: `192.168.0.100`
        - Port: `10000`
        - Payload: any ASCII text (for example, Hello_TCP_RZT2L)
    (6) Send the TCP packet to the board.
    (7) Verify on the host PC that the same payload is echoed back from the board.

6. Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

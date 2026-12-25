/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This software is a sample program designed to demonstrate ping response functionality using the Ethernet driver for the RZ/T2L device.
    By default, it enables Ethernet communication via Ethernet port 2 (ETH2) on the RZ/T2L board.
    To evaluate simultaneous Ethernet communication, the host PC must have one available Ethernet interface, 
    it connected to a corresponding port on the board.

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
    1 x Ethernet cable.

4. Hardware Configurations:
    (1) Boot Mode:
        16-bit bus boot mode (NOR flash).
    (2) Set for DIP switches and jumpers as follow:
    Hardware Connection:

        1. External flash memory must be blank to start this sample program (RAM execution).
        NOR flash memory on this board is blank, so set the operating mode switch for 16-bit bus boot mode (NOR flash).
        SW4.1 : ON
        SW4.2 : ON
        SW4.3 : ON
        SW4.4 : OFF
        SW4.5 : ON
        SW4.6 : ON
        SW4.7 : OFF
        SW4.8 : OFF

        2. Set SW5 following.
        SW5.1 : ON
        SW5.2 : OFF
        SW5.3 : OFF
        SW5.4 : OFF
        SW5.5 : OFF
        SW5.6 : OFF
        SW5.7 : OFF
        SW5.8 : OFF
        SW5.9 : ON
        SW5.10: OFF

        3. Set SW6 following.
        SW6.1 : ON
        SW6.2 : OFF
        SW6.3 : OFF
        SW6.4 : OFF
        SW6.5 : OFF
        SW6.6 : OFF
        SW6.7 : OFF
        SW6.8 : ON
        SW6.9 : OFF
        SW6.10: OFF

        4. Set SW7 following.
        SW7.1 : OFF
        SW7.2 : OFF
        SW7.3 : ON
        SW7.4 : OFF
        SW7.5 : OFF
        SW7.6 : ON
        SW7.7 : OFF
        SW7.8 : OFF
        SW7.9 : OFF
        SW7.10: ON

        5. Set SW8 following.
        SW8.1 : ON
        SW8.2 : OFF
        SW8.3 : OFF
        SW8.4 : OFF
        SW8.5 : ON
        SW8.6 : OFF
        SW8.7 : OFF
        SW8.8 : OFF
        SW8.9 : ON
        SW8.10: OFF

        6. Set Connectors following.
        CN17:2-3 short
        CN32:1-2 short
        CN33:1-2 short
        CN34:1-2 short
        CN35:1-2 short
        CN18: short
        CN23: short

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Connect the Ethernet port of the host PC to the ETH2 connector on the board using an Ethernet cable.

6. Verifying Operations:
    The following IP address is assigned to the port on the board side.
    ETH2 : 192.168.10.100

    Set the host PC Ethernet port connected to ETH2 to the same network as the board-side IP address.

    -   Execution of the sample program

    1.  Confirm that the startup information appears on the terminal software.

    2.  From the command prompt of the host PC, execute the following command.
        ping 192.168.10.100

    3.  Confirm that the board-side Ethernet port returns a ping response.

    -   EWARM environment

    1.  Connect I-Jet to J20 on the board to host PC and start EWARM.

    2.  Open the sample project "ethernet_rzt2l_rsk_ep.eww".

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

    1.  Connect J-Link OB (J10) on the board to host PC and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check "Select root directory", select ethernet_rzt2l_rsk_ep, and click "Finish".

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
1. (e²studio environment only)
   Segger RTT block address may be needed to download and observe EP operation using a hex file with RTT-Viewer.
   RTT Block address for hex file committed in repository are as follows:
   a. e2studio: 0x300860f0

2. (e²studio environment only)
   If an EP is modified, compiled, and downloaded please find the block address (for the variable in RAM called _SEGGER_RTT) 
   in .map file generated in the build configuration folder (Debug/Release).

3.  (EWARM environment only)
    Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

4.  (e²studio environment only)
    After building the project, the build completes normally, 
    but there are times when warning markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "ethernet_rzt2l_rsk_ep" in Project Explorer, 
    it can be deleted by "Index" > "Rebuild".

5.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

6.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

7.  Communication speed is fixed at 1 Gbps, full duplex. (Communication at 10/100Mbps is not possible)

8. The host PC must have one Ethernet interface configured with static IPs on the same subnet as the board:
   ETH2 <-> 192.168.10.1 (PC side), board = 192.168.10.100

9. How to set on the host PC (generic steps):
    (1) Open the operating system’ network settings and identify the Ethernet adapter that is physically connected to ETH2 on the board.
    (2) Edit that adapter’s IPv4 settings and configure the following:
        IP address: 192.168.10.1
        Subnet mask: 255.255.255.0
        Default gateway: leave empty (not required for local ping test)

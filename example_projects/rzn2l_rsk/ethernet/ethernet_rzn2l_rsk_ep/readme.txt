/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This sample program demonstrates ping response functionality using the Ethernet driver for the RZ/N2L device.
    By default, it enables Ethernet communication via three ports: ETH0, ETH1, and ETH2 on the RZ/N2L board.
    To evaluate simultaneous 3-port Ethernet communication, the host PC must have three available Ethernet
    interfaces, each connected to a corresponding port on the board.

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
        : 3 x Ethernet cables

4. Hardware Configurations:
    -   External flash memory must be blank to start this sample program (RAM execution).
        NOR flash memory on this board is blank, so set the operating mode switch for 16-bit bus boot mode (NOR flash).
        SW4.1 : ON
        SW4.2 : OFF
        SW4.3 : ON
        SW4.4 : ON  (e²studio environment)
        SW4.5 : OFF (e²studio environment)

    -   Use Ethernet
        SW4.7   : OFF
        CN17    : 2-3 short
        CN20    : 1-2 short
        CN21    : 1-2 short
        CN22    : 1-2 short

    -   Set SW8 following (e²studio environment).
        SW8.4 : OFF
        SW8.5 : ON
        SW8.6 : OFF
        SW8.7 : ON
        SW8.8 : OFF
        SW8.9 : OFF
        SW8.10: ON

    -   Set SW11 following (e²studio environment).
        SW11.4 : OFF
        SW11.5 : ON
        SW11.6 : OFF
        SW11.7 : ON
        SW11.8 : OFF
        SW11.9 : OFF
        SW11.10: ON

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
    (5) Connect the Ethernet ports of the host PC to the ETH0, ETH1, and ETH2 connectors on RSK board
        using Ethernet cables.

6. Verifying Operations:
    The details of the operation flow are shown below.

    The following IP addresses are assigned to each port on the board side.
        ETH0 : 192.168.10.100
        ETH1 : 192.168.20.100
        ETH2 : 192.168.30.100
    Set the host PC Ethernet port connected to each board port to the same network as the
    corresponding board-side IP address (see Note 5).

    1.  Start the debugging and sample program as hal_entry().

    2.  Confirm that the startup information appears on the terminal software (EWARM environment) or J-Link RTT Viewer (e²studio environment).

    3.  From the command prompt of the host PC, execute the following commands.
        ping 192.168.10.100
        ping 192.168.20.100
        ping 192.168.30.100

    4.  Confirm that each board-side Ethernet port returns a ping response.

    -   EWARM environment

    1.  Connect IAR I-jet to the J20 (JTAG) connector on RSK board and start EWARM.

    2.  Select [File]-[Open Workspace] from the EWARM menu,
        and open "ethernet_rzn2l_rsk_ep.eww" in the project folder.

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
        -   Check the "select root directory" and select ethernet_rzn2l_rsk_ep and push "Finish".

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
    a. e2studio: 0x30106100
    If an EP is modified, compiled, and downloaded please find the block address (for the variable in RAM called _SEGGER_RTT)
    in .map file generated in the build configuration folder (Debug/Release).

3.  (e²studio environment only)
    After building the project, the build completes normally, but there are times when warning markers such as "Cannot
    resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "ethernet_rzn2l_rsk_ep" in Project Explorer, it can be
    deleted by "Index" > "Rebuild".

4.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

5.  The host PC must have three Ethernet interfaces configured with static IPs on the same subnet as the board:
        ETH0 <-> 192.168.10.1 (PC side), board = 192.168.10.100
        ETH1 <-> 192.168.20.1 (PC side), board = 192.168.20.100
        ETH2 <-> 192.168.30.1 (PC side), board = 192.168.30.100
    How to set on the host PC (generic steps):
        (1) Open the operating system's network settings and identify the Ethernet adapter that is physically
            connected to ETH0 on the board.
        (2) Edit that adapter's IPv4 settings and configure the following:
            IP address: 192.168.10.1
            Subnet mask: 255.255.255.0
            Default gateway: leave empty (not required for local ping test)
        (3) Repeat the above steps for the adapters connected to ETH1 and ETH2, using IP addresses 192.168.20.1
            and 192.168.30.1 respectively.

6.  ETH1 and ETH2 are already enabled in this sample program. When creating a new project, only
    ETH0 is enabled by default. Add ETH1 and ETH2 as follows.
    (1) In the FSP Smart Configurator, select the PHY to add, and then select
        [New] -> [Ethernet Driver on r_ether_phy].
    (2) On the PHY [Properties] tab, set "PHY-LSI Address" as follows.
        ETH0 : 0
        ETH1 : 1
        ETH2 : 2
    (3) Click [Generate Project Content].
    (4) Rebuild the project.

7.  The management tag function of ETHSW is already enabled in this sample program. When creating
    a new project, enable it as follows.
    (1) Select ETHSW in the FSP Smart Configurator.
    (2) On the ETHSW [Properties] tab, set "Management port specific tag" to "Enabled".

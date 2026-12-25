/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This sample program performs ping responses using the Ethernet driver for RZ/N2L.
    The program is executed from the serial flash connected to xSPI0 (xSPI0 x1 boot mode).
    This sample program performs Ethernet communication with three ports, ETH0, ETH1, and ETH2,
    in the default state. When evaluating three-port simultaneous communication, three Ethernet
    ports are required on the host PC side.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    -   Target board
        : Renesas Starter Kit+ for RZ/N2L

    -   Target Core
        : Cortex-R52 CPU0

    -   Boot mode
        : xSPI0 x1 boot mode

    -   Miscellaneous
        : USB Mini-B cable (for serial communication)
        : IAR I-jet (for debugging in IAR EWARM)
        : USB Type-C cable supporting 5VDC (for power supply)
        : AC adapter for USB supporting 5VDC
        : 3 x Ethernet cables

4. Hardware Configurations:
    -   The operating mode of the RZ/N2L : xSPI0 boot mode (x1 boot serial flash)
        SW4.1 : ON
        SW4.2 : ON
        SW4.3 : ON

    -   Use Ethernet
        SW4.7   : OFF
        CN17    : 2-3 short
        CN20    : 1-2 short
        CN21    : 1-2 short
        CN22    : 1-2 short

    -   Jumper Setting
        J9      : Jumper 1-2 short (When using IAR I-jet)

5. Hardware Connections:
    (1) Connect IAR I-jet to the J20 (JTAG) connector on RSK board and to the PC for debugging.
    (2) Connect the CN16 port on RSK board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (3) Connect the CN5 port on RSK board to a power source using a USB Type-C cable for board
        power supply.
    (4) Connect the Ethernet ports of the host PC to the ETH0, ETH1, and ETH2 connectors on RSK board
        using Ethernet cables.

6. Verifying Operations:
    The details of the operation flow are shown below.

    The following IP addresses are assigned to each port on the board side.
        ETH0 : 192.168.10.100
        ETH1 : 192.168.20.100
        ETH2 : 192.168.30.100
    Set the host PC Ethernet port connected to each board port to the same network as the
    corresponding board-side IP address (see Note 2).

    1.  Start the debugging and sample program as hal_entry().

    2.  Confirm that the startup information appears on the terminal software.

    3.  From the command prompt of the host PC, execute the following commands.
        ping 192.168.10.100
        ping 192.168.20.100
        ping 192.168.30.100

    4.  Confirm that each board-side Ethernet port returns a ping response.

    -   EWARM environment

    1.  Connect IAR I-jet to the J20 (JTAG) connector on RSK board and start EWARM.

    2.  Select [File]-[Open Workspace] from the EWARM menu,
        and open "ethernet_qspi_boot_rzn2l_rsk_ep.eww" in the project folder.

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

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  The host PC must have three Ethernet interfaces configured with static IPs on the same subnet as the board:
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

3.  ETH1 and ETH2 are already enabled in this sample program. When creating a new project, only
    ETH0 is enabled by default. Add ETH1 and ETH2 as follows.
    (1) In the FSP Smart Configurator, select the PHY to add, and then select
        [New] -> [Ethernet Driver on r_ether_phy].
    (2) On the PHY [Properties] tab, set "PHY-LSI Address" as follows.
        ETH0 : 0
        ETH1 : 1
        ETH2 : 2
    (3) Click [Generate Project Content].
    (4) Rebuild the project.

4.  The management tag function of ETHSW is already enabled in this sample program. When creating
    a new project, enable it as follows.
    (1) Select ETHSW in the FSP Smart Configurator.
    (2) On the ETHSW [Properties] tab, set "Management port specific tag" to "Enabled".

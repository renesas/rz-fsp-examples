/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After debug connection to RSK board, this sample program is starts with RTOS resource generate and startup.
    Starts the TCP/IP stack. When communication is available, the UCP/TCP echo server task is started. It also
    responds to ping.

    LED blinking : `src/blinky_thread_entry.c`
      - Start LED blinking.

    Network Initialization : `src/net_thread_entry.c`
      - Start FreeRTOS+TCP with own IP address settings.
         : DHCP client is disabled.Fixed IP address(Default=192.168.0.100).
         : Own IP address definition: `ucIPAddress`

    UDP echo Server: `src/udp_echo_server_thread_entry.c`
      - Send UDP packet to the Device(Destination is Devcice IP address & Port No.10000) will result in an echo
        response.

    TCP echo Server: `src/tcp_echo_server_thread_entry.c`
      - Send TCP packet to the Device(Destination is Devcice IP address & Port No.10000) will result in an echo
        response.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    - Target board
      : Renesas Starter Kit+ for RZ/N2L

    - Target Core
      : Cortex-R52 CPU0

    - Boot mode
      : RAM execution

    - Miscellaneous
      : USB Micro-B cable (for J-Link OB)
      : USB Mini-B cable (for serial communication)
      : IAR I-jet (for debugging in IAR EWARM)
      : USB Type-C cable supporting 5VDC (for power supply)
      : AC adapter for USB supporting 5VDC

4. Hardware Configurations:
    *External flash memory must be blank to start this sample program (RAM execution).
     NOR flash memory on this board is blank, so set the operating mode switch for 16-bit bus boot mode (NOR flash).
      - SW4.1 : ON
      - SW4.2 : OFF
      - SW4.3 : ON

    *To use LED, set SW to:
      - SW4.6 : OFF
      - SW4.7 : ON

      - SW8.1 : OFF
      - SW8.2 : ON
      - SW8.3 : OFF

      - SW11.1 : ON
      - SW11.2 : OFF
      - SW11.3 : OFF

    *When using Ethernet
      - CN17 : 2-3 short
      - CN20 : 1-2 short
      - CN21 : 1-2 short
      - CN22 : 1-2 short

    *Jumper Setting
      - J9 : Jumper 1-2 short (When using IAR I-jet, EWARM environment)
             Jumper 1-2 open  (When using J-Link OB, e²studio environment)

5. Hardware Connections:
    (1) Connect IAR I-jet to the J20 (JTAG) connector on RSK board and to the PC for debugging
        (EWARM environment).
    (2) Connect the J10 port on RSK board to the PC using USB Micro-B cable for debugging with J-Link OB
        (e²studio environment).
    (3) Connect the CN16 port on RSK board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (4) Connect the CN5 port on RSK board to a power source using a USB Type-C cable for board
        power supply.
    (5) Connect the PC to the RZ/N2L ethernet connector(ETH0 CN14 or ETH1 CN13, ETH2 CN7) with a LAN cable.

6. Verifying Operations:
    The details of the operation flow are shown as below.

    1. main()
       Generates resources for task initialization, creates tasks, and starts RTOS (scheduler).

    2. blinky_thread_entry()
       Start LED blinking task.

    3. net_thread_entry()
       Network Initialization.
       Startup FreeRTOS+TCP stack.
       Default IP address is defined.

    4. udp_echo_server_thread_entry()
       Start UDP echo Server.

    5. tcp_echo_server_thread_entry()
       Start TCP echo Server.

    0. Connect the PC to the RZ/N2L ethernet connector(ETH0 CN14 or ETH1 CN13, ETH2 CN7) with a LAN cable.

    - EWARM environment

    1. Connect IAR I-jet to the J20 (JTAG) connector on RSK board and start EWARM.

    2. Select [File]-[Open Workspace] from the EWARM menu,
       and open "FreeRTOSplusTCP_rzn2l_rsk_ep.eww" in the project folder.

    3. Start the Smart Configurator from [Tools].
       - The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

         Menu Text           : "FSP Smart Configurator"
         Command             : "$RASC_EXE_PATH$"
         Argument            : "--compiler IAR configuration.xml"
         Initial Directory   : "$PROJ_DIR$"

       - Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4. Click "Generate Project Content" in the Smart Configurator to generate the code.

    5. Select [Project]-[Rebuild All] from the EWARM menu.

    6. Select [Project]-[Download and Debug] from the EWARM menu.

    7. Select [Debug]-[Go] from the EWARM menu to run the program.

    - e²studio environment

    1. Connect the J10 port (J-Link OB) on RSK board and start e²studio.

    2. Import the sample project.
       - Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
       - Check the "select root directory" and select FreeRTOSplusTCP_rzn2l_rsk_ep and push "Finish".

    3. Generate the code in the Smart Configurator.
       Click "Generate Project Content" under "configuration.xml".

    4. Select the "Build All" item from the "Project" menu to rebuild the project.

    5. While the board and J-Link OB are connected, in [Project Explorer] view,
       right click the node of the project to be debugged and select [Debug As]->[Renesas DBG Hardware Debugging] menu.

    6. Click "Switch" in the "Confirm Perspective Switch" window.
       The program will break at "system_init();"in startup_core.c .

    7. Press the "Resume" button.
       The program will break at "main();"in main.c .

    8. Press the "Resume" button again to execute the application program.

Note:
1. Set the configuration of Terminal Emulator (Tera Term) as follows:
   Port: is COM port provided by the RZ board.
   Speed: 115200 bps
   Data: 8 bit
   Parity: none
   Stop bits: 1 bit
   Flow control: none

2. (e²studio environment only)
   After building the project, the build completes normally, but there are times when warning
   markers such as "Cannot resolve symbol '****'" do not disappear.
   In that case, there is no problem in debugging as it is.
   If you want to remove the warning mark, after right-clicking "FreeRTOSplusTCP_rzn2l_rsk_ep"
   in Project Explorer, it can be deleted by "Index" > "Rebuild".

3. Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

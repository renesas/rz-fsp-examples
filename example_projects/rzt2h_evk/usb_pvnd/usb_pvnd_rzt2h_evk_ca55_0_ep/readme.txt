/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    For sample Descriptor, please refer to “r_usb_vendor_descriptor.c”.
    For the sample application, please refer to "r_usb_pvendor_example.c".
    Sample application uses the following Endpoints.
    Endpoint1: Bulk IN
    Endpoint2: Bulk OUT
    Endpoint6: Interrupt IN
    Endpoint7: Interrupt OUT
    This application operates by communicating with a Renesas Starter Kit+ Board or an Evaluation
    Board that has a HVND class application written on it.
    Please prepare a board with the HVND application and the PVND application written on it.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM A-Profile (AArch64 bare-metal): Version 13.2 rel1
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    - Target board
      : RZ/T2H Evaluation board

    - Target Core
      : Cortex-A55 Core0

    - Boot mode
      : RAM execution

    - Miscellaneous
      : USB Micro-B cable (for J-Link OB)
      : USB Mini-B cable
      : USB cable for board-to-board connection (Mini-B to the host board USB Host connector)
      : A second board running the USB HVND application as the USB host
      : IAR I-jet (for debugging in IAR EWARM)
      : USB Type-C cable supporting power delivery(PD) and 15V/3A DC (for power supply)
      : AC adapter for USB supporting 15V/3A

4. Hardware Configurations:
    - The operating mode of the RZ/T2H : xSPI1 boot mode (x1 boot serial flash)
      SW14.1 : ON
      SW14.2 : OFF
      SW14.3 : ON
      SW14.6 : OFF

    - CPU0 ATCM wait cycle = 1 wait cycle
      SW14.4 : OFF

    - Use UART data for USB-to-serial conversion
      SW4.5  : ON
      SW4.6  : OFF
      SW4.7  : ON
      SW4.8  : OFF

    - Use USB Function(CN79)
      SW 1.5  : ON
      SW 7.7  : OFF
      SW 7.8  : ON
      SW 7.9  : OFF
      SW 7.10 : ON

5. Hardware Connections:
    (1) Connect the CN14 port on evaluation board to the PC using USB Micro-B cable for debugging.
    (2) Connect the CN34 port on evaluation board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (3) Connect the CN46 port on evaluation board to a power source using a USB Type-C cable for board
        power supply.
    (4) Slide SW16 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.
    (5) Connect CN79 (USB Function, Mini-B) of this board to the USB Host connector of the board
        running the HVND application, with a USB cable:
        - RSK+ RZ/N2L : CN10 (USB Host, Type-A). No switch setting is needed for USB.
        - RZ/T2H Evaluation board : CN80 (USB Host, Type-A) with SW1.5 ON, SW7.9 OFF, SW7.10 ON.
        Start order: start this PVND board first, then start the HVND host board, and connect the
        cable last.

6. Verifying Operations:
    After you start debugging(See the previous section "Start Debugging"), connect the two boards.
    The host will send 512 bytes of character data by bulk transfer(Endpoint2) and 64 bytes of
    character data by interrupt transfer(Endpoint7).
    The PVND device returns the received character data(Endpoint1 & Endpoint6) to the HOST with each
    transfer method.
    HOST sends the data returned from the PVND device again.
    The application repeats this behavior.

    - EWARM environment

    1. Connect ICE and start EWARM.

    2. Open the sample project "usb_pvnd_rzt2h_evk_ca55_0_ep.eww".

    3. Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    4. While the board and I-jet are connected, click on the "Download and debug" button in the
       "Project" toolbar.
       The program will break at the first code in "system_init".(For [FreeRTOS],it is "main")

    5. Press the "Go" button again to execute the program.
       Initial settings of cores and registers in SSLB and the sample application program will be
       run.

    - e²studio environment

    1. Connect ICE and start e²studio.

    2. Import the sample project.

       - Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio
         toolbar.
       - Check the "select root directory" and select usb_pvnd_rzt2h_evk_ca55_0_ep and push
         "Finish".

    3. Select the "Build All" item from the "Project" menu to rebuild the project.

    4. While the board and J-LINK are connected, in [Project Explorer] view,
       right click the node of the project to be debugged and select
       [Debug As]->[Renesas DBG Hardware Debugging] menu.

    5. Press the "Resume" button.
       The program will break at "hal_entry();"in main.c .

    6. Press the "Resume" button again to execute the application program.

Note:
1. Set the configuration of Terminal Emulator (Tera Term) as follows:
   Port: is COM port provided by the RZ board.
   Speed: 115200 bps
   Data: 8 bit
   Parity: none
   Stop bits: 1 bit
   Flow control: none

2. Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

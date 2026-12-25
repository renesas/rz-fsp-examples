/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    For sample Descriptor, please refer to "r_usb_vendor_descriptor.c".
    For the sample application, please refer to "r_usb_pvendor_example.c".
    Sample application uses the following Endpoints.
    Endpoint1: Bulk IN
    Endpoint2: Bulk OUT
    Endpoint6: Interrupt IN
    Endpoint7: Interrupt OUT

    This application operates by communicating with a RSK Board or an EVB 
    that has a HVND class application written on it.
    Please prepare a board with the HVND application and the PVND application written on it.

    The PVND device must be free-run before running the HVND device.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM A-Profile (AArch64 bare-metal): Version 13.2 rel1
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    -   Target board
        : RZ/T2H Evaluation board

    -   Target Core
        : Cortex-A55 Core0

    -   Boot mode
        : RAM execution

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication)
        : IAR I-jet (for debugging in IAR EWARM)
        : USB Type-C cable supporting power delivery(PD) and 15V/3A DC (for power supply)
        : AC adapter for USB supporting 15V/3A
        : USB Mini-B cable (for connection to the peer board)
        : RZ/T2H Evaluation board (Peer Board)

4. Hardware Configurations:
    -   The operating mode of the RZ/T2H : xSPI1 boot mode (x1 boot serial flash)
        SW14.1  : ON
        SW14.2  : OFF
        SW14.3  : ON
        SW14.6  : OFF

    -   CPU0 ATCM wait cycle = 1 wait cycle
        SW14.4  : OFF

    -   Use UART data for USB-to-serial conversion
        SW4.5   : ON
        SW4.6   : OFF
        SW4.7   : ON
        SW4.8   : OFF

    -   Use USB Function(CN79)
        SW 1.5  : ON
        SW 7.7  : OFF
        SW 7.8  : ON
        SW 7.9  : OFF
        SW 7.10 : ON

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN34 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Connect CN80 (USB Type-A) for USB Host on the HVND Class board 
        to CN79 (USB Mini-B) for USB Function on the PVND Class board.
        USB     :   HVND side   -   PVND side
        --------------------------------------------
                    CN80(Host)  -   CN79(Function)

6. Verifying Operations:
    The host will send 512 bytes of character data by bulk transfer(Endpoint2) 
    and 64 bytes of character data by interrupt transfer(Endpoint7).

    The PVND device returns the received character data(Endpoint1 & Endpoint6) 
    to the HOST with each transfer method.

    HOST sends the data returned from the PVND device again.

    The application repeats this behavior.

    -   EWARM environment

    1.  Connect ICE and start EWARM.

    2.  Open the sample project "usb_pvnd_with_freertos_rzt2h_evk_ca55_0_ep.eww".

    3.  Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Generate the code in the Smart Configurator.

    5.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    6.  While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.

    7.  Press the "Go" button again to execute the program.

    -   e²studio environment

    1.  Connect ICE and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select usb_pvnd_with_freertos_rzt2h_evk_ca55_0_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Right click the node of the project and select [Build Project] to build the project.

    5.  While the board and J-LINK are connected, in [Project Explorer] view,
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

2.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

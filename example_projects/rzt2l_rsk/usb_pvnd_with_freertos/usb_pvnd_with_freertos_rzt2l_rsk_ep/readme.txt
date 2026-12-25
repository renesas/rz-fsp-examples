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

    This application operates by communicating with an RSK or EVB that has a HVND class application written on it.
    Please prepare a board with the HVND application and the PVND application written on it.

    The PVND device must be free-run before running the HVND device.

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
        : USB Mini-B cable (for connection to the peer board)
        : Renesas Starter Kit+ for RZ/T2L (Peer Board)

4. Hardware Configurations:
    -   SW4 settings must be below to start this sample program.
        SW4.1   : ON
        SW4.2   : ON
        SW4.3   : OFF

    -   ATCM wait cycle = 1 wait cycle
        SW4.4   : OFF

    -   This sample program uses Serial USB. Therefore, the following settings are required.
        SW4.7   : OFF
        CN32    : 1-2 short
        CN34    : 1-2 short
        CN35    : 1-2 short

    -   Use USB Function(CN11)
        SW8.1   : OFF
        SW8.2   : OFF
        SW8.3   : OFF

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Connect CN10 (USB Type-A) for USB Host on the HVND Class board 
        to CN11 (USB Mini-B) for USB Function on the PVND Class board.
        USB     :   HVND side   -   PVND side
        --------------------------------------------
                    CN10(Host)  -   CN11(Function)

6. Verifying Operations:
    The host will send 512 bytes of character data by bulk transfer(Endpoint2) 
    and 64 bytes of character data by interrupt transfer(Endpoint7).

    The PVND device returns the received character data(Endpoint1 & Endpoint6) 
    to the HOST with each transfer method.

    HOST sends the data returned from the PVND device again.

    The application repeats this behavior.

    -   EWARM environment

    1.  Connect I-Jet to J20 on the board to host PC and start EWARM.

    2.  Open the sample project "usb_pvnd_with_freertos_rzt2l_rsk_ep.eww".

    3.  Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Generate the code in the Smart Configurator.

    5.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    6.  While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.

    7.  Press the "Go" button again to execute the program.

    -   e2studio environment

    1.  Connect J-Link OB (J10) on board to the host PC and start e2studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e2studio toolbar.
        -   Check the "select root directory" and select usb_pvnd_with_freertos_rzt2l_rsk_ep and push "Finish".

    3.  Select the "Build All" item from the "Project" menu to rebuild the project.

    4.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    5.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();" in startup_core.c .

    6.  Press the "Resume" button.
        The program will break at "main();" in main.c .

    7.  Press the "Resume" button again to execute the application program.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  If you are using a prototype board, the SW4 specifications will be different. Refer to [Usage note].

3.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

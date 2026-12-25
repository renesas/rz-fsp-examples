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

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    -   Target board
        : RZ/N2H Evaluation board

    -   Target Core
        : Cortex-R52 CPU0

    -   Boot mode
        : RAM execution

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable
        : USB Type-C cable supporting power delivery(PD) and 15V/3A DC (for power supply)
        : AC adapter for USB supporting 15V/3A

4. Hardware Configurations:
    -   The operating mode of the RZ/N2H
        DSW3.1  : ON
        DSW3.2  : OFF
        DSW3.3  : ON

    -   CPU0 ATCM wait cycle = 1 wait cycle
        DSW3.4  : OFF

    -   Reception of UART data for USB-to-serial conversion
        DSW5.8  : OFF

        DSW9.5  : ON
        DSW9.6  : OFF

    -   Transmission of UART data for USB-to-serial conversion
        DSW9.7  : ON
        DSW9.8  : OFF

    -   Use USB Function(CN8)
        DSW2.5  : ON

        DSW5.8  : OFF

        DSW14.1 : ON
        DSW14.2 : OFF
        DSW14.3 : ON
        DSW14.4 : OFF
        DSW14.5 : ON
        DSW14.6 : OFF

5. Hardware Connections:
    (1) Connect the CN13 port on evaluation board to a 15V3A power source using a USB Type-C cable for board power supply.
    (2) Connect the CN26 port on evaluation board to the PC using micro-USB cable for debugging.
    (3) Connect the CN27 port on evaluation board to the PC using Mini-USB cable for serial terminal communication.
    (4) Slide the power switch SW1 "POWER_SW" to the ON side to turn on the power supply.
    (5) Connect the two RZ boards with a USB cable.
        +----------+-------------------+-------------------+
        | Connector|   HVND board      |    PVND board     |
        +----------+-------------------+-------------------+
        |   USB    |    CN7 (Host)  <--|--> CN8 (Function) |
        +----------+-------------------+-------------------+

6. Verifying Operations:
    1.  The host will send 512 bytes of character data by bulk transfer(Endpoint2)
        and 64 bytes of character data by interrupt transfer(Endpoint7).

    2.  The PVND device returns the received character data(Endpoint1 & Endpoint6)
        to the HOST with each transfer method.

    3.  HOST sends the data returned from the PVND device again.

    After that, the application repeats steps 2 and 3.

    -   EWARM environment

    1.  Connect J-Link OB (CN26 USB Micro-B cable) to the PC and start EWARM.

    2.  Open the sample project "usb_pvnd_with_freertos_rzn2h_evk_cr52_0_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

            Menu Text           : "FSP Smart Configurator"
            Command             : "$RASC_EXE_PATH$"
            Argument            : "--compiler IAR configuration.xml"
            Initial Directory   : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Generate the code in the Smart Configurator.

    5.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    6.  While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.
        The program will break at the first code in "main".

    7.  Press the "Go" button again to execute the program.
        Initial settings of cores and registers in SSLB and the sample application program will be run.

    -   e²studio environment

    1.  Connect J-Link OB (CN26 USB Micro-B cable) to the PC and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select usb_pvnd_with_freertos_rzn2h_evk_cr52_0_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-LINK are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6.  Press the "Resume" button.
        The program will break at "hal_entry();"in main.c .

    7.  Press the "Resume" button again to execute the application program.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  The PVND device must be free-run before running the HVND device.

3.  After building the project, the build completes normally,
    but there are times when warning markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "usb_pvnd_with_freertos_rzn2h_evk_cr52_0_ep"
    in Project Explorer, it can be deleted by "Index" > "Rebuild".

4.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

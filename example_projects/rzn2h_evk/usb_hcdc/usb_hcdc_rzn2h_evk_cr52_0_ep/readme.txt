/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This example project demonstrates the USB HCDC (Host Communications Device Class) function of the target board.
    After a debug connection to the board is established,
    the example program establishes a USB connection and goes into a connection standby state with the PCDC device.
    This example project runs on the host-side board and requires a counterpart board operating as a PCDC device.
    The counterpart board must run the USB PCDC example project.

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
        : USB Mini-B cable (for serial communication)
        : IAR I-jet (for debugging in IAR EWARM)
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

    -   Use USB Host(CN7)
        DSW2.5  : ON

        DSW5.8  : OFF

        DSW14.1 : ON
        DSW14.2 : OFF
        DSW14.3 : ON
        DSW14.4 : OFF
        DSW14.5 : ON
        DSW14.6 : OFF

        DSW16.3 : OFF
        DSW16.4 : ON

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN27 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Connect the two boards with a USB connector.
        USB   : HCDC side  - PCDC side
        ------------------------------------
                CN7 (Host) - CN8 (Function)

6. Verifying Operations:
    1.  After debugging the connection to Evaluation board,
        this sample program establishes a USB connection and goes into a connection standby state with the PCDC device.
        Connect to the PCDC Device Evaluation Board running the PCDC sample program.

    2.  The HCDC device sends 512 bytes data to the PCDC device.

    3.  The PCDC device returns the received character data to the HCDC device.

    4.  HCDC device sends the data returned from the PCDC device again.

    After that, the application repeats steps 3 and 4.

    -   EWARM environment

    1.  Connect ICE and start EWARM.

    2.  Open the sample project "usb_hcdc_rzn2h_evk_cr52_0_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text           : "FSP Smart Configurator"
        Command             : "$RASC_EXE_PATH$"
        Argument            : "--compiler IAR configuration.xml"
        Initial Directory   : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rase.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Generate the code in the Smart Configurator.

    5.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    6.  While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.
        The program will break at the first code in "main".

    7.  Press the "Go" button again to execute the program.
        Initial settings of cores and registers in SSLB and the sample application program will be run.

    -   e²studio environment

    1.  Connect ICE and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select usb_hcdc_rzn2h_evk_cr52_0_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-LINK are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas DBG Hardware Debugging] menu.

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

2.  The PCDC device must be free-run before running the HCDC device.

3.  (e²studio environment only)
    After building the project, the build completes normally, but there are times when warning markers such as "Cannot
    resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "usb_hcdc_rzn2h_evk_cr52_0_ep" in Project Explorer, it
    can be deleted by "Index" > "Rebuild".

4.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

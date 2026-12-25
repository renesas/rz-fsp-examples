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
    GCC ARM A-Profile (AArch64 bare-metal): Version 13.2 rel1
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    -   Target board
        : RZ/N2H Evaluation board

    -   Target Core
        : Cortex-A55 Core0

    -   Boot mode
        : RAM execution

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication)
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
        DSW9.1  : ON
        DSW9.2  : OFF

    -   Transmission of UART data for USB-to-serial conversion
        DSW9.3  : ON
        DSW9.4  : OFF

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
    (1) Connect the CN13 port on evaluation board to a 15V3A power source using a USB Type-C cable for board power supply.
    (2) Connect the CN26 port on evaluation board to the PC using micro-USB cable for debugging.
    (3) Connect the CN27 port on evaluation board to the PC using Mini-USB cable for serial terminal communication.
    (4) Slide the power switch SW1 "POWER_SW" to the ON side to turn on the power supply.
    (5) Connect the two RZ boards with a USB cable.
        +----------+-------------------+-------------------+
        | Connector|   HCDC board      |    PCDC board     |
        +----------+-------------------+-------------------+
        |   USB    |    CN7 (Host)  <--|--> CN8 (Function) |
        +----------+-------------------+-------------------+

6. Verifying Operations:
    1.  After debugging the connection to Evaluation board,
        this sample program establishes a USB connection and goes into a connection standby state with the PCDC device.
        Connect to the PCDC Device Evaluation Board running the PCDC sample program.

    2.  The HCDC device sends 512 bytes data to the PCDC device.

    3.  The PCDC device returns the received character data to the HCDC device.

    4.  HCDC device sends the data returned from the PCDC device again.

    After that, the application repeats steps 3 and 4.

    -   EWARM environment

    1.  Connect J-Link OB (CN26 USB Micro-B cable) to the PC and start EWARM.

    2.  Select [File]-[Open Workspace] from the EWARM menu,
        and open "usb_hcdc_rzn2h_evk_ca55_0_ep.eww" in the project folder.

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text          : "FSP Smart Configurator"
        Command            : "$RASC_EXE_PATH$"
        Argument           : "--compiler IAR configuration.xml"
        Initial Directory  : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Select [Project]-[Rebuild All] from the EWARM menu.

    5.  Select [Project]-[Download and Debug] from the EWARM menu.

    6.  Select [Debug]-[Go] from the EWARM menu to run the program.

    -   e²studio environment

    1.  Connect J-Link OB (CN26 USB Micro-B cable) to the PC and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select usb_hcdc_rzn2h_evk_ca55_0_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Right click the "usb_hcdc_rzn2h_evk_ca55_0_ep" node and select [Build Project] to build the project.

    5.  Right click the "usb_hcdc_rzn2h_evk_ca55_0_ep" node in the [Project Explorer] view
        and select the [Debug As] → [Renesas GDB Hardware Debugging] menu.

    6.  Click "Yes" in the "Proceed with launch?" window.

    7.  Click "Switch" in the "Confirm Perspective Switch" window.

    8.  The program will break at "system_init();"in startup_core.c of "usb_hcdc_rzn2h_evk_ca55_0_ep".
        Press the "Resume" button.

    9.  The program will break at "hal_entry();"in main.c of "usb_hcdc_rzn2h_evk_ca55_0_ep".
        Press the "Resume" button.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  The PCDC device must be free-run before running the HCDC device.

3.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

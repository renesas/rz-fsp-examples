/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After debug connection to Evaluation board, this sample program initializes the SCI0 and USB.
    If you connect a Keyboard or Mouse device to Evaluation board(CN7),
    the HHID application receives the Key code or Mouse data from the HID device and outputs the data on the terminal.

    Set the serial port as follows.
        Port            :   When connected to a PC via a USB serial port, you will see two COM ports.
                            Connect to the smaller numbered COM port of the two ports.
                            If no characters are output to the terminal when the program is running,
                            try connecting the other COM.
        Baud rate       : 115200
        Data            : 8bit
        Parity          : None
        Stop            : 1bit
        Flow control    : none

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
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN27 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   USB connection between the board(CN7) and the mouse device

6. Verifying Operations:
    The details of the operation flow are shown below.

    1.  Start the debugging and sample program as hal_entry().

    2.  R_SCI_UART_Open() initializes SCI0 as UART settings.

    3.  R_USB_Open() initializes the USB settings.

    4.  R_USB_EventGet() is executed and gets the USB event.

    5.  Program processing changes at USB events.
        Case : USB_STATUS_CONFIGURED
            1.  R_USB_HHID_TypeGet() is executed and gets HID protocol.(USB Mouse/USB Keyboard/Other Type.)
            2.  R_USB_HHID_MaxPacketSizeGet() is executed and gets max packet size for the connected HID device.
            3.  set_protocol() is executed and send the HID request (SetProtocol) to HID device.

        Case : USB_STATUS_READ_COMPLETE
            1.  R_USB_Read() is executed and receives the Key code or Mouse data from the HID device.
            2.  output_log() is executed and outputs the data on the terminal.

        Case : USB_STATUS_REQUEST_COMPLETE
            1.  If the USB event setup request type is USB_HID_SET_PROTOCOL,
                R_USB_Read() is executed and receives  data from the HID device.
            2.  output_log() is executed and outputs the data on the terminal.

    After that, repeat steps 4 and 5.

    Note. For more information about the data received from HID devices, please refer to the following USB convention
    documents.

    * HID Usage Tables FOR Universal Serial Bus (USB) Version 1.4
        PDF Name    :   hut1_4.pdf
        URL         :   https://www.usb.org/document-library/hid-usage-tables-14
        Reference   :   Page.89 "10 Keyboard/Keypad Page"
                        (Contains a Key code table)

    * Universal Serial Bus (USB) Device Class Definition for Human Interface Devices (HID) Version 1.11
        PDF Name    :   hid1_11.pdf
        URL         :   https://usb.org/document-library/device-class-definition-hid-111
        Reference   :   Page.59 "B.1 Protocol 1 (Keyboard)"
                        Page.61 "B.2 Protocol 2 (Mouse)"
                        (Contains a description of the HID data register)

    -   EWARM environment

    1.  Connect ICE and start EWARM.

    2.  Select [File]-[Open Workspace] from the EWARM menu,
        and open "usb_hhid_rzn2h_evk_ca55_0_ep.eww" in the project folder.

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text           : "FSP Smart Configurator"
        Command             : "$RASC_EXE_PATH$"
        Argument            : "--compiler IAR configuration.xml"
        Initial Directory   : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rase.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Select [Project]-[Rebuild All] from the EWARM menu.

    5.  Select [Project]-[Download and Debug] from the EWARM menu.

    6.  Select [Debug]-[Go] from the EWARM menu to run the program.

    -   e²studio environment

    1.  Connect ICE and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select usb_hhid_rzn2h_evk_ca55_0_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Right click the "usb_hhid_rzn2h_evk_ca55_0_ep" node and select [Build Project] to build the project.

    5.  Right click the "usb_hhid_rzn2h_evk_ca55_0_ep" node in the [Project Explorer] view
        and select the [Debug As] → [Renesas GDB Hardware Debugging] menu.

    6.  Click "Yes" in the "Proceed with launch?" window.

    7.  Click "Switch" in the "Confirm Perspective Switch" window.

    8.  The program will break at "system_init();"in startup_core.c of "usb_hhid_rzn2h_evk_ca55_0_ep".
        Press the "Resume" button.

    9.  The program will break at "hal_entry();"in main.c of "usb_hhid_rzn2h_evk_ca55_0_ep".
        Press the "Resume" button.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

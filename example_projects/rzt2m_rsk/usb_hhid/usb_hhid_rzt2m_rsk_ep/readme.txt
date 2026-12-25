/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    [IAR project]
    After debug connection to the RSK board, this sample program initializes the SCI0 and USB.
    If you connect a Keyboard or Mouse device to RSK board(CN10),
    the HHID application receives the Key code or Mouse data from the HID device and outputs the data on the terminal.

    [e² studio project]
    This example project demonstrates basic functionalities of USB HHID driver on Renesas RZ
    MPUs based on Renesas FSP. USB HHID driver configures keyboard as a hhid device. on pressing key from
    the keyboard, received keycode is decoded and displayed on the Jlink RTTViewer.
    Error and info messages will be printed on JlinkRTTViewer.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    SEGGER J-Link RTT Viewer: Version 9.70 (e² studio project)
    Terminal Console Application: Tera Term or a similar application (IAR project)

3. Hardware Requirements:
    -   Target board
        : Renesas Starter Kit+ for RZ/T2M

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
        : USB mouse
        : USB keyboard (for the e² studio project)

4. Hardware Configurations:
    -   External flash memory must be blank to start this sample program (RAM execution).
        NOR flash memory on this board is blank, so set the operating mode switch for 16-bit bus boot mode (NOR flash).
        SW4.1 : ON
        SW4.2 : OFF
        SW4.3 : ON
        SW4.4 : ON

    -   This sample program runs on TCM and CPU frequency is set to 800MHz in the start up process.
        Therefore, the following settings (MDW = 1) are required.
        SW4.5 : OFF

    -   Jumper Setting
        J9    : Jumper 1-2 short (When using I-jet)
              : Jumper 1-2 open (When using J-Link OB)

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   USB connection between the board (CN10) and the USB mouse.
    -   e² studio project only
        Connect a USB keyboard to CN10.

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
                R_USB_Read() is executed and receives data from the HID device.
            2.  output_log() is executed and outputs the data on the terminal.

    After that, repeat steps 4 and 5.

    Note.   For more information about the data received from HID devices,
            please refer to the following USB convention documents.

    *   HID Usage Tables FOR Universal Serial Bus (USB) Version 1.4
        PDF Name   : hut1_4.pdf
        URL        : https://www.usb.org/document-library/hid-usage-tables-14
        Reference  : Page.89 "10 Keyboard/Keypad Page"
                     (Contains a Key code table)

    *   Universal Serial Bus (USB) Device Class Definition for Human Interface Devices (HID) Version 1.11
        PDF Name   : hid1_11.pdf
        URL        : https://usb.org/document-library/device-class-definition-hid-111
        Reference  : Page.59 "B.1 Protocol 1 (Keyboard)"
                     Page.61 "B.2 Protocol 2 (Mouse)"
                     (Contains a description of the HID data register)

    -   EWARM environment

    1.  Connect the debugger (I-jet) and start EWARM.

    2.  Open the sample project "usb_hhid_rzt2m_rsk_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text          : "FSP Smart Configurator"
        Command            : "$RASC_EXE_PATH$"
        Argument           : "--compiler IAR configuration.xml"
        Initial Directory  : "$PROJ_DIR$"

    4.  Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    5.  Generate the code in the Smart Configurator.

    6.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    7.  While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.

    8.  Press the "Go" button again to execute the program.

    -   e² studio environment

    1.  Connect the debugger (J-Link OB) and start e² studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e² studio toolbar.
        -   Check the "select root directory" and select usb_hhid_rzt2m_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();"in startup_core.c .

    7.  Press the "Resume" button.
        The program will break at "main();"in main.c .

    8.  Press the "Resume" button again to execute the application program.

    The e² studio project uses the SEGGER J-Link RTT Viewer as its console. Open the RTT Viewer while the program
    is running, then follow the messages and the menu of the program.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows (IAR project):
    Port            : is COM port provided by the RZ board.
    Speed           : 115200 bps
    Data            : 8 bit
    Parity          : none
    Stop bits       : 1 bit
    Flow control    : none

2.  (e² studio environment only)
    After building the project, the build completes normally,
    but there are times when warning markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "usb_hhid_rzt2m_rsk_ep" in Project Explorer,
    it can be deleted by "Index" > "Rebuild".

3.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

4.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

5.  (e² studio project only)
    SEGGER RTT block address may be needed to download and observe EP operation using a hex file with RTT Viewer.
    RTT block address for the hex file committed in the repository is as follows:
        e2studio: 0x3018FAE0
    If an EP is modified, compiled, and downloaded, please find the block address (for the variable in RAM called
    _SEGGER_RTT) in the .map file generated in the build configuration folder (Debug/Release).

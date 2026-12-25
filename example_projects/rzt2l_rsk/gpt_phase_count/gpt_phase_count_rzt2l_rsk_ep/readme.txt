/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This sample program demonstrates the use of the General Purpose PWM Timer (GPT) in phase counting mode 1 on the 
    RZ/T2L microcontroller. It counts pulses from a two-phase encoder (A phase, B phase) and provides RTT Viewer-based 
    commands to get, set, and reset the count value. 

    On user input via RTT Viewer:
        "g": Retrieves the current count value from the GPT counter.
        "s": Allows the user to set a specific count value. After entering "s", the user inputs the desired value.
        "r": Resets the GPT counter value to zero.
    Any API/event failure message is also displayed.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    SEGGER J-Link RTT Viewer: Version 9.70 (for e2studio)
    Terminal Console Application: Tera Term or a similar application (for IAR)

3. Hardware Requirements:
    RZ supported boards: RZ/T2L-RSK.
    1 x RZ board.
    1 x USB Type-C cable.
    1 x IAR I-jet (for debugging in IAR EWARM).
    1 x USB Type-A to Mini-B cable (for serial communication in EWARM).
    1 x USB Type-A to micro USB cable.
    1 x MB057GA140 Encoder (Motor).

4. Hardware Configurations:
    -   SW4 settings must be below to start this sample program.
        SW4.1   : ON
        SW4.2   : ON
        SW4.3   : OFF

    -   ATCM wait cycle = 1 wait cycle
        SW4.4   : OFF

    -   This sample program uses the UART data transmission/reception function on SCI0.
        Therefore, the following settings are required.
        SW4.7   : OFF
        CN32    : 1-2 Short
        CN34    : 1-2 Short
        CN35    : 1-2 Short

        For IAR:
        -   Use GPT(J22,J26)
            SW7.4   : ON
            SW7.5   : OFF
            SW7.6   : OFF
            SW7.7   : ON
            SW7.8   : OFF
            SW7.9   : OFF
            SW7.10  : OFF

        for e2studio:
        - *Destination Selection JA2-A-14:
                SW7-9: ON, 
                SW7-7: OFF, 
                SW7-8: OFF,
                SW7-10: OFF

        - *Destination Selection JA2-A-13:
                SW7-5: ON, 
                SW7-4: OFF,
                SW7-6: OFF
    -   Switch Setting
        SW8.8   : OFF

    -   Jumper Setting
        CN34    : Jumper 1-2 short
        CN35    : Jumper 1-2 short
        J9      : Jumper 1-2 short (When using JTAG)
                : Jumper 1-2 open (When using J-Link OB)

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Connect Two-phase encoder Phase A/B signal with GPT
        e2studio:
        |  JA2-A header 26 way  |        MB057GA140        |
        |-----------------------|--------------------------|
        |    JA2-A-13      <----|---->     Phase A         |
        |    JA2-A-14      <----|---->     Phase B         |
        |-----------------------|--------------------------|
        IAR:
        |  RZ/T2L-RSK                |        MB057GA140        |
        |----------------------------|--------------------------|
        | J22-1 (MIK_PWM/P17_6) <----|---->     Phase A         |
        | J26-7 (IRQ10/P18_1)   <----|---->     Phase B         |
        |----------------------------|--------------------------|
6. Verifying Operations:
    1.  Start terminal communication on the PC and connect to the serial port corresponding 
        to the RSK board's CN16 USB connection.

    2.  Run the sample program. Confirm that the program menu appears in the terminal window.

    3.  Enter g and press Enter. Confirm that the current encoder count is displayed.

    4.  Enter s and press Enter, then enter a hexadecimal count value. 
        Confirm that the counter is set to the entered value.

    5.  Enter r and press Enter. Confirm that the encoder count is reset to 0.

    Note: Enter commands in lowercase.

    -   EWARM environment

    1.  Connect I-Jet to J20 on the board to host PC and start EWARM.

    2.  Open the sample project "gpt_phase_count_rzt2l_rsk_ep.eww".

    3.  Start the Smart Configurator from "Tools". Generate the code in the Smart Configurator.
        The Smart Configurator must be registered in advance under "Tools" > "Configure Tools".
        -   In "Tools" -> "Configure Tools", enter the following and select "New".
            Menu Text         : "FSP Smart Configurator"
            Command           : Describe the absolute path of your rasc.exe installation.
            Argument          : "--compiler IAR configuration.xml"
            Initial Dirrectory: "$PROJ_DIR$"

    4.  Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    5.  Generate the code in the Smart Configurator.

    6.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    7.  While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.

    8.  Press the "Go" button again to execute the program.

    -   e2studio environment

    1.  Connect ICE and start e2studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e2studio toolbar.
        -   Check the "select root directory" and select gpt_phase_count_rzt2l_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();" in startup_core.c .

    7.  Press the "Resume" button.
        The program will break at "main();" in main.c .

    8.  Press the "Resume" button again to execute the application program.

Note:
1. (e²studio environment only)
   Segger RTT block address may be needed to download and observe EP operation using a hex file with RTT-Viewer.
   RTT Block address for hex file committed in repository are as follows:
   a. e2studio: 0x30080000

2. (e²studio environment only)
   If an EP is modified, compiled, and downloaded please find the block address (for the variable in RAM called _SEGGER_RTT) 
   in .map file generated in the build configuration folder (Debug/Release).

3.  (EWARM environment only)
    Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

4.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

5.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

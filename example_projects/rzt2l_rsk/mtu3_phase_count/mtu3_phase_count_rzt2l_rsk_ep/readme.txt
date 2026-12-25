/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After debug connection to RSK board, this sample program counts the number of pulses 
    of a two-phase encoder (A phase, B phase) using the phase counting mode (phase counting mode 1) 
    of the Multi-Function Timer Pulse Unit 3 (MTU3).

    The software communicates with terminal software on the host PC through the serial communication interface (SCI). 
    A command from the terminal gets the count value, sets the count value, or resets the count value to 0.

    The sample program menu has three items. Enter commands in lower case only.

    [1] Count Get (g)
        When you enter the "g" command, the count value is obtained.

    [2] Count Set (s)
        After entering the "s" command, enter "value" to set the count value.
        If you enter 5 or more characters for the data, 
        the 4th character for the data counted from the beginning will be used for writing.
        e.g. For "Data: 12345", the data is "1234".

    [3] Count Reset (r)
        When you enter the "r" command, the count value is reset to 0.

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
        : Motor MB057GA003
        : Encoder MB057GA140
        : RS-485 board (conversion board)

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

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   MTU3 two-phase encoder input pins (JA2-A)
        JA2-A-25 : MTCLKA (P13_5)
        JA2-A-26 : MTCLKB (P13_6)
    -   Connect the encoder (MB057GA140) through the RS-485 conversion board to JA2-A.

6. Verifying Operations:
    The details of the operation flow are shown below.

    1.  Run the application program. initialize() opens the SCI UART with R_SCI_UART_Open() and
        opens MTU3 with R_MTU3_Open().

    2.  R_MTU3_Start() starts the MTU3 phase count.

    3.  The sample program menu is displayed and the program waits for a command. 
        Enter commands in lower case only.

    4.  When "g" is entered, R_MTU3_StatusGet() reads the MTU3 counter value and printf() prints it. 
        The program returns to the menu.

    5.  When "s" is entered, gets() reads the value and input_data_check() checks the format.
        If the format is wrong, the program waits for the value again.
        If the format is correct, R_MTU3_Stop(), R_MTU3_CounterSet(), and R_MTU3_Start() set the counter, 
        then printf() prints the value. The program then waits for another value.

    6.  When "r" is entered, R_MTU3_Reset() clears the MTU3 counter value. The program returns to the menu.

    -   EWARM environment

    1.  Connect I-Jet to J20 on the board to host PC and start EWARM.

    2.  Open the sample project "mtu3_phase_count_rzt2l_rsk_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

            Menu Text           : "FSP Smart Configurator"
            Command             : "$RASC_EXE_PATH$"
            Argument            : "--compiler IAR configuration.xml"
            Initial Directory   : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Generate the code in the Smart Configurator.

    5.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    6.  Press the "RESET" switch on the RSK board.

    7.  While the board and I-jet are connected, select [Project] - [Download and Debug].

    8.  Select [Debug] - [Go] to execute the application program.

    -   e²studio environment

    1.  Connect J-Link OB (J10) on the board to host PC and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select mtu3_phase_count_rzt2l_rsk_ep.
        -   Make sure that only one [Projects] checkbox is selected, and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  Press the "RESET" switch on the RSK board.

    6.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    7.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();" in startup_core.c .

    8.  Press the "Resume" button.
        The program will break at "main();" in main.c .

    9.  Press the "Resume" button again to execute the application program.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  (e²studio environment only)
    When using "printf()" or "gets()" in this sample program, 
    uncheck the default "Use newlib-nano" and check "Do not use syscalls".
    These settings are in Properties -> C/C++ Build -> Setting -> Tool Settings.

3.  (e²studio environment only)
    After building the project, the build completes normally, 
    but there are times when warning markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "mtu3_phase_count_rzt2l_rsk_ep" in Project Explorer, 
    it can be deleted by "Index" > "Rebuild".

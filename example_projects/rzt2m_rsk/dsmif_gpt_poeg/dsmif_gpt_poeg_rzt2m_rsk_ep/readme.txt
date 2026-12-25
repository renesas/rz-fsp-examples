/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After debug connection to RSK board, this sample program uses the ΔΣ interface
    (DSMIF Unit0 ch0), complementary PWM of GPT1 to 3, and POEG.

    DSMIF Unit0 ch0 filters 1-bit digital data from an external delta-sigma modulator and converts
    it into 16-bit data. The software monitors the delta-sigma modulated current values through
    terminal software on a host PC. It outputs complementary PWM by GPT1 to 3, and reads the
    converted current value with a GPT1 overflow interrupt. The decimation dividing counter is
    initialized by the GPT1 underflow interrupt. Overcurrent abnormality detection errors and
    short-circuit abnormality detection errors are monitored. When one is detected by the
    DSMIF, the PWM output is cut off by the POEG.

    Compare Match Timer W (CMTW ch1) provides the waiting time when DSMIF is started.

    The sample program menu has two items.

    [1] Start Measurement
        The current value data converted to 16 bits by filtering is measured 100 times.
        The decimation dividing counter is initialized by the underflow interrupt of GPT1,
        and the capture current data is read by the overflow interrupt of GPT1.

    [2] Start Overcurrent/Short circuit Error Detection Measurement
        Error detection (overcurrent lower limit / upper limit detection error, short circuit
        error detection error) is performed. When an error is detected, the GPT output is cut
        off and the interrupt detection finishes.
        To output the current data again, restart the sample program.

    How to convert from A/D conversion value to voltage value
    (when using RV1S9353A):

    When current data: 32768 (= 0 mV) or more:
    Voltage [mV] = (current data - 0x8000) * 320 [mV] / 0x7FFF

    When current data: 32768 (= 0 mV) or less:
    Voltage [mV] = (current data - 0x8000) * 320 [mV] / 0x8000

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    -   Target board
        : Renesas Starter Kit+ for RZ/T2M

    -   Target Core
        : Cortex-R52 CPU0

    -   Boot mode
        : RAM execution

    -   Sub-board
        : RV1S9353A (external delta-sigma modulator)

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication)
        : IAR I-jet (for debugging in IAR EWARM)
        : USB Type-C cable supporting 5VDC (for power supply)
        : AC adapter for USB supporting 5VDC

4. Hardware Configurations:
    -   External flash memory must be blank to start this sample program (RAM execution).
        NOR flash memory on this board is blank, so set the operating mode switch for 16-bit bus boot mode (NOR flash).
        SW4.1   : ON
        SW4.2   : OFF
        SW4.3   : ON

    -   This sample program runs on TCM and CPU frequency is set to 800MHz in the start up process.
        Therefore, the following settings (MDW = 1) are required.
        SW4.5   : OFF

    -   USE GPT(JA2-A)
        SW5.3   : OFF
        SW5.4   : ON
        SW5.5   : OFF
        SW5.6   : OFF
        SW5.7   : ON
        SW5.8   : OFF
        SW5.9   : OFF
        SW5.10  : ON

        SW6.5   : ON
        SW6.6   : OFF
        SW6.7   : ON
        SW6.8   : OFF

    -   USE DSMIF(CN3)
        SW6.1   : OFF

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   GPT complementary PWM output pins (App header 2 (JA2-A))
        JA2-A-13 : GTIOC1A (P17_6)
        JA2-A-14 : GTIOC1B (P18_1)
        JA2-A-15 : GTIOC2A (P17_7)
        JA2-A-17 : GTIOC2B (P18_2)
        JA2-A-16 : GTIOC3A (P18_0)
        JA2-A-18 : GTIOC3B (P18_3)
    -   Connect the RV1S9353A sub-board to the CN3 connector of the RSK board.
        MCLK, MDAT, 5 V, 3.3 V and GND are supplied through CN3.

        RZ/T2M                              RV1S9353A sub-board
        CN3-2   : 3.3 V           --------  2 pin   : 3.3 V
        CN3-1   : 5 V             --------  3 pin   : 5 V
        CN3-17  : MCLK0  (P21_1)  --------  5 pin   : MCLK
        CN3-18  : MDAT0  (P21_2)  --------  6 pin   : MDAT
        CN3-19  : GND             --------  13 pin  : GND
        CN3-20  : GND             --------  14 pin  : GND

        The external supply side of the RV1S9353A uses VDD1 (5 V), Vin+, Vin- and GND.
        Connect a stabilized power supply with two output channels as below.

        Channel A : 5.0 V, current limit 0.2 A
            +  ---> RV1S9353A VDD1 (5 V)
            -  ---> RV1S9353A GND

        Channel B : 0.2 V, current limit 0.2 A
            +  ---> RV1S9353A Vin+
            -  ---> RV1S9353A Vin-

6. Verifying Operations:
    The details of the operation flow are shown below.

    1.  Run the application program. The terminal software shows the sample program menu.

    2.  After pressing "1" + [Enter], the current value data converted to 16 bits by filtering is
        measured 100 times. The decimation dividing counter is initialized by the underflow
        interrupt of GPT1, and the capture current data is read by the overflow interrupt of GPT1.

    3.  After pressing "2" + [Enter], error detection (overcurrent lower limit / upper limit
        detection error, short circuit error detection error) is performed. When an error is
        detected, the GPT output is cut off by the POEG and the interrupt detection finishes.
        To output the current data again, restart the sample program.

    -   EWARM environment

    1.  Connect ICE and start EWARM.

    2.  Open the sample project "dsmif_gpt_poeg_rzt2m_rsk_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

            Menu Text          : "FSP Smart Configurator"
            Command            : "$RASC_EXE_PATH$"
            Argument           : "--compiler IAR configuration.xml"
            Initial Directory  : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Generate the code in the Smart Configurator.

    5.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    6.  While the board and I-jet are connected, select [Project] - [Download and Debug].
        The program will break at "main();" in main.c.

    7.  Select [Debug] - [Go] to execute the application program.

    -   e²studio environment

    1.  Connect ICE and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio
            toolbar.
        -   Check the "select root directory" and select dsmif_gpt_poeg_rzt2m_rsk_ep.
        -   Make sure that only one [Projects] checkbox is selected, and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-LINK are connected, select [Run] - [Debug Configurations].
        Select [Renesas GDB Hardware Debugging] - [dsmif_gpt_poeg_rzt2m_rsk_ep Debug_Flat].
        The program will break at "system_init();" in startup_core.c.

    6.  Press the "Resume" button.
        The program will break at "main();" in main.c.

    7.  Press the "Resume" button again to execute the application program.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  When using "printf()" or "gets()" in this sample program, uncheck the default "Use newlib-nano"
    and check "Do not use syscalls".
    These settings are in Properties -> C/C++ Build -> Setting -> Tool Settings.

3.  (e²studio environment only)
    After building the project, the build completes normally,
    but there are times when warning markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "dsmif_gpt_poeg_rzt2m_rsk_ep" in Project Explorer,
    it can be deleted by "Index" > "Rebuild".

4.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

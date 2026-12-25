/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After debug connection to Evaluation board, this sample program uses the ΔΣ interface
    (DSMIF Unit0 ch0), complementary PWM of GPT1 ch0 to ch2, and POEG.

    DSMIF Unit0 ch0 filters 1-bit digital data from an external delta-sigma modulator and converts
    it into 16-bit data. The software monitors the delta-sigma modulated current values through
    terminal software on a host PC. It outputs complementary PWM by GPT1 ch0 to ch2, and reads the
    converted current value with a GPT1 overflow interrupt. Overcurrent abnormality detection
    errors and short-circuit abnormality detection errors are monitored. When one is detected by
    the DSMIF, the PWM output is cut off by the POEG.

    The sample program menu has two items.

    [1] Start Measurement
        The current value data converted to 16 bits by filtering is measured 100 times.
        The capture current data is read by the overflow interrupt of GPT1.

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
        : RZ/N2H Evaluation board

    -   Target Core
        : Cortex-R52 CPU0

    -   Boot mode
        : RAM execution

    -   Sub-board
        : RV1S9353A (external delta-sigma modulator)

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

    -   USE GPT0(CN49)
        DSW2.6  : OFF

    -   USE DSMIF0(CN45)
        DSW5.1  : OFF
        DSW5.2  : OFF

    -   Reception of UART data for USB-to-serial conversion
        DSW5.8  : OFF

        DSW9.5  : ON
        DSW9.6  : OFF

    -   Transmission of UART data for USB-to-serial conversion
        DSW9.7  : ON
        DSW9.8  : OFF

5. Hardware Connections:
    (1) Connect the CN13 port on evaluation board to a 15V3A power source using a USB Type-C cable for board power supply.
    (2) Connect the CN26 port on evaluation board to the PC using a USB Micro-B cable for J-Link OB debugging.
    (3) Connect the CN27 port on evaluation board to the PC using a USB Mini-B cable for serial terminal communication (Tera Term).
    (4) Slide the power switch SW1 "POWER_SW" to the ON side to turn on the power supply.
    -   GPT complementary PWM output pins (CN49)
        CN49-15 : GTIOC01_0A (P01_2)
        CN49-16 : GTIOC01_0B (P01_3)
        CN49-17 : GTIOC01_1A (P01_4)
        CN49-18 : GTIOC01_1B (P01_5)
        CN49-19 : GTIOC01_2A (P01_6)
        CN49-20 : GTIOC01_2B (P01_7)
    -   Connect the RV1S9353A sub-board to the CN45 connector of the Evaluation board.
        MCLK, MDAT, 5 V, 3.3 V and GND are supplied through CN45.

        RZ/N2H                              RV1S9353A sub-board
        CN45-7  : MCLK00 (P13_0)  --------  5 pin   : MCLK
        CN45-8  : MDAT00 (P13_1)  --------  6 pin   : MDAT
        CN45-1  : 5 V             --------  3 pin   : 5 V
        CN45-2  : 3.3 V           --------  2 pin   : 3.3 V
        CN45-9  : GND             --------  13 pin  : GND
        CN45-10 : GND             --------  14 pin  : GND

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
        measured 100 times. The capture current data is read by the overflow interrupt of GPT1.

    3.  After pressing "2" + [Enter], error detection (overcurrent lower limit / upper limit
        detection error, short circuit error detection error) is performed. When an error is
        detected, the GPT output is cut off by the POEG and the interrupt detection finishes.
        To output the current data again, restart the sample program.

    -   EWARM environment

    1.  Connect the CN26 port on the board to the PC using a USB Micro-B cable (J-Link OB) and start EWARM.

    2.  Open the sample project "dsmif_gpt_poeg_rzn2h_evk_cr52_0_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

            Menu Text          : "FSP Smart Configurator"
            Command            : "$RASC_EXE_PATH$"
            Argument           : "--compiler IAR configuration.xml"
            Initial Directory  : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Generate the code in the Smart Configurator.

    5.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    6.  While the board and J-Link OB (CN26) are connected, select [Project] - [Download and Debug].
        The program will break at "main();" in main.c.

    7.  Select [Debug] - [Go] to execute the application program.

    -   e²studio environment

    1.  Connect J-Link OB (CN26 USB Micro-B) and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select dsmif_gpt_poeg_rzn2h_evk_cr52_0_ep.
        -   Make sure that only one [Projects] checkbox is selected, and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-LINK are connected, select [Run] - [Debug Configurations].
        Select [Renesas GDB Hardware Debugging] - [dsmif_gpt_poeg_rzn2h_evk_cr52_0_ep Debug_Flat].
        The program will break at "system_init();" in startup.c.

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

2.  (e²studio environment only)
    After building the project, the build completes normally, but there are times when warning markers such as 
    "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "dsmif_gpt_poeg_rzn2h_evk_cr52_0_ep"
    in Project Explorer, it can be deleted by "Index" > "Rebuild".

3.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

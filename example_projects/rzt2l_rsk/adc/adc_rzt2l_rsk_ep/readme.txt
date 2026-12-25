/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    The example project demonstrates the typical use of the ADC HAL module APIs.
    The project initializes the ADC in single scan or continuous scan mode based on user selection in RZ configurator.
    Once initialized, user can initiate the ADC scan and also stop the scan (in the case of continuous scan mode) using 
    J-Link RTT Viewer by sending commands. User provide ADC channel input voltage from 0V to 1.8V with a on board Potentiometer R5
    at the ADC channel voltage input pin AN000. Once ADC scan is initialized, Window Compare Mode is enabled and compares the 
    ADC channel input voltage with the upper and lower limits. The upper limit and lower limit are configured in RZ 
    Configurator. If the ADC channel input voltage is above the upper limit or below the lower limit, it triggers an event 
    and notifies the user to act accordingly. Result and ADC status are displayed on the J-Link RTT Viewer or serial terminal.

    On IAR: The input voltage from the on-board potentiometer is A/D converted, 
    and the result is shown as a four-step LED meter.
2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    SEGGER J-Link RTT Viewer: Version 9.70 (for e2studio)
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

    -   This sample program uses LED.
        Therefore, the following settings are required.
        SW7.4   : OFF
        SW7.5   : OFF
        SW7.6   : ON
        SW7.7   : OFF
        SW7.8   : OFF
        SW7.9   : OFF
        SW7.10  : ON
        SW8.10  : OFF
        CN18    : short
        CN23    : short

    -   Jumper Setting
        J9      : Jumper 1-2 short (When using JTAG)
                : Jumper 1-2 open  (When using J-Link OB)

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.

6. Verifying Operations:
    Turn the on-board potentiometer R5 (input pin AN000) and watch the four user LEDs.
    The LED display changes with the A/D input voltage.

    | A/D input voltage              | LED4 (Green) | LED0 (Green) | LED5 (Green) | LED2 (Red) |
    | ------------------------------ | ------------ | ------------ | ------------ | ---------- |
    | Lowest range (0 to ADC_LEVEL0) | OFF          | OFF          | OFF          | OFF        |
    | Above ADC_LEVEL0               | OFF          | OFF          | OFF          | ON         |
    | Above ADC_LEVEL1               | OFF          | OFF          | ON           | ON         |
    | Above ADC_LEVEL2               | OFF          | ON           | ON           | ON         |
    | Above ADC_LEVEL3 (up to 1.8V)  | ON           | ON           | ON           | ON         |

    The thresholds are as follows.
    ADC_LEVEL0 = 820 (0.36V)     (1.8V*1/5)
    ADC_LEVEL1 = 1639 (0.72V)    (1.8V*2/5)
    ADC_LEVEL2 = 2458 (1.08V)    (1.8V*3/5)
    ADC_LEVEL3 = 3277 (1.44V)    (1.8V*4/5)

    The program collects ADC values ADC_SAMPLE_COUNT (5) times and averages them before deciding which LEDs to light.

    -   EWARM environment

    1.  Connect I-Jet to J20 on the board to host PC and start EWARM.

    2.  Open the sample project "adc_rzt2l_rsk_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text           : "FSP Smart Configurator"
        Command             : "$RASC_EXE_PATH$"
        Argument            : "--compiler IAR configuration.xml"
        Initial Directory   : "$PROJ_DIR$"

    4.  Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    5.  Generate the code in the Smart Configurator.

    6.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    7.  While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.

    8.  Press the "Go" button again to execute the program.

    -   e²studio environment

    1.  Connect J-Link OB (J10) on the board to host PC and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select adc_rzt2l_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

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

3.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

4.  (e²studio environment only)
    After building the project, the build completes normally, 
    but there are times when warning markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "adc_rzt2l_rsk_ep" in Project Explorer,
    it can be deleted by "Index" > "Rebuild".

5.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

6.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

7. The example project, by default, runs in Single scan mode on the board.
    In order to switch the scan mode, change the 'Mode' field of ADC Driver in the RZ configurator to Continuous Scan.


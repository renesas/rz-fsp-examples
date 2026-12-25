/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    The e²studio project and the EWARM project of this example project are different sample programs.
    Items that differ between the two environments are marked with (e²studio environment) / (EWARM environment).

    -   e²studio environment
        The example project demonstrates the typical use of the ADC HAL module APIs.
        The project initializes the ADC in single scan or continuous scan mode based on user selection in RZ configurator.
        Once initialized, user can initiate the ADC scan and also stop the scan (in the case of continuous scan mode) using
        JLinkRTTViewer by sending commands. User provide ADC channel input voltage from 0V to 1.8V with a on board Potentiometer R5
        at the ADC channel voltage input pin AN103. Once ADC scan is initialized, Window Compare Mode is enabled and compares the
        ADC channel input voltage with the upper and lower limits. The upper limit and lower limit are configured in RZ
        Configurator. If the ADC channel input voltage is above the upper limit or below the lower limit, it triggers an event
        and notifies the user to act accordingly. Result and ADC status are displayed on the JLinkRTTViewer.

    -   EWARM environment
        This sample program demonstrates A/D conversion using the 12-bit
        successive approximation A/D converter (ADC12) of the RZ/N2L Group.
        The input voltage from the on-board potentiometer is A/D converted,
        and the result is shown as a four-step LED meter.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    SEGGER J-Link RTT Viewer: Version 9.70 (e²studio environment)
    Terminal Console Application: Tera Term or a similar application (EWARM environment)

3. Hardware Requirements:
    -   Target board
        : Renesas Starter Kit+ for RZ/N2L

    -   Target Core
        : Cortex-R52 CPU0

    -   Boot mode
        : RAM execution

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication, EWARM environment)
        : IAR I-jet (for debugging in IAR EWARM)
        : USB Type-C cable supporting 5VDC (for power supply)
        : AC adapter for USB supporting 5VDC

4. Hardware Configurations:
    -   External flash memory must be blank to start this sample program (RAM execution).
        NOR flash memory on this board is blank, so set the operating mode switch for 16-bit bus boot mode (NOR flash).
        SW4.1 : ON
        SW4.2 : OFF
        SW4.3 : ON

    -   Switch and jumper setting (e²studio environment)
        SW4.4   : ON
        CN8     : Jumper 2-3 short
        CN17    : Jumper 2-3 short
        CN24    : Jumper 2-3 short

    -   To use the user LEDs, set SW to (EWARM environment):
        SW4.6   : OFF
        SW4.7   : ON
        SW8.1   : OFF
        SW8.2   : ON
        SW8.3   : OFF
        SW11.1  : ON
        SW11.2  : OFF
        SW11.3  : OFF

    -   Jumper Setting
        J9      : Jumper 1-2 short (When using IAR I-jet, EWARM environment)
                : Jumper 1-2 open  (When using J-Link OB, e²studio environment)

5. Hardware Connections:
    (1) Connect IAR I-jet to the J20 (JTAG) connector on RSK board and to the PC for debugging
        (EWARM environment).
    (2) Connect the J10 port on RSK board to the PC using USB Micro-B cable for debugging with J-Link OB
        (e²studio environment).
    (3) Connect the CN16 port on RSK board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term) (EWARM environment).
    (4) Connect the CN5 port on RSK board to a power source using a USB Type-C cable for board
        power supply.

6. Verifying Operations:
    The details of the operation flow are shown below.

    -   EWARM environment

        Turn the on-board potentiometer R5 (input pin AN115) and watch the four user LEDs.
        The LED display changes with the A/D input voltage.

        | A/D input voltage              | LED3 (Red) | LED2 (Red) | LED1 (Yellow) | LED0 (Green) |
        |--------------------------------|------------|------------|---------------|--------------|
        | Lowest range (0 to ADC_LEVEL0) | OFF        | OFF        | OFF           | OFF          |
        | Above ADC_LEVEL0               | OFF        | OFF        | OFF           | ON           |
        | Above ADC_LEVEL1               | OFF        | OFF        | ON            | ON           |
        | Above ADC_LEVEL2               | OFF        | ON         | ON            | ON           |
        | Above ADC_LEVEL3 (up to 1.8V)  | ON         | ON         | ON            | ON           |

        The thresholds are as follows.
        ADC_LEVEL0 = 820 (0.36V)     (1.8V*1/5)
        ADC_LEVEL1 = 1639 (0.72V)    (1.8V*2/5)
        ADC_LEVEL2 = 2458 (1.08V)    (1.8V*3/5)
        ADC_LEVEL3 = 3277 (1.44V)    (1.8V*4/5)

        The program collects ADC values ADC_SAMPLE_COUNT (5) times and averages them before deciding which LEDs to light.

    -   e²studio environment

        Input the commands on J-Link RTT Viewer to start the scan (and stop it in continuous scan mode).
        The ADC value and the window compare status are displayed on J-Link RTT Viewer.

    The procedure to run the sample program is shown below.

    -   EWARM environment

    1.  Connect IAR I-jet to the J20 (JTAG) connector on RSK board and start EWARM.

    2.  Select [File]-[Open Workspace] from the EWARM menu,
        and open "adc_rzn2l_rsk_ep.eww" in the project folder.

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

            Menu Text           : "FSP Smart Configurator"
            Command             : "$RASC_EXE_PATH$"
            Argument            : "--compiler IAR configuration.xml"
            Initial Directory   : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Click "Generate Project Content" in the Smart Configurator to generate the code.

    5.  Select [Project]-[Rebuild All] from the EWARM menu.

    6.  Select [Project]-[Download and Debug] from the EWARM menu.

    7.  Select [Debug]-[Go] from the EWARM menu to run the program.

    -   e²studio environment

    1.  Connect the J10 port (J-Link OB) on RSK board and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select adc_rzn2l_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas DBG Hardware Debugging] menu.

    6.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();" in startup_core.c .

    7.  Press the "Resume" button.
        The program will break at "main();" in main.c .

    8.  Press the "Resume" button again to execute the application program.

    9.  Start J-Link RTT Viewer to observe the log (see Note 2).

Note:
1.  (EWARM environment only)
    Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  (e²studio environment only)
    Segger RTT block address may be needed to download and observe EP operation using a hex file with RTT-Viewer.
    RTT Block address for hex file committed in repository are as follows:
    a. e2studio: 0x30100000
    If an EP is modified, compiled, and downloaded please find the block address (for the variable in RAM called _SEGGER_RTT)
    in .map file generated in the build configuration folder (Debug/Release).

3.  (e²studio environment only)
    After building the project, the build completes normally, but there are times when warning markers such as "Cannot
    resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "adc_rzn2l_rsk_ep" in Project Explorer, it can be
    deleted by "Index" > "Rebuild".

4.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

5.  (e²studio environment only)
    The example project, by default, runs in Single scan mode on the board.
    In order to switch the scan mode, change the 'Mode' field of ADC Driver in the RZ configurator to Continuous Scan.

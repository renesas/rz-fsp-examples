/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After debug connection to Evaluation board, this sample program outputs a three-phase
    (positive and negative, in total of 6 phases) dead-time PWM waveform by using complementary
    PWM mode of the multi-function timer pulse unit3 (MTU3), MTU3 and MTU4.

    The program outputs complementary PWM with the cycle of the carrier (100 μs) by using MTU3
    and MTU4 and dead time (2 μs). The operating mode is Complementary PWM mode 1 (transferred
    at crest). The clock is PCLKH/4 (= 62.5 MHz), rising edge. The duty ratio is 25%, 50%, and
    75% common to all phases.

    Each time SW4 is pushed, the duty ratio is switched by writing the buffer register
    (25% → 50% → 75% → 25% → (repeatedly)).

    When SW3 is pushed, POE3 cuts off the complementary PWM output and the sample program is
    finished.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    - Target board
      : RZ/N2H Evaluation board

    - Target Core
      : Cortex-R52 CPU0

    - Boot mode
      : RAM execution

    - Miscellaneous
      : USB Micro-B cable (for J-Link OB)
      : USB Type-C cable supporting power delivery(PD) and 15V/3A DC (for power supply)
      : AC adapter for USB supporting 15V/3A

4. Hardware Configurations:
    - The operating mode of the RZ/N2H
      DSW3.1   : ON
      DSW3.2   : OFF
      DSW3.3   : ON

    - CPU0 ATCM wait cycle = 1 wait cycle
      DSW3.4   : OFF

    - USE MTU3(CN49)
      DSW12.5   : ON
      DSW12.6   : OFF
      DSW12.7   : ON
      DSW12.8   : OFF

      DSW17.1   : ON
      DSW17.2   : OFF
      DSW17.3   : ON
      DSW17.4   : OFF
      DSW17.5   : ON
      DSW17.6   : OFF
      DSW17.7   : ON
      DSW17.8   : OFF

    - Reception of UART data for USB-to-serial conversion
      DSW5.8   : OFF

      DSW9.5   : ON
      DSW9.6   : OFF

    - Transmission of UART data for USB-to-serial conversion
      DSW9.7   : ON
      DSW9.8   : OFF

5. Hardware Connections:
    (1) Connect the CN26 port on evaluation board to the PC using USB Micro-B cable for debugging.
    (2) Connect the CN27 port on evaluation board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (3) Connect the CN13 port on evaluation board to a power source using a USB Type-C cable for board
        power supply.
    (4) Slide SW1 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.
    (5) MTU3 complementary PWM output pins (CN49)
        CN49-27 : MTIOC3B (P02_5)
        CN49-28 : MTIOC3D (P02_6)
        CN49-29 : MTIOC4A (P02_7)
        CN49-30 : MTIOC4C (P03_0)
        CN49-31 : MTIOC4B (P03_1)
        CN49-32 : MTIOC4D (P03_2)

6. Verifying Operations:
    The details of the operation flow are shown below.

    1. Run the application program. The sample program makes the initial settings of the
       multi-function timer pulse unit3 (MTU3), and then outputs complementary PWM signals.
       PWM output is three phases for positive and negative (in total of 6), cycle of the
       carrier (100 μs), dead time (2 μs).

    2. Each time SW4 is pushed, the duty ratio is switched by writing the buffer register
       (25% → 50% → 75% → 25% → (repeatedly)).

    3. When SW3 is pushed, POE3 cuts off the complementary PWM output and the sample program is finished.

    - EWARM environment

    1. Connect J-Link OB (CN26 USB Micro-B) and start EWARM.

    2. Open the sample project "mtu3_poe3_rzn2h_evk_cr52_0_ep.eww".

    3. Start the Smart Configurator from [Tools].
      - The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text          : "FSP Smart Configurator"
        Command            : "$RASC_EXE_PATH$"
        Argument           : "--compiler IAR configuration.xml"
        Initial Directory  : "$PROJ_DIR$"

      - Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4. Generate the code in the Smart Configurator.

    5. Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    6. While the board and J-Link OB (CN26) are connected, select [Project] - [Download and Debug].
       The program will break at "main();" in main.c.

    7. Select [Debug] - [Go] to execute the application program.

    - e²studio environment

    1. Connect J-Link OB (CN26 USB Micro-B) and start e²studio.

    2. Import the sample project.
      - Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio
        toolbar.
      - Check the "select root directory" and select mtu3_poe3_rzn2h_evk_cr52_0_ep.
      - Make sure that only one [Projects] checkbox is selected, and push "Finish".

    3. Generate the code in the Smart Configurator.
       Click "Generate Project Content" under "configuration.xml".

    4. Select the "Build All" item from the "Project" menu to rebuild the project.

    5. While the board and J-LINK are connected, select [Run] - [Debug Configurations].
       Select [Renesas GDB Hardware Debugging] - [mtu3_poe3_rzn2h_evk_cr52_0_ep Debug_Flat].
       The program will break at "system_init();" in startup.c.

    6. Press the "Resume" button.
       The program will break at "main();" in main.c.

    7. Press the "Resume" button again to execute the application program.

Note:
1. Set the configuration of Terminal Emulator (Tera Term) as follows:
   Port: is COM port provided by the RZ board.
   Speed: 115200 bps
   Data: 8 bit
   Parity: none
   Stop bits: 1 bit
   Flow control: none

2. (e²studio environment only)
   After building the project, the build completes normally, but there are times when warning
   markers such as "Cannot resolve symbol '****'" do not disappear.
   In that case, there is no problem in debugging as it is.
   If you want to remove the warning mark, after right-clicking "mtu3_poe3_rzn2h_evk_cr52_0_ep"
   in Project Explorer, it can be deleted by "Index" > "Rebuild".

3. Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

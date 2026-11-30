/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After debug connection to Evaluation board, this sample program initializes ELC, POEG, GPT,
    the ΔΣ interface (DSMIF Unit0 ch0), and SCI5 as a UART (g_uart0).

    The software monitors the delta-sigma modulated current values through terminal software on a
    host PC. It outputs complementary PWM by GPT1 ch0 to ch2, and reads the converted current
    value with a GPT1 overflow interrupt. Overcurrent abnormality detection errors and
    short-circuit abnormality detection errors are monitored. When one is detected by the DSMIF,
    the PWM output is cut off by the POEG.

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
    - Target board
      : RZ/T2H Evaluation board

    - Target Core
      : Cortex-R52 CPU0

    - Boot mode
      : RAM execution

    - Sub-board
      : RV1S9353A (external delta-sigma modulator)

    - Miscellaneous
      : USB Micro-B cable (for J-Link OB)
      : USB Mini-B cable (for serial communication)
      : IAR I-jet (for debugging in IAR EWARM)
      : USB Type-C cable supporting power delivery(PD) and 15V/3A DC (for power supply)
      : AC adapter for USB supporting 15V/3A
      : Stabilized power supply with 2 output channels (for the RV1S9353A sub-board)
      : Oscilloscope with 2 or more channels (for observing the complementary PWM output)


4. Hardware Configurations:
    - The operating mode of the RZ/T2H : xSPI1 boot mode (x1 boot serial flash)
      SW14.1 : ON
      SW14.2 : OFF
      SW14.3 : ON
      SW14.6 : OFF

    - CPU0 ATCM wait cycle = 1 wait cycle
      SW14.4 : OFF

    - Use UART data for USB-to-serial conversion
      SW8.5  : ON
      SW8.6  : OFF
      SW8.7  : ON
      SW8.8  : OFF

    - Use GPT complementary PWM on CN24 (GTIOC01)
      SW1.6  : OFF


5. Hardware Connections:
    (1) Connect the CN14 port on evaluation board to the PC using USB Micro-B cable for debugging.
    (2) Connect the CN34 port on evaluation board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (3) Connect the CN46 port on evaluation board to a power source using a USB Type-C cable for board
        power supply.
    (4) Slide SW16 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.
    (5) GPT complementary PWM output pins (CN24)
        CN24-15 : GTIOC01_0A (P01_2)
        CN24-16 : GTIOC01_0B (P01_3)
        CN24-17 : GTIOC01_1A (P32_4)
        CN24-18 : GTIOC01_1B (P32_5)
        CN24-19 : GTIOC01_2A (P32_6)
        CN24-20 : GTIOC01_2B (P32_7)
    (6) DSMIF Unit0 ch0 pins (CN21)
        CN21-7 : MCLK00 (P07_1)
        CN21-8 : MDAT00 (P07_2)
    (7) Connect the RV1S9353A sub-board to CN21 (DSMIF Unit0 ch0) as follows
        (see also Figure 4.1 in dsmif_gpt_poeg_notes.md):
        Sub-board pin  CN21 pin  Signal
        2              2         3.3 V
        3              1         5 V
        5              7         MCLK (MCLK00)
        6              8         MDAT (MDAT00)
        13             9         GND
        14             10        GND
    (8) Connect the stabilized power supply to the terminal block of the RV1S9353A sub-board:
        VDD1      : 5 V
        GND       : GND
        Vin+/Vin- : input voltage to be measured (within +/-320 mV)


6. Verifying Operations:
    The details of the operation flow are shown below.

    1. Start the debugging and sample program as hal_entry().

    2. R_ELC_Open() initializes ELC settings.

    3. R_POEG_Open() / R_GPT_THREE_PHASE_Open() / R_DSMIF_Open() initialize POEG, GPT and DSMIF.

    4. R_SCI_UART_Open() initializes SCI5 settings (g_uart0, channel 5).

    5. R_DSMIF_ScanStart() starts DSMIF Unit0 scan, then R_DSMIF_CfgSet() applies the DSMIF
       configuration.

    6. R_GPT_THREE_PHASE_Start() starts complementary PWM output on CN24 (GTIOC01_0A/B,
       GTIOC01_1A/B, GTIOC01_2A/B).

    7. Select menu [1] or [2] from the terminal software.

    8. For [1], read capture current data (DSMIF ch0, up to 100 times) by GPT1 overflow
       (cycle-end) interrupt using R_DSMIF_Read().

    9. For [2], on overcurrent / short circuit detection, POEG cuts off the GPT PWM output.

    - EWARM environment

    1. Connect ICE and start EWARM.

    2. Open the sample project "dsmif_gpt_poeg_rzt2h_evk_cr52_0_ep.eww".

    3. Start the Smart Configurator from [Tools].
       The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

       Menu Text          : "FSP Smart Configurator"
       Command            : "$RASC_EXE_PATH$"
       Argument           : "--compiler IAR configuration.xml"
       Initial Directory  : "$PROJ_DIR$"

    4. Specify the absolute installation path of [rase.exe] in "RASC_EXE_PATH" in
       [buildinfo.ipcf].

    5. Generate the code in the Smart Configurator.

    6. Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    7. While the board and I-jet are connected, click on the "Download and debug" button in the
       "Project" toolbar.
       The program will break at the first code in "main".

    8. Press the "Go" button again to execute the program.
       Initial settings of cores and registers in SSLB and the sample application program will be
       run.

    - e²studio environment

    1. Connect ICE and start e²studio.

    2. Import the sample project.
       - Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio
         toolbar.
       - Check the "select root directory" and select dsmif_gpt_poeg_rzt2h_evk_cr52_0_ep and
         push "Finish".

    3. Generate the code in the Smart Configurator.
       Click "Generate Project Content" under "configuration.xml".

    4. Select the "Build All" item from the "Project" menu to rebuild the project.

    5. While the board and J-LINK are connected, in [Project Explorer] view,
       right click the node of the project to be debugged and select
       [Debug As]->[Renesas DBG Hardware Debugging] menu.

    6. Press the "Resume" button.
       The program will break at "hal_entry();"in main.c .

    7. Press the "Resume" button again to execute the application program.


Note:
1. Set the configuration of Terminal Emulator (Tera Term) as follows:
   Port: is COM port provided by the RZ board.
         (When connected to a PC via a USB serial port, you will see two COM ports.
         Connect to the higher numbered COM port of the two ports.)
   Speed: 115200 bps
   Data: 8 bit
   Parity: none
   Stop bits: 1 bit
   Flow control: none

2. When using "printf()" or "gets()" in this sample program, uncheck the default "Use newlib-nano"
   and check "Do not use syscalls".
   These settings are in Properties -> C/C++ Build -> Setting -> Tool Settings.

3. (e²studio environment only)
   After building the project, the build completes normally, but there are times when warning
   markers such as "Cannot resolve symbol '****'" do not disappear.
   In that case, there is no problem in debugging as it is.
   If you want to remove the warning mark, after right-clicking "dsmif_gpt_poeg_rzt2h_evk_cr52_0_ep"
   in Project Explorer, it can be deleted by "Index" > "Rebuild".

4. Since this sample program executes RAM, it is prohibited to press the "Reset" button during
   debugging.

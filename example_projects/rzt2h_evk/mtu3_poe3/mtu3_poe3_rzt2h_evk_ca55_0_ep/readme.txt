/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After debug connection to Evaluation board,
    The sample program makes the initial settings of the multi-function timer pulse unit3 (MTU3),
    and then outputs complementary PWM signals.
    Duty ratio is switched by writing the buffer register
    (25% →50% → 75%  → 25%→(repeatedly)) each time SW11 is pushed.


2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM A-Profile (AArch64 bare-metal): Version 13.2 rel1
    Terminal Console Application: Tera Term or a similar application


3. Hardware Requirements:
    - Target board
      : RZ/T2H Evaluation board

    - Target Core
      : Cortex-A55 Core0

    - Boot mode
      : RAM execution

    - Miscellaneous
      : USB Micro-B cable (for J-Link OB)
      : IAR I-jet (for debugging in IAR EWARM)
      : USB Type-C cable supporting power delivery(PD) and 15V/3A DC (for power supply)
      : AC adapter for USB supporting 15V/3A


4. Hardware Configurations:
    - The operating mode of the RZ/T2H : xSPI1 boot mode (x1 boot serial flash)
      SW14.1 : ON
      SW14.2 : OFF
      SW14.3 : ON
      SW14.6 : OFF

    - CPU0 ATCM wait cycle = 1 wait cycle
      SW14.4 : OFF

    - Use UART data for USB-to-serial conversion
      SW4.5  : ON
      SW4.6  : OFF
      SW4.7  : ON
      SW4.8  : OFF

    - Use LED0
      SW8.9  : ON
      SW8.10 : OFF

    - Use LED1
      SW5.1  : OFF
      SW5.2  : ON

    - Use PWM output 1
      SW2.1  : ON
      SW2.2  : OFF


5. Hardware Connections:
    (1) Connect the CN14 port on evaluation board to the PC using USB Micro-B cable for debugging.
    (2) Connect the CN34 port on evaluation board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (3) Connect the CN46 port on evaluation board to a power source using a USB Type-C cable for board
        power supply.
    (4) Slide SW16 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.


6. Verifying Operations:
    The details of the operation flow are shown below.

    1. Start the debugging and sample program as hal_entry().

    2. R_MTU3_THREE_PHASE_Open() initializes MTU3 settings.

    3. R_MTU3_THREE_PHASE_DutyCycleSet() changed the period.

    4. R_MTU3_THREE_PHASE_Start() is executed, and MTU3 counter will start.

    5. After starting, the waveform are output on the MTIOC3B pin (CN24-27...P02_5),
       MTIOC3D pin (CN24-28...P02_6), MTIOC4A pin (CN24-29...P02_7),
       MTIOC4C pin (CN24-30...P03_0), MTIOC4B pin (CN24-31...P03_1),
       and MTIOC4D pin(CN24-32...P03_2).

    6. Press SW11 to change the duty ratio (25% → 50% → 75% → repeatedly).

    7. When SW10 is pressed, POE3 (Port Output Enable 3) cuts off the complementary PWM output.

    - EWARM environment

    1. Connect ICE and start EWARM.

    2. Open the sample project "mtu3_poe3_rzt2h_evk_ca55_0_ep.eww".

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
       - Check the "select root directory" and select mtu3_poe3_rzt2h_evk_ca55_0_ep and push
         "Finish".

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
   Speed: 115200 bps
   Data: 8 bit
   Parity: none
   Stop bits: 1 bit
   Flow control: none

2. (e²studio environment only)
   After building the project, the build completes normally, but there are times when warning
   markers such as "Cannot resolve symbol '****'" do not disappear.
   In that case, there is no problem in debugging as it is.
   If you want to remove the warning mark, after right-clicking "mtu3_poe3_rzt2h_evk_ca55_0_ep" in
   Project Explorer, it can be deleted by "Index" > "Rebuild".

3. Since this sample program executes RAM, it is prohibited to press the "Reset" button during
   debugging.

/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This example project demonstrates the use of the Real-Time Clock (RTC) on the
    RZ/T2H microprocessor. It initializes the RTC module with a start calendar time and enables
    a 1-second periodic interrupt. On each periodic interrupt, the current calendar time is read
    and displayed on the terminal software.
    (e²studio environment only) A hardware alarm is configured to trigger when the hour and minute
    match and the current day-of-week is enabled.
    Any API failure is also displayed on the console.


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
      : USB Mini-B cable (for serial communication)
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

    - Debugging function selection
      CN62   : Short (When using IAR I-jet, EWARM environment)
             : Open  (When using J-Link OB, e²studio environment)


5. Hardware Connections:
    (1) Connect IAR I-jet to the CN61 (MIPI-20) or CN60 (MIPI-10) connector on evaluation board and to
        the PC for debugging (EWARM environment).
    (2) Connect the CN14 port on evaluation board to the PC using USB Micro-B cable for debugging with
        J-Link OB (e²studio environment).
    (3) Connect the CN34 port on evaluation board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (4) Connect the CN46 port on evaluation board to a power source using a USB Type-C cable for board
        power supply.
    (5) Slide SW16 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.


6. Verifying Operations:
    The details of the operation flow are shown below.

    1. Start the debugging and sample program as hal_entry().

    2. R_RTC_Open() initializes the RTC settings.

    3. R_RTC_CalendarTimeSet() is executed, and the RTC starts with the start calendar time.

    4. (e²studio environment only) R_RTC_CalendarAlarmSet() sets the hardware alarm.

    5. R_RTC_PeriodicIrqRateSet() sets the periodic interrupt rate to 1 second.

    6. On each periodic interrupt, R_RTC_CalendarTimeGet() reads the current time, and the time is
       printed every second.

    The log is displayed on the terminal software (Tera Term) via CN34 (COM port).

    - EWARM environment

    1. Connect IAR I-jet to the CN61 (MIPI-20) or CN60 (MIPI-10) connector on evaluation board and start
       EWARM.

    2. Select [File]-[Open Workspace] from the EWARM menu,
       and open "rtc_rzt2h_evk_ca55_0_ep.eww" in the "iar" folder of the project.

    3. Start the Smart Configurator from [Tools].
       - The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

         Menu Text          : "FSP Smart Configurator"
         Command            : "$RASC_EXE_PATH$"
         Argument           : "--compiler IAR configuration.xml"
         Initial Directory  : "$PROJ_DIR$"

       - Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4. Click "Generate Project Content" in the Smart Configurator to generate the code.

    5. Select [Project]-[Rebuild All] from the EWARM menu.

    6. Select [Project]-[Download and Debug] from the EWARM menu.

    7. Select [Debug]-[Go] from the EWARM menu to run the program.

    - e²studio environment

    1. Connect the CN14 port (J-Link OB) on evaluation board to the PC and start e²studio.

    2. Import the sample project.
       - Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio
         toolbar.
       - Check the "select root directory" and select rtc_rzt2h_evk_ca55_0_ep ("e2studio" folder) and push
         "Finish".

    3. Generate the code in the Smart Configurator.
       Click "Generate Project Content" under "configuration.xml".

    4. Select the "Build All" item from the "Project" menu to build the project.

    5. While the board and J-Link OB are connected, in [Project Explorer] view,
       right click the node of the project to be debugged and select
       [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6. Click "Yes" in the "Proceed with launch?" window.

    7. Click "Switch" in the "Confirm Perspective Switch" window.

    8. The program will break at "system_init();" in startup_core.c .
       Press the "Resume" button.

    9. The program will break at "hal_entry();" in main.c .
       Press the "Resume" button.


Note:
1. Set the configuration of Terminal Emulator (Tera Term) as follows:
   Port: is COM port provided by the RZ board.
         (When connected to a PC via a USB serial port, you will see two COM ports.
         Connect to the smaller numbered COM port of the two ports.)
   Speed: 115200 bps
   Data: 8 bit
   Parity: none
   Stop bits: 1 bit
   Flow control: none

2. Since this sample program executes RAM, it is prohibited to press the "Reset" button during
   debugging.

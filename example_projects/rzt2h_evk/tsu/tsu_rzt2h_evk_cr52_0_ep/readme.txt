/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This sample program initializes SCI5 as a UART after connecting to the board for debugging.
    After debug connection to Evaluation board, this sample program initializes TSU function.
    Start TSU and perform temperature measurements.

    Relationship between SCRR register and temperature
      - The following is from "Temperature Sensor Characteristics" in "RZ/T2H and RZ/N2H Groups
        User's Manual:Hardware".
        Temperature slope : 0.0625 ℃/LSB
        Output code(at 25C) : 1751(SCRR register)

        SCRR increases by +16 per 1℃ increase.
        In the case of 36℃, the SCRR value is "1751(25℃) + 11(℃) * 16 = 1927".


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
      SW8.5  : ON
      SW8.6  : OFF
      SW8.7  : ON
      SW8.8  : OFF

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

    2. R_SCI_UART_Open() initialize SCI5 settings.

    3. Start configuring and testing TSU program().

    4. R_TSU_B_ScanStart() is executed and A/D conversion start.

    5. Confirm the completion of A/D conversion using R_TSU_B_StatusGet().

    6. After A/D conversion is completed, read the measurement results using R_TSU_B_Read().

    7. Calculate the temperature from the measurement results.

    - EWARM environment

    1. Connect IAR I-jet to the CN61 (MIPI-20) or CN60 (MIPI-10) connector on evaluation board and start
       EWARM.

    2. Select [File]-[Open Workspace] from the EWARM menu,
       and open "tsu_rzt2h_evk_cr52_0_ep.eww" in the "iar" folder of the project.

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
       - Check the "select root directory" and select tsu_rzt2h_evk_cr52_0_ep and push "Finish".

    3. Generate the code in the Smart Configurator.
       Click "Generate Project Content" under "configuration.xml".

    4. Select the "Build All" item from the "Project" menu to rebuild the project.

    5. While the board and J-Link OB are connected, in [Project Explorer] view,
       right click the node of the project to be debugged and select
       [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6. Press the "Resume" button.
       The program will break at "hal_entry();" in main.c .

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
   If you want to remove the warning mark, after right-clicking "tsu_rzt2h_evk_cr52_0_ep" in
   Project Explorer, it can be deleted by "Index" > "Rebuild".

4. Since this sample program executes RAM, it is prohibited to press the "Reset" button during
   debugging.

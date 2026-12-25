/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    - e²studio environment
      The example project demonstrates Message Queue and Semaphore between tasks and interrupt.
      Message Queue is demonstrated between Tasks and between Task and interrupt. CMT timer periodically
      generates interrupt at 1000msec. For first few seconds, messages are shared between Sender and
      Receiver Tasks and CMT msgq (Message Queue) ISR. Receiver task pends on Message Queue, receives and
      displays message received on J-Link RTT Viewer periodically at 500msec. For next few seconds, Semaphore Task
      waits for semaphore until it is released by CMT sem (semaphore) ISR. CMT sem ISR releases semaphore
      periodically at 1000msec. All the tasks run with equal priority level.

    - EWARM environment
      The example project demonstrates a FreeRTOS task (Blinky Thread) that toggles all available board
      LEDs (LED0) once per second. The start message of the task is displayed on Tera Term.


2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    SEGGER J-Link RTT Viewer: Version 9.70 (e²studio environment)
    Terminal Console Application: Tera Term or a similar application (EWARM environment)


3. Hardware Requirements:
    - Target board
      : RZ/T2H Evaluation board

    - Target Core
      : Cortex-R52 CPU0

    - Boot mode
      : RAM execution

    - Miscellaneous
      : USB Micro-B cable (for J-Link OB)
      : USB Mini-B cable (for serial communication, EWARM environment)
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

    - Use UART data for USB-to-serial conversion (EWARM environment)
      SW8.5  : ON
      SW8.6  : OFF
      SW8.7  : ON
      SW8.8  : OFF

    - Use LED0
      SW8.9  : ON
      SW8.10 : OFF

    - Debugging function selection
      CN62   : Short (When using IAR I-jet, EWARM environment)
             : Open  (When using J-Link OB, e²studio environment)


5. Hardware Connections:
    (1) Connect IAR I-jet to the CN61 (MIPI-20) or CN60 (MIPI-10) connector on evaluation board and to
        the PC for debugging (EWARM environment).
    (2) Connect the CN14 port on evaluation board to the PC using USB Micro-B cable for debugging with
        J-Link OB (e²studio environment).
    (3) Connect the CN34 port on evaluation board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term) (EWARM environment).
    (4) Connect the CN46 port on evaluation board to a power source using a USB Type-C cable for board
        power supply.
    (5) Slide SW16 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.


6. Verifying Operations:
    The details of the operation flow are shown below.

    - e²studio environment

    1. Start the FreeRTOS scheduler. The Sender, Receiver and Semaphore tasks are started.

    2. R_CMT_Open() and R_CMT_Start() start the CMT timer for the Message Queue ISR.

    3. The Sender task and the CMT msgq ISR send messages to the Message Queue.
       The Receiver task receives the messages and displays the data and the sender.

    4. The Semaphore task starts the CMT timer for the semaphore and waits for the semaphore.
       The CMT sem ISR releases the semaphore every 1000 ms.

    5. After the semaphore is acquired, the CMT timer is stopped and the Semaphore task is suspended.

    - EWARM environment

    1. Start the FreeRTOS scheduler. The Blinky Thread is started.

    2. "[FreeRTOS] Blinky task started with 1 LED(s)." is displayed on the terminal software.

    3. The LED0 is toggled by R_BSP_PinToggle(), and vTaskDelay() waits for 1 second.

    4. Repeat step 3 and keep the LED blinking.

    The log is displayed as follows.
      - EWARM environment    : on the terminal software (Tera Term) via CN34 (COM port).
      - e²studio environment : on J-Link RTT Viewer (see Note 2).

    - EWARM environment

    1. Connect IAR I-jet to the CN61 (MIPI-20) or CN60 (MIPI-10) connector on evaluation board and start
       EWARM.

    2. Select [File]-[Open Workspace] from the EWARM menu,
       and open "freertos_rzt2h_evk_cr52_0_ep.eww" in the "iar" folder of the project.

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
       - Check the "select root directory" and select freertos_rzt2h_evk_cr52_0_ep ("e2studio" folder) and push
         "Finish".

    3. Generate the code in the Smart Configurator.
       Click "Generate Project Content" under "configuration.xml".

    4. Select the "Build All" item from the "Project" menu to build the project.

    5. While the board and J-Link OB are connected, in [Project Explorer] view,
       right click the node of the project to be debugged and select
       [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6. Press the "Resume" button.
       The program will break at "hal_entry();" in main.c .

    7. Press the "Resume" button again to execute the application program.

    8. Start J-Link RTT Viewer to observe the log (see Note 2).


Note:
1. (EWARM environment only)
   Set the configuration of Terminal Emulator (Tera Term) as follows:
   Port: is COM port provided by the RZ board.
   Speed: 115200 bps
   Data: 8 bit
   Parity: none
   Stop bits: 1 bit
   Flow control: none

2. (e²studio environment only)
   Segger RTT block address may be needed to download and observe EP operation using a hex file
   with RTT-Viewer.
   RTT Block address for hex file committed in repository are as follows:
   a. e2studio: 0x10180000
   If an EP is modified, compiled, and downloaded please find the block address (for the variable
   in RAM called _SEGGER_RTT) in .map file generated in the build configuration folder (Debug/Release).

3. (e²studio environment only)
   After building the project, the build completes normally, but there are times when warning
   markers such as "Cannot resolve symbol '****'" do not disappear.
   In that case, there is no problem in debugging as it is.
   If you want to remove the warning mark, after right-clicking "freertos_rzt2h_evk_cr52_0_ep" in
   Project Explorer, it can be deleted by "Index" > "Rebuild".

4. Since this sample program executes RAM, it is prohibited to press the "Reset" button during
   debugging.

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
      displays message received on Tera Term periodically at 500msec. For next few seconds, Semaphore Task
      waits for semaphore until it is released by CMT sem (semaphore) ISR. CMT sem ISR releases semaphore
      periodically at 1000msec. All the tasks run with equal priority level.

    - EWARM environment
      The example project demonstrates a FreeRTOS task (Blinky Thread) that toggles all available board
      LEDs (LED2) once per second. The start message of the task is displayed on Tera Term.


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

    3. The LED2 is toggled by R_BSP_PinToggle(), and vTaskDelay() waits for 1 second.

    4. Repeat step 3 and keep the LED blinking.

    The log is displayed on the terminal software (Tera Term) via CN34 (COM port).

    - EWARM environment

    1. Connect IAR I-jet to the CN61 (MIPI-20) or CN60 (MIPI-10) connector on evaluation board and start
       EWARM.

    2. Select [File]-[Open Workspace] from the EWARM menu,
       and open "freertos_rzt2h_evk_ca55_0_ep.eww" in the "iar" folder of the project.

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
       - Check the "select root directory" and select freertos_rzt2h_evk_ca55_0_ep ("e2studio" folder) and push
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
   Speed: 115200 bps
   Data: 8 bit
   Parity: none
   Stop bits: 1 bit
   Flow control: none

2. Since this sample program executes RAM, it is prohibited to press the "Reset" button during
   debugging.

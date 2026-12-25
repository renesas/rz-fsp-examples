/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    [IAR project]
    After debug connection to the RSK board, this sample program outputs a three-phase
    (positive and negative, in total of 6 phases) dead-time PWM waveform by using complementary
    PWM mode of the multi-function timer pulse unit3 (MTU3), MTU3 and MTU4.

    The program outputs complementary PWM with the cycle of the carrier (100 μs) by using MTU3
    and MTU4 and dead time (2 μs). The operating mode is Complementary PWM mode 1 (transferred at crest).
    The clock is PCLKH/4 (= 62.5 MHz), rising edge. The duty ratio is 25%, 50%, and 75% common to all phases.

    Each time SW2 is pushed, the duty ratio is switched by writing the buffer register
    (25% → 50% → 75% → 25% → (repeatedly)).

    When SW1 is pushed, POE3 cuts off the complementary PWM output and the sample program is finished.

    [e² studio project]
    This sample program demonstrates how to generate three-phase complementary PWM (Pulse Width Modulation) signals
    using the Multi-function Timer Pulse Unit 3 (MTU3) and MTU4 on the RZ/T2M microcontroller. The program utilizes
    the MTU3 Three-Phase to configure and control the PWM outputs. The Port Output Enable 3 (POE3) module is used to
    disable all PWM outputs, effectively stopping the program.

    The main goal is to output six PWM signals (3 positive-phase and 3 negative-phase) with a carrier cycle of 100μs
    and a dead-time of 2 μs between complementary pairs. The duty cycle of the PWM signals can be dynamically changed
    to 25%, 50%, or 75% by pressing SW2. Additionally, SW1 triggers POE3 to disable all PWM outputs.
    Any API/event failure message is displayed via RTT Viewer.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    SEGGER J-Link RTT Viewer: Version 9.70 (e² studio project)
    Terminal Console Application: Tera Term or a similar application (IAR project)

3. Hardware Requirements:
    -   Target board
        : Renesas Starter Kit+ for RZ/T2M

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
    -   External flash memory must be blank to start this sample program (RAM execution).
        NOR flash memory on this board is blank, so set the operating mode switch for 16-bit bus boot mode (NOR flash).
        SW4.1 : ON
        SW4.2 : OFF
        SW4.3 : ON
        SW4.4 : ON

    -   This sample program runs on TCM and CPU frequency is set to 800MHz in the start up process.
        Therefore, the following settings (MDW = 1) are required.
        SW4.5 : OFF

    -   USE MTU3, MTU4(JA2-A)
        Destination Selection JA2-A.14:
        SW5.3  : OFF
        SW5.4  : ON

        Destination Selection JA2-A.15:
        SW5.5  : OFF
        SW5.6  : OFF
        SW5.7  : ON

        Destination Selection JA2-A.13:
        SW5.8  : OFF
        SW5.9  : OFF
        SW5.10 : ON

        Destination Selection JA2-A.16:
        SW6.5  : ON
        SW6.6  : OFF

        Destination Selection JA2-A.18:
        SW6.7  : ON
        SW6.8  : OFF

        SW6.1  : ON

    -   Jumper Setting
        J9    : Jumper 1-2 short (When using I-jet)
              : Jumper 1-2 open (When using J-Link OB)

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   MTU3 complementary PWM output pins (JA2-A)
        JA2-A.13 : MTIOC3B (M1_UP)
        JA2-A.14 : MTIOC3D (M1_UN)
        JA2-A.15 : MTIOC4A (M1_VP)
        JA2-A.16 : MTIOC4C (M1_VN)
        JA2-A.17 : MTIOC4B (M1_WP)
        JA2-A.18 : MTIOC4D (M1_WN)

6. Verifying Operations:
    The details of the operation flow are shown below.

    1. Run the application program. The sample program makes the initial settings of the
       multi-function timer pulse unit3 (MTU3), and then outputs complementary PWM signals.
       PWM output is three phases for positive and negative (in total of 6), cycle of the
       carrier (100 μs), dead time (2 μs).

    2. Each time SW2 is pushed, the duty ratio is switched by writing the buffer register
       (25% → 50% → 75% → 25% → (repeatedly)).

    3. When SW1 is pushed, POE3 cuts off the complementary PWM output and the sample program is finished.

    - EWARM environment

    1. Connect the debugger (I-jet) and start EWARM.

    2. Open the sample project "mtu3_poe3_rzt2m_rsk_ep.eww".

    3. Start the Smart Configurator from [Tools].
      - The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text          : "FSP Smart Configurator"
        Command            : "$RASC_EXE_PATH$"
        Argument           : "--compiler IAR configuration.xml"
        Initial Directory  : "$PROJ_DIR$"

      - Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4. Generate the code in the Smart Configurator.

    5. Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    6. While the board and I-jet are connected, select [Project] - [Download and Debug].

    7. Select [Debug] - [Go] to execute the application program.

    - e² studio environment

    1. Connect the debugger (J-Link OB) and start e² studio.

    2. Import the sample project.
      - Select "File" -> "Import" -> General "Existing Projects into Workspace" from e² studio
        toolbar.
      - Check the "select root directory" and select mtu3_poe3_rzt2m_rsk_ep.
      - Make sure that only one [Projects] checkbox is selected, and push "Finish".

    3. Generate the code in the Smart Configurator.
       Click "Generate Project Content" under "configuration.xml".

    4. Select the "Build All" item from the "Project" menu to rebuild the project.

    5. While the board and J-Link OB are connected, select [Run] - [Debug Configurations].
       Select [Renesas GDB Hardware Debugging] - [mtu3_poe3_rzt2m_rsk_ep Debug_Flat].
       The program will break at "system_init();" in startup.c.

    6. Press the "Resume" button.
       The program will break at "main();" in main.c.

    7. Press the "Resume" button again to execute the application program.

    The e² studio project uses the SEGGER J-Link RTT Viewer as its console. Open the RTT Viewer while the program
    is running, then follow the messages and the menu of the program.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows (IAR project):
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  (e² studio environment only)
    After building the project, the build completes normally, but there are times when warning
    markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "mtu3_poe3_rzt2m_rsk_ep"
    in Project Explorer, it can be deleted by "Index" > "Rebuild".

3.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

4.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

5.  (e² studio project only)
    SEGGER RTT block address may be needed to download and observe EP operation using a hex file with RTT Viewer.
    RTT block address for the hex file committed in the repository is as follows:
        e2studio: 0x30180000
    If an EP is modified, compiled, and downloaded, please find the block address (for the variable in RAM called
    _SEGGER_RTT) in the .map file generated in the build configuration folder (Debug/Release).

6.  For details of the IAR project, refer to "mtu3_poe3_iar_notes.md".
    For details of the e² studio project, refer to "mtu3_poe3_e2studio_notes.md".

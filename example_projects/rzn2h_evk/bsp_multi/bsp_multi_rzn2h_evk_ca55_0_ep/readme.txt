/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This example project demonstrates the on-board LEDs using BSP APIs on multi-core CA55 Core0, CA55 Core1,
    CA55 Core2, CA55 Core3, CR52 CPU0, and CR52 CPU1. Once started, each core will toggle each LED periodically 
    using CMT timer. Any API/event failure message is displayed.

    The details of the operation flow for each core are as follows.
    --------------------------------------------------------------------------------------------
    | Core       | CA55 Core0 | CA55 Core1 | CA55 Core2 | CA55 Core3 | CR52 CPU0  | CR52 CPU1  |
    |------------|------------|------------|------------|------------|------------|------------|
    | CMT n[ch]  | 0          | 1          | 2          | 3          | 4          | 5          |
    |------------|------------|------------|------------|------------|------------|------------|
    | LEDn       | LED3       | LED4       | LED5       | LED6       | LED7       | LED8       |
    --------------------------------------------------------------------------------------------

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM A-Profile (AArch64 bare-metal): Version 13.2 rel1
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    RZ supported boards: RZ/N2H-EVK.
    1 x RZ board.
    1 x USB Type-C cable.
    1 x USB Micro-B cable.
    1 x USB Mini-B cable.

4. Hardware Configurations:
    (1) Boot Mode:
        xSPI1 boot mode (x1 boot serial flash).

    (2) Target Core: Cortex-A55 Core0.

    (3) Set for DIP switches and jumpers as follow.
        - Boot mode switch:
          DSW3.1 : ON
          DSW3.2 : OFF
          DSW3.3 : ON

        - CPU0 ATCM wait cycle = 1 wait cycle
          DSW3.4 : OFF

        - Use user LEDs
          DSW15.8 : OFF
          DSW15.9 : OFF
          DSW15.10: ON

          DSW18.1 : ON
          DSW18.2 : OFF
          DSW18.3 : ON
          DSW18.4 : OFF
          DSW18.5 : ON
          DSW18.6 : OFF
          DSW18.7 : ON
          DSW18.8 : OFF
          DSW18.9 : ON
          DSW18.10: OFF

          DSW19.3 : OFF
          DSW19.4 : ON

        - Use UART data for USB-to-serial conversion
          DSW9.1 : ON
          DSW9.2 : OFF
          DSW9.3 : ON
          DSW9.4 : OFF

5. Hardware Connections:
    (1) Connect the CN26 port on evaluation board to the PC using USB Micro-B cable for debugging.
    (2) Connect the CN27 port on evaluation board to the PC using USB Mini-B cable for Termimal Emulator.
    (3) Connect the CN13 port on evaluation board to a 15V power source using a USB Type-C cable for board power supply.
    (4) Slide SW1 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.

6. Limitations:
    When using J-link OB on the EVK board to debug on e2 studio, the number of cores for multi-core debugging is limited to 5 cores.
    When using J-Link OB on the EVK board to debug on IAR EWARM, the number of simultaneous multicore debug sessions is limited to 5.
    Since this project has 6 cores, IAR EWARM debugging must be done in 2 groups (see section 3).

Note:
1. To debug project on IDE, should import all projects and build projects in the following order:
    [1] bsp_multi_rzn2h_evk_ca55_0_ep
    [2] bsp_multi_rzn2h_evk_ca55_1_ep
    [3] bsp_multi_rzn2h_evk_ca55_2_ep
    [4] bsp_multi_rzn2h_evk_ca55_3_ep
    [5] bsp_multi_rzn2h_evk_cr52_0_ep
    [6] bsp_multi_rzn2h_evk_cr52_1_ep

2. e2studio environment: Follow steps 1 to 3 to start debugging the project and run the example project in the following order:
    [1] bsp_multi_rzn2h_evk_ca55_0_ep
    [2] bsp_multi_rzn2h_evk_ca55_1_ep
    [3] bsp_multi_rzn2h_evk_ca55_2_ep
    [4] bsp_multi_rzn2h_evk_ca55_3_ep
    [5] bsp_multi_rzn2h_evk_cr52_0_ep
    [6] bsp_multi_rzn2h_evk_cr52_1_ep

    Step 1. Right-click the project in the [Project Explorer] view and select [Debug] > [Renesas DBG Hardware Debugging].
        After starting to debug the project, the program breaks at the first code of "system_init" in "startup_core.c".
        - If the message "A Renesas GDB debug session is already active" appears, select [No].
        - If the message "Proceed with launch?" appears, select [Yes].

    Step 2. Click the [Resume] button to restart debugging.
        In the project, the program breaks at "hal_entry()" in "main.c".

    Step 3. Press the "Resume" button again to execute the application program.

3. IAR EWARM environment:
    Since this project has 6 cores, debugging must be done in 2 groups, as described below:
    - Group A: CA55 cluster (4 cores: ca55_0, ca55_1, ca55_2, ca55_3).
    - Group B: CA55 primary + CR52 pair (3 cores: ca55_0, cr52_0, cr52_1).

    Required project settings before debugging (all 6 projects already have these applied):
    -   Debugger > Setup: "Run to" is unchecked for all 6 projects (required for multicore debugging; debugging
        must stop at "system_init" in "startup_core.c", not jump directly to "main").
    -   Debugger > Setup > Reset strategy: "Software" for all secondary projects (ca55_1, ca55_2, ca55_3,
        cr52_0, cr52_1). The primary project of each group (whichever project you start debugging from) may
        use either Hardware or Software; this does not affect the result.
    -   bsp_multi_rzn2h_evk_cr52_1_ep only:
        - Debugger > Setup: "Use macro file(s)" is checked, with "$PROJ_DIR$\script\initialization_TCM.mac"
          added (clears ATCM/BTCM to 0 before download).
        - Debugger > Extra Options: "--macro_param cpu1_enable=1" is added to the command line options.
        These 2 settings are required only for CR52 CPU1 and are already configured in the committed project.

    Group A - CA55 cluster (4 cores: ca55_0, ca55_1, ca55_2, ca55_3):
    1.  Open "bsp_multi_rzn2h_evk_ca55_0_ep.eww" (primary project for both groups) in IAR EWARM. Close any
        other bsp_multi workspace that may be opened.
    2.  Click Project > Options > Debugger > Multicore.
        Set Asymmetric multicore to "Advanced", Session configuration:
        "$PROJ_DIR$\multicore_setup_ca55_group.xml"
    3.  Click Project > Rebuild All.
    4.  Click Project > Download and Debug.
        - The debug session windows for all secondary projects (ca55_1, ca55_2, ca55_3) open automatically
          at this point, each on its own tab.
    5.  On the ca55_0 tab, click Go (this runs ca55_0 up to "hal_entry").
    6.  Switch to the ca55_1 tab and click Go. Repeat for ca55_2 and ca55_3.
        - Each core toggles its own LED independently once running (see the CMT/LED table in section 1).

    Group B - CA55 primary + CR52 pair (3 cores: ca55_0, cr52_0, cr52_1):
    1.  Open "bsp_multi_rzn2h_evk_ca55_0_ep.eww" (primary project for both groups) in IAR EWARM. Close any
        other bsp_multi workspace that may be opened.
    2.  Click Project > Options > Debugger > Multicore.
        Set Asymmetric multicore to "Advanced", Session configuration:
        "$PROJ_DIR$\multicore_setup_cr52_group.xml"
    3.  Click Project > Rebuild All.
    4.  Click Project > Download and Debug.
        - The debug session windows for the secondary projects (cr52_0, cr52_1) open automatically at this
          point, each on its own tab.
    5.  On the ca55_0 tab, click Go (this runs ca55_0 up to "hal_entry").
    6.  Switch to the cr52_0 tab and click Go, then the cr52_1 tab and click Go.
        - Each core toggles its own LED independently once running.

    Exiting a session: stopping the debugger on any one project (primary or secondary) automatically stops
    all other projects in that group.

4. Re-debugging after a code change (IAR EWARM):
    1.  Click Project > Options > Debugger > Multicore and set Asymmetric multicore to "Disabled".
    2.  Rebuild each of the 3 or 4 projects involved, in the same order used to create them
        (ca55_0 -> ca55_1 -> ca55_2 -> ca55_3 -> cr52_0 -> cr52_1).
    3.  Re-enable Asymmetric multicore ("Advanced" + the same session configuration file) on ca55_0 and repeat
        the Group A or Group B debug steps above. Do not build a single project out of this order while
        Asymmetric multicore is enabled.

5. Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none


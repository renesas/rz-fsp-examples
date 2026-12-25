RZ/T2M Group Dual Core Sample Program

# Introduction

This application note describes the Dual Core sample program installed in the RZ/T2M group microcontroller.

**Target Devices:** RZ/T2M Group

When applying the sample program covered in this application note to another microcomputer,
modify the program according to the specifications for the target microcomputer and conduct
an extensive evaluation of the modified program.

# 1. Specifications

Table 1-1 shows peripheral functions and applications, and Figure 1-1 shows the operating environment.

Table 1-1 Peripheral Functions and Applications

| Peripheral Function          | Application                                                        |
| ---------------------------- | ------------------------------------------------------------------ |
| RAM                          | The shared memory area and memory area for the program of the CPU1 |
| General-purpose output ports | Pins which control switching the LEDs on and off                   |

Figure 1-1 Operating Environment

![Operating_Environment.png](./images/Operating_Environment.png)

## 1.1 Switch Setting

### RAM execution

SW4

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | ON  | ON  | OFF | OFF | OFF | OFF |

SW5

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | OFF | OFF | OFF | OFF | OFF | OFF | OFF | OFF | OFF |

SW6

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | OFF | ON  | OFF | OFF | OFF | OFF | OFF | OFF | OFF |

### xSPI0 boot mode (x1 boot serial flash)

SW4

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | ON  | ON  | ON  | OFF | OFF | OFF | OFF |

SW5

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | OFF | OFF | OFF | OFF | OFF | OFF | OFF | OFF | OFF |

SW6

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | OFF | ON  | OFF | OFF | OFF | OFF | OFF | OFF | OFF |

### 16-bit bus boot mode (NOR flash)

SW4

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | ON  | ON  | OFF | OFF | OFF | OFF |

SW5

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | OFF | OFF | OFF | OFF | OFF | OFF | OFF | OFF | OFF |

SW6

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | ON  | OFF | OFF | OFF | OFF | OFF | OFF | OFF |

## 1.2 Jumper Setting

Table 1-2 Renesas Starter Kit+ for RZ/T2M jumper setting

| No  | Jumper number | Setting                                |
| --- | ------------- | -------------------------------------- |
| 1   | CN8           | Jumper 2-3 short                       |
| 2   | CN17          | Jumper 2-3 short                       |
| 3   | J9            | Jumper 1-2 short (When using I-jet)    |
|     |               | Jumper 1-2 open (When using J-Link OB) |

# 2. Operating Environment

The sample code covered in this application note is for the environment below.

Table 2-1 Operating Environment

| Item                               | Description                                                                                                                                                              |
| ---------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| Board                              | Renesas Starter Kit+ for RZ/T2M                                                                                                                                          |
| Microcomputer                      | RZ/T2M Group                                                                                                                                                             |
| Operating frequency                | CPU0: 800 MHz (Arm® Cortex®-R52), CPU1: 800 MHz (Arm® Cortex®-R52)                                                                                                       |
| Operating voltage                  | 3.3 V / 1.8 V / 1.1 V                                                                                                                                                    |
| Integrated development environment | Manufactured by IAR Systems: Embedded Workbench for ARM 9.60.3 + patch (Smart Configurator + RZ_FSP_Packs_v4.3.0); Manufactured by RENESAS: e²studio_2026-10 with RZ FSP |
| Toolchain version                  | GNU ARM Embedded: 13.3.1 arm-13-24                                                                                                                                       |
| Emulator                           | Manufactured by IAR Systems: I-jet; Manufactured by SEGGER: J-Link Base Ver.11.0                                                                                         |
| Flexible Software Package (FSP)    | RZ FSP version 4.3.0                                                                                                                                                     |

# 3. Peripheral Functions

RAM and general-purpose output ports are described in the RZ/T2M Group User's Manual.

# 4. Hardware

## 4.1 Hardware Configuration

Figure 4-1 shows the hardware configuration.

Figure 4-1 Hardware Configuration

![Hardware_Configuration.png](./images/Hardware_Configuration.png)

## 4.2 Pins

Table 4-1 shows the pins and functions.

Table 4-1 Pins and Functions

| Pin name | Input / Output | Function  |
| -------- | -------------- | --------- |
| P19_6    | Output         | User LED0 |
| P19_4    | Output         | User LED1 |
| P20_0    | Output         | User LED2 |
| P23_4    | Output         | User LED3 |

# 5. Software

## 5.1 Operation Outline

The sample program, the LED is controlled by the dual cores of CPU0 and CPU1. After the power is turned on, the program
on the CPU0 side makes initial settings, copies the program code for CPU1 from the external flash
memory to the RAM, and releases the reset of CPU1. In the RAM execution version, the debugger downloads the program of
CPU1 to the RAM and starts CPU1.
The program on the CPU1 side performs initial settings after software reset is released, and controls
LED2 and LED3.

Figure 5-1 shows an overview of the operation of the program.

Figure 5-1 Operation Outline

![Operation_Outline.png](./images/Operation_Outline.png)

## 5.2 System Block Diagram

Figure 5-2 shows the software configuration of this sample program.

Figure 5-2 Software Configuration

![Software_Configuration.png](./images/Software_Configuration.png)

## 5.3 Application

Table 5-1 shows the constants. Please refer to
"RZ Flexible Software Package Documentation" for the function details.

Table 5-1 Constants

| Function              | Description                                                |
| --------------------- | ---------------------------------------------------------- |
| `R_BSP_PinClear`      | Clear the output level of the pin in the specified region  |
| `R_BSP_PinToggle`     | Toggle the output level of the pin in the specified region |
| `R_BSP_SoftwareDelay` | wait any time                                              |

## 5.4 Main function (hal_entry)

Figure 5-3 shows the flowchart of the main function (`hal_entry`) of CPU0 and CPU1.

![flowchart.png](./images/flowchart.png)

# 6. Project creation procedure for development environment

This section describes the project settings when creating the Dual Core projects in each development
environment. In the case, two projects with different settings must be created. The CR52 CPU0 core project
that starts first is called the primary project and the CR52 CPU1 core project is called the secondary project.

Note for Dual Core projects:

-   The primary project and the secondary project should be created in a same workspace.
-   The secondary project should be created after the primary project is created and built the primary project.

For details on how to install and use tools, refer to  Sections 4, 5, 6, and 8.1 of the document 
"Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

## 6.1 EWARM from IAR systems

1.  Start the FSP Smart Configurator.
    FSP Smart Configurator is installed in the following path as default.
    For RZ/T series, it is installed in `C:\Renesas\rz\sc_vYYYY-MM_fsp_vX.X.X\eclipse\rasc.exe`
2.  Select the [File] - [New] - [FSP Project...]
3.  Enter the project folder and project name of the primary project.
    -   Project name
        -   In case of RAM execution
            -   `bsp_dual_ram_execution_rzt2m_rsk_0_ep`
        -   In case of Flash Boot Mode (NOR Flash boot)
            -   `bsp_dual_nor_boot_rzt2m_rsk_0_ep`
        -   In case of Flash Boot Mode (xSPI0 boot)
            -   `bsp_dual_xspi0_boot_rzt2m_rsk_0_ep`
4.  Select Device and Tools.
    -   Board
        -   In case of RAM execution
            -   `RSK + RZT2M (RAM execution without flash memory)`
        -   In case of Flash Boot Mode (NOR Flash boot)
            -   `RSK + RZT2M (16-bit bus NOR flash boot mode)`
        -   In case of Flash Boot Mode (xSPI0 boot)
            -   `RSK + RZT2M (xSPI0 x1 boot mode)`
    -   Core
        -   `CR52_0`
    -   IDE Project Type
        -   `IAR EWARM`
5.  Select [No RTOS].
6.  Select Project Template.
    Check "Bare Metal - Blinky".
7.  Open primary project.
    Start EWARM and select [File] - [Open Workspace...].
    Select the newly created `bsp_dual_xxxx_xxxx_rzt2m_rsk_0_ep.eww`.
8.  Change the primary project options setting.
    Click [Debugger] - [Setup].
    Uncheck [Run to].
9.  Only in case of NOR Flash Boot Mode and xSPI0 Boot Mode:
    Edit the project file.
    Add the `#if 1` block to `src/hal_entry.c` as shown below.
    ```c
    BSP_ATTRIBUTE_STACKLESS void R_BSP_WarmStart_StackLess (void) 
    { 
        /* The very beginning of the startup process. */ 
    #if 1 // Software loops are only needed when debugging. 
        __asm volatile ( 
            "   mov   r0, #0                          \n" 
            "   movw  r1, #0x68bf                     \n" 
            "   movt  r1, #0x478                      \n" 
            "software_loop:                           \n" 
            "   adds  r0, #1                          \n" 
            "   cmp   r0, r1                          \n" 
            "   bne   software_loop                   \n" 
            ::: "memory"); 
    #endif 
        /* Do not delete. Required to return to system_init. */ 
    #if (0 == BSP_LP64_SUPPORT) 
        __asm volatile ("BX lr"); 
    ```
10. Build primary project.
    Select [Project] - [Rebuild All].
11. Close primary project.
12. Create a new secondary project.
    Please name the project `bsp_dual_xxxx_xxxx_rzt2m_rsk_1_ep`, Core is `CR52_1` and proceed in the same way from step 1 to step 4.
13. Select Existing Smart Bundle.
    Smart Bundles
    `bsp_dual_xxxx_xxxx_rzt2m_rsk_0_ep.sbd`.
14. Configure the rest of secondary project.
    Make settings similar to step 5 and step 6.
15. Open secondary project.
    Start EWARM and select [File] - [Open Workspace...].
    Select the newly created `bsp_dual_xxxx_xxxx_rzt2m_rsk_1_ep.eww`.
16. Change the secondary project options setting.
    -   Make settings similar to step 8.
    -   Click [Project] - [Options...] - [Debugger] - [Extra Options].
    -   Add [--macro_param cpu1_enable=1].
    -   Click [I-jet] - [Setup].
    -   Select "Software".

    Only in case of NOR Flash Boot Mode and xSPI0 Boot Mode:
    Select [Build Actions] - [Build Actions Configuration] - [New] and set it as follows.
    -   Command line:
        ```
        ielftool --bin-multi=0x0-0x7FFFF;0x102000-0x10FFFF;__region_CACHE_start__-__region_CACHE_end__;__region_NONCACHE_INIT_start__-__region_NONCACHE_INIT_end__ $TARGET_BPATH$.out $TARGET_BPATH$.bin
        ```
    -   Build order: Run after linking

17. Build secondary project.
    Select [Project] - [Rebuild All].
18. Change the primary project options setting.
    Start EWARM and select [File] - [Open Workspace...].
    Select the CPU0 workspace `bsp_dual_xxxx_xxxx_rzt2m_rsk_0_ep.eww`.
    Click [Project] - [Options...] - [Debugger] - [Multicore].
    Set the following contents in Asymmetric multicore.
    -   Check "Simple"
    -   Partner workspace:
        -   `$PROJ_DIR$\..\..\bsp_dual_xxxx_xxxx_rzt2m_rsk_1_ep\iar\bsp_dual_xxxx_xxxx_rzt2m_rsk_1_ep.eww`
    -   Partner project: `bsp_dual_xxxx_xxxx_rzt2m_rsk_1_ep`
    -   Partner configuration: `Debug`

    Only in case of NOR Flash Boot Mode and xSPI0 Boot Mode:
    Click [Linker] - [Input].
    Set the following contents:
    -   Keep symbols (one per line): `SECONDARY`
    -   File:
        -   `$PROJ_DIR$\..\..\bsp_dual_xxxx_xxxx_rzt2m_rsk_1_ep\iar\Debug\Exe\bsp_dual_xxxx_xxxx_rzt2m_rsk_1_ep-0x10000000.bin`
    -   Symbol: `SECONDARY`
    -   Section: `SECONDARY`
    -   Align: `8`
19. Build primary project.
    Select [Project] - [Rebuild All].

## 6.2 e2 studio from RENESAS

1.  In e2 studio, click [File] - [New] - [C/C++ Project].
2.  Select [Renesas RZ] - [Renesas RZ/T C/C++ FSP Project] and click [Next].
3.  Enter the project name of the primary project.
    -   Project name
        -   In case of RAM execution
            -   `bsp_dual_ram_execution_rzt2m_rsk_0_ep`
        -   In case of Flash Boot Mode (NOR Flash boot)
            -   `bsp_dual_nor_boot_rzt2m_rsk_0_ep`
        -   In case of Flash Boot Mode (xSPI0 boot)
            -   `bsp_dual_xspi0_boot_rzt2m_rsk_0_ep`
4.  Select Device and Tools.
    -   Board
        -   In case of RAM execution
            -   `RSK + RZT2M (RAM execution without flash memory)`
        -   In case of Flash Boot Mode (NOR Flash boot)
            -   `RSK + RZT2M (16-bit bus NOR flash boot mode)`
        -   In case of Flash Boot Mode (xSPI0 boot)
            -   `RSK + RZT2M (xSPI0 x1 boot mode)`
    -   Core
        -   `CR52_0`
    -   Toolchains
        -   `GNU ARM Embedded (13.3.1.arm-13-24)`
    -   Debugger
        -   `J-Link ARM`
5.  Select Build Artifact and RTOS.
    -   Build Artifact Selection
        -   `Executable`
    -   RTOS Selection
        -   `No RTOS`
6.  Select Project Template.
    Check "Bare Metal - Blinky".
7.  Only in case of NOR Flash Boot Mode and xSPI0 Boot Mode:
    Edit the project file.
    Add the `#if 1` block to `src/hal_entry.c` as shown below.
    ```c
    BSP_ATTRIBUTE_STACKLESS void R_BSP_WarmStart_StackLess (void) 
    { 
        /* The very beginning of the startup process. */ 
    #if 1 // Software loops are only needed when debugging. 
        __asm volatile ( 
            "   mov   r0, #0                          \n" 
            "   movw  r1, #0x68bf                     \n" 
            "   movt  r1, #0x478                      \n" 
            "software_loop:                           \n" 
            "   adds  r0, #1                          \n" 
            "   cmp   r0, r1                          \n" 
            "   bne   software_loop                   \n" 
            ::: "memory"); 
    #endif 
        /* Do not delete. Required to return to system_init. */ 
    #if (0 == BSP_LP64_SUPPORT) 
        __asm volatile ("BX lr"); 
    ```
8.  Build primary project.
    Right click on primary project and select [Build Project].
9.  Create a new secondary project.
    Please name the project `bsp_dual_xxxx_xxxx_rzt2m_rsk_1_ep`, Core is `CR52_1` and proceed in the same way from step 1 to step 4.
10. Select Preceding Project.
    Check Preceding Project: `bsp_dual_xxxx_xxxx_rzt2m_rsk_0_ep`.
11. Configure the rest of secondary project.
    Make settings similar to step 5 and step 6.
12. Build secondary project.
    Right click on secondary project and select [Build Project].
13. Only in case of NOR Flash Boot Mode and xSPI0 Boot Mode:
    Change the primary project options setting.
    Right click on primary project and select [Properties].
    Click [C/C++ Build] - [Settings] - [Tool Settings] - [Cross ARM C Linker] - [Miscellaneous].
    Set a file pass of secondary_CR52.o in the secondary project to Other objects:
    -   `${workspace_loc:/bsp_dual_xxxx_xxxx_rzt2m_rsk_1_ep/Debug/secondary_CR52.o}`
    Click Apply and Close.
14. Build primary project.
    Right click on primary project and select [Build Project].
15. Only in case of RAM execution:
    Change debug configuration of primary project.
    Right click on primary project and select [Debug As] - [Debug Configurations...].
    Click [bsp_dual_xxxx_xxxx_rzt2m_rsk_0_ep Debug_Flat] - [Debugger] - [Connection Settings].
    -   Reset at the beginning of connection: `Yes`
    -   Reset after download: `No`
    -   Set CPSR(5bit) after download: `Yes`
    Click [Apply].
    Click [Close].

# 7. Debugging procedure for development environment

This section describes the procedure for debugging this sample program in each development environment.

Note:

1.  Do not press the reset button on the RSK board during debugging.
2.  In NOR flash boot mode and xSPI0 boot mode, debugging may fail if data is written to the external flash memory. In that case, erase the external flash memory before debugging.

## 7.1 EWARM from IAR systems

### 7.1.1 In case of RAM execution

1.  Start EWARM, specify `bsp_dual_ram_execution_rzt2m_rsk_0_ep.eww` on the [File] - [Open Workspace...] screen, and start the CPU0 project in the project folder.
2.  If you have not registered the "FSP Smart Configurator" in advance, register it at [Tools] - [Configure Tools]. If you have already registered, proceed to step 3.
    Enter the following information in [Tools] - [Configure Tools] and select [New].
    -   Menu Text: `FSP Smart Configurator`
    -   Command: `$RASC_EXE_PATH$`
    -   Argument: `--compiler IAR configuration.xml`
    -   Initial Directory: `$PROJ_DIR$`
    
    Specify the absolute installation path of [rasc.exe] in `RASC_EXE_PATH` in [buildinfo.ipcf].
3.  Launch the "FSP Smart Configurator" from [Tools] - [FSP Smart Configurator] and select [Generate Project Content] to generate code.
4.  Select [Project] - [Rebuild All] to rebuild the project for CPU0. After the rebuild is complete, close the CPU0 project.
5.  Rebuild the project for CPU1 (`bsp_dual_ram_execution_rzt2m_rsk_1_ep`) in the same way as steps 1 to 4. After the rebuild is complete, close the CPU1 project.
6.  Launch the CPU0 project. Select [Project] - [Rebuild All] to rebuild the project for CPU0 again.
7.  Select [Project] - [Download and Debug] while the RSK board and I-jet are connected.
    When you start debugging the CPU0 project, the CPU1 project automatically starts, and debugging of the CPU1 project also starts.
    For the CPU0 project and the CPU1 project, the program breaks at "system_init()" in "startup_core".
8.  Click the [Go] button for the CPU0 project to resume debugging. After restarting debugging, LED0 and LED1 on the RSK board start blinking.
9.  Click the [Go] button for the CPU1 project to resume debugging. After restarting debugging, LED2 and LED3 on the RSK board start blinking.
10. Click the [Stop Debugging] button in the CPU0 project to stop the program. After stopping the CPU0 program, the CPU1 project will automatically close.

### 7.1.2 In case of NOR Flash Boot Mode and xSPI0 Boot Mode

1.  Start EWARM, specify `bsp_dual_xxxx_xxxx_rzt2m_rsk_0_ep.eww` on the [File] - [Open Workspace...] screen, and start the CPU0 project in the project folder.
2.  Launch the "FSP Smart Configurator" from [Tools] - [FSP Smart Configurator] and select [Generate Project Content] to generate code.
3.  Select [Project] - [Rebuild All] to rebuild the project for CPU0. After the rebuild is complete, close the CPU0 project.
4.  Rebuild the CPU1 project (`bsp_dual_xxxx_xxxx_rzt2m_rsk_1_ep`) in the same way as steps 1 to 3. After the rebuild is complete, close the CPU1 project.
5.  Launch the CPU0 project. Select [Project] - [Rebuild All] to rebuild the project for CPU0 again.
6.  Select "Disable" from [Project] - [Options...] - [Debugger] - [Multicore].
7.  With the RSK board and I-jet connected, select `bsp_dual_xxxx_xxxx_rzt2m_rsk_0_ep.out` in [Project] - [Download] - [Download file...].
8.  Select "Simple" from [Project] - [Options...] - [Debugger] - [Multicore].
9.  Select [Project] - [Debug without Downloading]. When you start debugging the CPU0 project, the CPU1 project automatically starts, and debugging of the CPU1 project also starts. At this time, LED0 and LED1 on the RSK board start blinking.
10. Click the [Stop Debugging] button in the CPU0 project to stop the program. After stopping the CPU0 program, the CPU1 project will automatically close.

## 7.2 e2 studio from RENESAS

### 7.2.1 In case of RAM execution

1.  Launch e2 studio and import the sample project. Select [File] - [Import] - [General] - [Existing Project into Workspace] - [Next].
    Check [Select root directory:], select `bsp_dual_ram_execution_rzt2m_rsk_0_ep and bsp_dual_ram_execution_rzt2m_rsk_1_ep`.
    Press [Finish].
2.  Double-click `configuration.xml` from the CPU0 project to start FSP Smart Configurator. Select [Generate Project Content] to generate code.
3.  Right-click the CPU0 project to be debugged in the [Project Explorer] view. Select [Build Project] and build the CPU0 project.
4.  Double-click "configuration.xml" from the CPU1 project to start FSP Smart Configurator. Select [Generate Project Content] to generate code.
5.  Right-click the CPU1 project to be debugged in the [Project Explorer] view. Select [Build Project] and build the CPU1 project.
6.  Right-click the CPU0 project to be debugged in the [Project Explorer] view. Select [Build Project] and build the CPU0 project again.
7.  With the RSK board and J-LINK connected, right-click on the CPU0 project to debug in the [Project Explorer] view. Select [Debug As] - [Renesas GDB Hardware Debugging]. After starting to debug the CPU0 project, the program breaks at the first code of "system_init" in "startup_core.c".
8.  Click the [Resume] button to restart debugging. In the CPU0 project, the program breaks at "main()" in "main.c".
9.  Right-click the CPU1 project to be debugged in the [Project Explorer] view. Select [Debug As] - [Renesas GDB Hardware Debugging]. A message "A Renesas GDB debug session is already active" will be displayed, so select [No].
10. A message "Proceed with launch?" will be displayed, so select [Yes].
11. In the [Debug] view, you can check the threads of the CPU0 and CPU1 projects. Click "system_init() at startup.c:X 0xXXXXXXXX" in Thread of CPU1 to switch to the debug screen of CPU1. In the CPU1 project, the program breaks at the first code of "system_init" in "startup_core.c".
12. Click the [Resume] button to restart debugging. In the CPU1 project, the program breaks at "main()" in "main.c".
13. Click the [Resume] button again to resume debugging. After restarting debugging, LED2 and LED3 on the RSK board start blinking.
14. For RAM execution, click "main() at main.c:X 0xXXXXXXXX" in Thread in the CPU0 project in the [Debug] view to switch to the debug screen for CPU0. Click the [Resume] button to resume debugging. After restarting debugging, LED0 and LED1 on the RSK board start blinking.
15. Click the [Terminate] button to stop the CPU0 project program.
16. Click "Thread #1 1 (single core) [core:0] (Running)" in Thread in the CPU1 project to switch to the CPU1 debug screen. Click the [Terminate] button to stop the CPU1 project program.

### 7.2.2 In case of NOR Flash Boot Mode and xSPI0 Boot Mode

1.  Launch e2 studio and import the sample project. Select [File] - [Import] - [General] - [Existing Project into Workspace] - [Next].
    Check [Select root directory:], select `bsp_dual_xxxx_xxxx_rzt2m_rsk_0_ep and bsp_dual_xxxx_xxxx_rzt2m_rsk_1_ep`.
    Press [Finish].
2.  Double-click "configuration.xml" from the CPU0 project to start FSP Smart Configurator. Select [Generate Project Content] to generate code.
3.  Right-click the CPU0 project to be debugged in the [Project Explorer] view. Select [Build Project] and build the CPU0 project.
4.  Double-click "configuration.xml" from the CPU1 project to start FSP Smart Configurator. Select [Generate Project Content] to generate code.
5.  Right-click the CPU1 project to be debugged in the [Project Explorer] view. Select [Build Project] and build the CPU1 project.
6.  Select [Project] - [Build All] to build the project. The CPU0 and CPU1 projects will be built automatically.
7.  With the RSK board and J-LINK connected, right-click on the CPU0 project to debug in the [Project Explorer] view. Select [Debug As] - [Renesas GDB Hardware Debugging]. For NOR flash boot mode and xSPI0 boot mode, both CPU0 and CPU1 project binaries are downloaded to the device. After starting to debug the CPU0 project, the program breaks at the first code of "system_init" in "startup_core.c".
8.  Click the [Resume] button to restart debugging. In the CPU0 project, the program breaks at "main()" in "main.c". At this time, LED2 and LED3 on the RSK board start blinking.
9.  Click the [Resume] button again to resume debugging. After restarting debugging, LED0 and LED1 on the RSK board start blinking.
10. Click the [Terminate] button to stop the CPU0 project program.

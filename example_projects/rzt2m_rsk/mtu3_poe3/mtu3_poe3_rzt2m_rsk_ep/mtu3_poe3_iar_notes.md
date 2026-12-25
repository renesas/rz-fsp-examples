RZ/T2M Group Multi-function Timer Pulse Unit3 (MTU3) Sample Program

# Introduction

This application note describes a sample program that outputs three-phase (positive and negative, in
total of 6 phases) dead-time PWM waveform by using complementary PWM mode of the multi-function
timer pulse unit3 (MTU3), MTU3 and MTU4.

The major features of the program are listed below:

-   Output of complementary PWM waveform with the cycle of the carrier (100 μs) by using MTU3 and
    MTU4 and dead time (2 μs)
-   Switching of PWM duty ratio by every press-down of SW2 to 25%, 50%, and 75% (repeatedly)
-   When SW1 is pushed, POE3 cuts off the complementary PWM output and the sample program is
    finished.

**Target Device:** RZ/T2M Group

When applying the sample program covered in this application note to another microcomputer,
modify the program according to the specifications for the target microcomputer and conduct
an extensive evaluation of the modified program.

# 1. Specifications

Table 1.1 lists the peripheral functions to be used and their applications and Figure 1.1 shows the
operating environment.

Table 1.1 Peripheral Functions and Applications

| Peripheral Function                     | Application                                                       |
| --------------------------------------- | ----------------------------------------------------------------- |
| Multi-function timer pulse unit3 (MTU3) | The MTU is used for complementary PWM output of the MTU3 and MTU4 |
| Port output enable3 (POE3)              | Cut off the complementary PWM output                              |

Figure 1.1 Operating Environment

![Operating_Environment.png](./images/Operating_Environment.png)

| Function    | Connector            | Pin | Signal          | IOPORT | Condition |
| ----------- | -------------------- | --- | --------------- | ------ | --------- |
| MTU3 / MTU4 | App header 2 (JA2-A) | 13  | MTIOC3B (M1_UP) | P17_6  |           |
|             |                      | 14  | MTIOC3D (M1_UN) | P18_1  |           |
|             |                      | 15  | MTIOC4A (M1_VP) | P17_7  |           |
|             |                      | 16  | MTIOC4C (M1_VN) | P18_0  |           |
|             |                      | 17  | MTIOC4B (M1_WP) | P18_2  |           |
|             |                      | 18  | MTIOC4D (M1_WN) | P18_3  |           |

## 1.1 Switch Setting

SW4

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | ON  | ON  | OFF | OFF | OFF | OFF |

SW5

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | OFF | OFF | ON  | OFF | OFF | ON  | OFF | OFF | ON  |

SW6

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | OFF | ON  | OFF | ON  | OFF | ON  | OFF | OFF | OFF |

# 2. Operating Environment

The sample program of this application is for the environment below.

Table 2.1 Operating Environment

| Item                               | Description                                                                                                                                                              |
| ---------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| Board                              | Renesas Starter Kit+ for RZ/T2M                                                                                                                                          |
| MPU                                | RZ/T2M Group                                                                                                                                                             |
| Operating frequency                | CPU Core0: 800 MHz (Arm® Cortex®-R52)                                                                                                                                    |
| Operating voltage                  | 3.3 V / 1.8 V / 1.1 V                                                                                                                                                    |
| Integrated development environment | Manufactured by IAR Systems: Embedded Workbench for ARM 9.60.3 + patch (Smart Configurator + RZ_FSP_Packs_v4.3.0); Manufactured by RENESAS: e² studio_2026-10 with RZ FSP |
| Toolchain version                  | GNU ARM Embedded: 13.3.1 arm-13-24                                                                                                                                       |
| Emulator                           | Manufactured by IAR Systems: I-jet; Manufactured by SEGGER: J-Link Base Ver.11.0                                                                                         |
| Flexible Software Package          | RZ FSP version 4.3.0                                                                                                                                                     |

# 3. Peripheral Functions

For the basics of the multi-function timer pulse unit3 (MTU3) and Port output enable3 (POE3), refer to
the RZ/T2M Group User's Manual: Hardware.

# 4. Hardware

## 4.1 Hardware Configuration

Figure 4.1 shows the hardware configuration.

Figure 4.1 Hardware Configuration

![Hardware_Configuration.png](./images/Hardware_Configuration.png)

## 4.2 Pins

Table 4.1 shows pins to be used and their functions.

Table 4.1 Pins and Pin Functions

| Pin Name | I/O    | Function                                                       |
| -------- | ------ | -------------------------------------------------------------- |
| MTIOC3B  | Output | PWM Output 1                                                   |
| MTIOC3D  | Output | PWM Output 1' (inverted-phase waveform output of PWM output 1) |
| MTIOC4A  | Output | PWM Output 2                                                   |
| MTIOC4C  | Output | PWM Output 2' (inverted-phase waveform output of PWM output 2) |
| MTIOC4B  | Output | PWM Output 3                                                   |
| MTIOC4D  | Output | PWM Output 3' (inverted-phase waveform output of PWM output 3) |

# 5. Software

## 5.1 Operation Overview

The sample program makes the initial settings of the multi-function timer pulse unit3 (MTU3), and then
outputs complementary PWM signals. Duty ratio is switched by writing the buffer register
(25% → 50% → 75% → 25% → (repeatedly)) each time SW2 is pushed.

When SW1 is pushed, it cuts off the complementary PWM output by setting it to Port Output Enable3.

Table 5.1 shows the functional overview of the sample program and Figure 5.1 shows the timing diagram.

Table 5.1 Functional Overview

| Function       | Description                                                                                         |
| -------------- | --------------------------------------------------------------------------------------------------- |
| Channel        | Channel 3 (MTU3), channel 4 (MTU4)                                                                  |
| PWM output     | Three phases for positive and negative (in total of 6), cycle of carrier (100 μs), dead time (2 μs) |
| Operating mode | Complementary PWM mode 1 (transferred at crest)                                                     |
| Clock          | PCLKH/4 (= 50.0 MHz), rising edge                                                                   |
| Duty ratio     | 25%, 50%, and 75% common to all phases                                                              |

Figure 5.1 Timing Diagram

![Timing_Diagram_IAR.png](./images/Timing_Diagram_IAR.png)

## 5.2 Software Configuration

Figure 5.2 shows the software configuration of this sample program.

Figure 5.2 Software Configuration

![Software_Configuration.png](./images/Software_Configuration.png)

## 5.3 MTU3 Driver Functions

Table 5.2 lists the complementary PWM functions. About function details, refer to
"RZ Flexible Software Package Documentation".

Table 5.2 Functions

| Function                          | Description                                                                                                             |
| --------------------------------- | ----------------------------------------------------------------------------------------------------------------------- |
| `R_MTU3_THREE_PHASE_Open`         | Initializes the complementary PWM module (and associated timers) and applies configurations.                            |
| `R_MTU3_THREE_PHASE_Stop`         | Stops all timers synchronously.                                                                                         |
| `R_MTU3_THREE_PHASE_Start`        | Starts all timers synchronously                                                                                         |
| `R_MTU3_THREE_PHASE_Reset`        | Resets the counter values to 0.                                                                                         |
| `R_MTU3_THREE_PHASE_DutyCycleSet` | Sets duty cycle for all three timers.                                                                                   |
| `R_MTU3_THREE_PHASE_CallbackSet`  | Updates the user callback for the MTU3 U-channel with the option to provide memory for the callback argument structure. |
| `R_MTU3_THREE_PHASE_Close`        | Stops counters, disables output pins, and clears internal driver data.                                                  |

## 5.4 POE3 Driver Functions

Table 5.3 lists the functions to be used. About function details, refer to
"RZ Flexible Software Package Documentation".

Table 5.3 Functions

| Function               | Description                |
| ---------------------- | -------------------------- |
| `R_POE3_Open`          | POE3 Open function         |
| `R_POE3_OutputDisable` | Disables MTU3 output pins. |
| `R_POE3_Reset`         | Resets the status flags    |
| `R_POE3_StatusGet`     | Get current POE3 status    |
| `R_POE3_Reset`         | Resets status flags        |
| `R_POE3_Close`         | POE3 Close function        |

## 5.5 main Function

Figure 5.3 shows the main function flowchart.

![main_function_flowchart.png](./images/main_function_flowchart.png)

## 5.6 Sample program build procedure

### 5.6.1 EWARM

1.  Start EWARM.
2.  Select [File] - [Open Workspace] from the EWARM menu, and select
    [mtu3_poe3_rzt2m_rsk_ep.eww] in the project folder.
3.  Start the Smart Configurator from [Tools].
    -   The Smart Configurator must be registered in advance under [Tools] - [Configure Tools].
    -   Menu Text: `FSP Smart Configurator`
    -   Command: `$RASC_EXE_PATH$`
    -   Argument: `--compiler IAR configuration.xml`
    -   Initial Directory: `$PROJ_DIR$`
4.  Specify the absolute installation path of [rasc.exe] in `RASC_EXE_PATH` in [buildinfo.ipcf].
5.  Generate the code in the Smart Configurator.
6.  Select [Project] - [Rebuild All] from the EWARM menu to build the project.

### 5.6.2 e2 studio

1.  Start e2 studio.
2.  Select [File] - [Import] - [Existing Projects into Workspace] from the e2 studio menu.
3.  Select [Select root directory], click the [Browse] button, and select the project folder.
4.  Make sure that only one [Projects] checkbox is selected, and click the [Finish] button.
5.  Generate the code in the Smart Configurator.
6.  Select [Project] - [Build All] from the e2 studio menu to build the project.

## 5.7 Execution procedure of sample program

After executing the [5.6 Sample program build procedure](#56-sample-program-build-procedure),
connect the target board and debugger correctly and perform the following operations.

-   Since this sample program executes RAM, it is prohibited to press the "Reset" button during
    debugging.

### 5.7.1 EWARM

1.  Select [Project] - [Download and Debug] from the EWARM menu. 
    The program will break at `main();` in `main.c`.
2.  Select [Debug] - [Go] from the EWARM menu to run the application program.

### 5.7.2 e2 studio

1.  Select [Run] - [Debug Configurations] from the e2 studio menu.
2.  Select [Renesas GDB Hardware Debugging] - [mtu3_poe3_rzt2m_rsk_ep Debug_Flat]. 
    The program will break at `system_init();` in `startup_core.c`.
3.  Click the [Resume] button. 
    The program will break at `main();` in `main.c`.
4.  Click the [Resume] button again to run the application program.

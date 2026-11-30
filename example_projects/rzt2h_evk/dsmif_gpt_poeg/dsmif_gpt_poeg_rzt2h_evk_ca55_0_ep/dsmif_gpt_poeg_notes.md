RZ/T2H Group ΔΣ Interface (DSMIF) Sample Program

# Introduction

This application note describes how to configure the on-chip ΔΣ interface of RZ/T2H group products.

**Target Device:** RZ/T2H Group

When applying the sample program covered in this application note to another microcomputer,
modify the program according to the specifications for the target microcomputer and conduct
an extensive evaluation of the modified program.

# 1. Specifications

RZ/T2H microcontrollers have 10 units of delta-sigma interface (DSMIF) with 3 channels (U, V, W)
per unit, for a total of 30 channels. It is possible to connect up to 30 channels of external
delta-sigma modulators. Delta-sigma-modulated 1-bit digital input data can be filtered and
converted to 16-bit digital data.

Table 1.1 lists the peripheral functions to be used and their applications and Figure 1.1 shows
the operating environment.

Table 1.1 Peripheral Functions and Applications

| Peripheral Function | Application |
|---|---|
| Serial communication interface (SCI) | For communication with terminal software |
| ΔΣ Interface (DSMIF Unit0 ch0) | Filter 1-bit digital data from an external delta-sigma modulator and convert this into 16-bit data. |
| General PWM timer (GPT) | Use for complementary PWM output of GPT1 ch0 to ch2 |
| Interrupt controller (ICU) | Over current detection, short circuit detection, GPT overflow interrupt and SCI transmit/receive interrupt are used |
| Port Output Enable for GPT (POEG) | When overcurrent detection or short circuit detection is detected by DSMIF, the PWM output is cut off. |

![Figure 1.1 Operating Environment](images/Operating_Environment.png)

Figure 1.1 Operating Environment

![CN21_Connector](images/CN21_Connector.png)

| Function | Connector | Pin | Signal | IOPORT | Remarks |
|---|---|---|---|---|---|
| GPT | CN24 Connector | 15 | GTIOC01_0A | P01_2 | |
| | | 16 | GTIOC01_0B | P01_3 | |
| | | 17 | GTIOC01_1A | P32_4 | |
| | | 18 | GTIOC01_1B | P32_5 | |
| | | 19 | GTIOC01_2A | P32_6 | |
| | | 20 | GTIOC01_2B | P32_7 | |

## 1.1 Switch Setting

SW1

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|
| ON | OFF | ON | OFF | ON | OFF | OFF | OFF |

SW2

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|
| ON | ON | ON | OFF | OFF | ON | ON | ON |

SW4

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|
| ON | OFF | ON | OFF | ON | OFF | ON | OFF |

SW5

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|
| OFF | ON | OFF | ON | OFF | ON | OFF | ON | OFF | ON |

SW6

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|
| OFF | OFF | ON | OFF | ON | OFF | ON | OFF | ON | OFF |

SW7

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|
| OFF | ON | OFF | ON | OFF | ON | OFF | ON | OFF | ON |

SW8

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|
| ON | OFF | ON | OFF | ON | OFF | ON | OFF | ON | OFF |

SW14

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|
| ON | OFF | ON | OFF | OFF | OFF | ON | OFF |

SW15

| 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|
| ON | ON | OFF | OFF | OFF | OFF | OFF | OFF |

SW17

| 1 | 2 |
|---|---|
| ON | OFF |

SW18

| 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|
| OFF | ON | OFF | ON | OFF | ON |

# 2. Operating Environment

The sample program of this application is for the environment below.

Table 2.1 Operating Environment

| Item | Description |
|---|---|
| Board | RZ/T2H Evaluation board |
| MPU | RZ/T2H Group |
| Operating frequency | CPU Core0: 1200 MHz (Arm Cortex-A55) |
| Operating voltage | 3.3 V / 1.8 V / 1.1 V |
| Emulator | IAR Systems I-jet; SEGGER J-Link Base Ver.11.0 |
# 3. Peripheral Functions

The basics of the operating mode, serial communication interface (SCI), ΔΣ interfaces (DSMIF),
general PWM timer (GPT), interrupt controller (ICU), Port Output Enable for GPT (POEG), reset,
and general purpose I/O ports are found in RZ/T2H Group User’s Manual: Hardware.

# 4. Hardware

## 4.1 Pins

Table 4.1 shows pins to be used and their functions.

Table 4.1 Pins and Pin Functions

DSMIF

| Pin Name | I/O | Function |
|---|---|---|
| MCLK00 | Input | Clock I/O pin |
| MDAT00 | Input | Data input pin |

GPT

| Pin Name | I/O | Function |
|---|---|---|
| GTIOC01_0A | Output | GPT1 Channel0 output |
| GTIOC01_0B | Output | GPT1 Channel0' output (inverted-phase waveform output of GPT1 Channel0 output) |
| GTIOC01_1A | Output | GPT1 Channel1 output |
| GTIOC01_1B | Output | GPT1 Channel1' output (inverted-phase waveform output of GPT1 Channel1 output) |
| GTIOC01_2A | Output | GPT1 Channel2 output |
| GTIOC01_2B | Output | GPT1 Channel2' output (inverted-phase waveform output of GPT1 Channel2 output) |

## 4.2 Connecting the RV1S9353A Sub-board

Figure 4.1 shows the connection of the RV1S9353A sub-board.

![Figure 4.1 Connecting the RV1S9353A Sub-board](images/Connecting_the_RV1S9353A_Sub-board.png)

Figure 4.1 Connecting the RV1S9353A Sub-board

# 5. Software

The software includes a driver for the ΔΣ interface (DSMIF) and the API functions needed for
reading the delta-sigma converted data.

## 5.1 Operation Overview

The software monitors the delta-sigma modulated current values through terminal software on a
host PC. The communications are synchronous and through an RS-232C interface (COM port) on the
PC and through SCI (serial communication interface).

This sample program is equipped with a function that outputs complementary PWM by general PWM
timer and monitors the delta-sigma-converted current value with a PWM overflow interrupt.
Overcurrent abnormality detection errors and short-circuit abnormality detection errors are
monitored.

## 5.2 Software Configuration

Figure 5.1 shows the software configuration of this sample program.

![Figure 5.1 Software Configuration](images/Software_Configuration.png)

Figure 5.1 Software Configuration

## 5.3 Interrupts

The interrupts used in this sample program are listed below.

Table 5.1 Interrupts Used in the Sample Program

| Interrupt | Priority | Description |
|---|---|---|
| Interrupt Controller (ICU) (PERIERR_STAT0) | 12 | DSMIF error detection. Scan operation is stopped on detection of the following errors: Over current detection; Short circuit detection |
| GPT1 GTCNT overflow interrupt of General PWM Timer (GPT) | 12 | Read capture current data by GPT1 GTCNT overflow interrupt. |
| Serial Communications Interface_ch0 (SCI0) | 12 | Key input detection |

## 5.4 Functions

Table 5.2 lists the functions to be used.

Table 5.2 Functions

| Function | Description |
|---|---|
| `R_DSMIF_Open` | DSMIF open function. |
| `R_DSMIF_ScanStart` | DSMIF start function. |
| `R_DSMIF_ScanStop` | DSMIF stop function. |
| `R_DSMIF_CfgSet` | DSMIF configuration function. |
| `R_DSMIF_StatusGet` | DSMIF status getting function. |
| `R_DSMIF_ErrorStatusGet` | DSMIF error status getting function. |
| `R_DSMIF_Read` | DSMIF current data reading function. |
| `R_DSMIF_Close` | DSMIF close function. |
| `R_DSMIF_CallbackSet` | DSMIF callback function |

## 5.5 Main function

Figure 5-2 / Figure 5.3 show the flowchart of the main function.

![Figure 5-2 Flowchart of Main Function (1/2)](images/Flowchart_of_Main_Function_(1_of_2).png)

Figure 5-2 Flowchart of Main Function (1/2)

![Figure 5.3 Flowchart of Main Function (2/2)](images/Flowchart_of_Main_Function_(2_of_2).png)

Figure 5.3 Flowchart of Main Function (2/2)

## 5.6 Sample program build procedure

### 5.6.1 EWARM

1. After connecting the ICE, start EWARM and select EWARM menu [File] - [Open Workspace…].
   (Figure 5-5 Open the CA55 project workspace (1/2))
2. Select [dsmif_gpt_poeg_rzt2h_evk_ca55_0_ep.eww] in the project folder, and click [Open].
   (Figure 5-6 Open the CA55 project workspace (2/2))
3. If you have not registered the “FSP Smart Configurator” in advance, register it at
   [Tools] - [Configure Tools]. If you have already registered, proceed to step 4.
   Enter the following information in [Tools] - [Configure Tools] and select [New].
   - Menu Text: `FSP Smart Configurator`
   - Command: `$RASC_EXE_PATH$`
   - Argument: `--compiler IAR configuration.xml`
   - Initial Directory: `$PROJ_DIR$`
   (Figure 5-7 Registering the FSP Smart Configurator)
4. Specify the absolute installation path of [rase.exe] in `RASC_EXE_PATH` in [buildinfo.ipcf].
5. Launch “FSP Smart Configurator” from [Tools] - [RZ FSP Smart Configurator] and select
   [Generate Project Content] to generate code.
   (Figure 5-8 Generate code)
6. Select [Project] - [Rebuild All] from the EWARM menu.
   (Figure 5-9 Build the CA55 project)
7. Select EWARM menu [File] - [Close Workspace] to close the workspace.
   (Figure 5-10 Close the CA55 project workspace)
8. Rebuild the project for [RZT2H_EVB_CR52_0_bsp.eww] in the same way as steps 2 to 5.

### 5.6.2 e2 studio

1. Launch e2 studio and select [File] - [Import] from the toolbar.
   (Figure 5-11 Import project (1/3))
2. Select [Existing Projects into Workspace] and click [Next >].
   (Figure 5-12 Import project (2/3))
3. Check [Select root directory:], select [dsmif_gpt_poeg_rzt2h_evk_ca55_0_ep],
   and press [Finish].
   (Figure 5-13 Import project (3/3))
4. Double-click `configuration.xml` from [RZT2H_EVB_CR52_0_bsp] to start FSP Smart Configurator.
   Select [Generate Project Content] to generate code.
   (Figure 5-14 Generate code)
5. Right-click [RZT2H_EVB_CR52_0_bsp] and select [Build Project] to build the project.
   (Figure 5-15 Build the CR52 project)
6. Build the project for [dsmif_gpt_poeg_rzt2h_evk_ca55_0_ep] in the same way as steps 4 to 5.

## 5.7 Execution procedure of sample program

After executing the [5.6 Sample program build procedure](#56-sample-program-build-procedure),
connect the target board and debugger correctly and perform the following operations.

- Since this sample program executes RAM, it is prohibited to press the "Reset" button during
  debugging.

1. Turn on the board.
2. Connect CN34 on the board and the USB connector of the host PC with a USB mini B cable.
3. Confirm the board is recognized as a COM port by the host PC.
4. Start the terminal software on the host PC and select the COM port recognized in (3).
5. Set the baud rate of the terminal software to `115200`.
   (Figure 5-16 Serial port settings)

### 5.7.1 EWARM

1. Operation screen: [RZT2H_EVB_CR52_0_bsp.eww]  
   Select [Project] - [Download and Debug] from the EWARM menu. When you start debugging,
   both projects [RZT2H_EVB_CR52_0_bsp] and [dsmif_gpt_poeg_rzt2h_evk_ca55_0_ep] will start.
   (Figure 5-17 Debugging CR52 projects)
2. Operation screen: [RZT2H_EVB_CR52_0_bsp.eww]  
   Select [Debug] - [Go] from the EWARM menu and run the program.
3. Operation screen: [dsmif_gpt_poeg_rzt2h_evk_ca55_0_ep.eww]  
   Select [Debug] - [Go] from the EWARM menu and run the program.
4. Operation screen: [dsmif_gpt_poeg_rzt2h_evk_ca55_0_ep.eww]  
   Click [Stop Debugging] to stop debugging the program.

### 5.7.2 e2 studio

1. In the [Project Explorer] view, right-click the [RZT2H_EVB_CR52_0_bsp] node and select
   the [Debug As] → [Renesas GDB Hardware Debugging] menu.
   (Figure 5-18 Debugging CR52 projects)
2. A dialog like the one below will be displayed, so click [Yes].
   (Figure 5-19 Confirmation screen for continuing debugging of CR52 project)
3. A dialog like the one below will be displayed, so click [No].
   (Figure 5-20 Confirmation screen for switching to debug screen)
4. The program breaks at `system_init();` in [RZT2H_EVB_CR52_0_bsp]. Click the [Resume]
   button to restart the program.
5. The program breaks at `hal_entry();` in [RZT2H_EVB_CR52_0_bsp]. Click the [Resume]
   button to restart the program.
6. In the [Project Explorer] view, right-click [dsmif_gpt_poeg_rzt2h_evk_ca55_0_ep] and
   select the [Debug As] → [Renesas GDB Hardware Debugging] menu.
7. A dialog like the one below will be displayed, so click [No].
   (Figure 5-21 Confirmation screen for stopping debugging of CR52 project)
8. A dialog like the one below will be displayed, so click [Yes].
   (Figure 5-22 Confirmation screen for continuing debugging of CA55 project)
9. A dialog like the one below will be displayed, so click [Switch].
   (Figure 5-23 Confirmation screen for switching to debug screen)
10. The program breaks at `system_init();` in [dsmif_gpt_poeg_rzt2h_evk_ca55_0_ep].
    Click the [Resume] button to restart the program.
    (Figure 5-24 Resume debugging CA55 project (1/2))
11. The program breaks at `hal_entry();` of [dsmif_gpt_poeg_rzt2h_evk_ca55_0_ep].
    Click the [Resume] button to restart the program.
    (Figure 5-25 Resume debugging CA55 project (2/2))
12. If you click the [Terminate] button while selecting
    `Thread #1 1(single core) [core:0] (Running)` in the Thread of
    [dsmif_gpt_poeg_rzt2h_evk_ca55_0_ep], debugging of
    [dsmif_gpt_poeg_rzt2h_evk_ca55_0_ep] will stop.
    (Figure 5-26 Stop debugging the CA55 program)
13. If you click the [Terminate] button while selecting
    `Thread #1 1(single core) [core:0] (Running)` in the Thread of
    [RZT2H_EVB_CR52_0_bsp], debugging of [RZT2H_EVB_CR52_0_bsp] will stop.
    (Figure 5-27 Stop debugging the CR52 program)

## 5.8 Sample Program Operation

This section describes the operation of the sample program in a terminal software on a host PC.

### 5.8.1 Start Measurement

The current value data converted to 16 bits by filtering is measured 100 times.
The capture current data is read by the overflow interrupt of GPT1.

After pressing `1` + [Enter], display the capture current data converted to 16 bits 100 times.

The capture current data of 100 times is shown when +203 mV is applied to the ΔΣ modulator.

![Figure 5-28 Current value data output display](images/Current_value_data_output_display.png)

Figure 5-28 Current value data output display

- How to convert from A/D conversion value to voltage value

When using a ΔΣ modulator (RV1S9353A) and current data: 32768 (= 0 mV) or more:

```
Voltage [mV] = (current data - 0x8000) * 320 [mV] / 0x7FFF
```

When current data: 32768 (= 0 mV) or less:

```
Voltage [mV] = (current data - 0x8000) * 320 [mV] / 0x8000
```

Example) When current data: 53606,

```
203.521836 mV = (53606 - 32768 (= 0x8000)) * 320 [mV] / 32767 (0x7FFF)
```

### 5.8.2 Start Overcurrent/Short circuit Error Detection Measurement (When error detection)

After pressing `2` + [Enter], error detection (overcurrent lower limit / upper limit detection
error, short circuit error detection error) is performed. When error detection, GPT output is
cut off. After error detection, interrupt detection will finish.

If you want to output the current data again, restart the sample program.

Error cases:

- Overcurrent lower limit detection error

![Figure 5-29 Overcurrent lower limit detection error display](images/Overcurrent_lower_limit_detection_error_display_highlight.png)

Figure 5-29 Overcurrent lower limit detection error display

- Overcurrent upper limit detection error

![Figure 5-30 Overcurrent upper limit detection error display](images/Overcurrent_upper_limit_detection_error_display_highlight.png)

Figure 5-30 Overcurrent upper limit detection error display

- Short circuit error detection error

![Figure 5-31 Short circuit error detection error display](images/Short_circuit_error_detection_error_display_highlight.png)

Figure 5-31 Short circuit error detection error display

When overcurrent lower limit detection error / overcurrent upper limit detection error / short
circuit error detection error occurs, GPT channel1 waveform:

![Figure 5.32 GPT1 waveform when error is detected](images/GPT1_waveform_when_error_is_detected.png)

Figure 5.32 GPT1 waveform when error is detected

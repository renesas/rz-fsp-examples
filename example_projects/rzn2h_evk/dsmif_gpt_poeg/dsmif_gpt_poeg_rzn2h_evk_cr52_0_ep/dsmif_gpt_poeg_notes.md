RZ/N2H Group ΔΣ Interface (DSMIF) for Cortex-R52 Sample Program

# Introduction

This application note describes how to configure the on-chip ΔΣ interface of RZ/N2H group products.

**Target Device:** RZ/N2H Group

When applying the sample program covered in this application note to another microcomputer,
modify the program according to the specifications for the target microcomputer and conduct
an extensive evaluation of the modified program.

# 1. Specifications

RZ/N2H microcontrollers have 8 units of delta-sigma interface (DSMIF) with 3 channels (U, V, W)
per unit, for a total of 23 channels. It is possible to connect up to 23 channels of external
delta-sigma modulators. Delta-sigma-modulated 1-bit digital input data can be filtered and
converted to 16-bit digital data.

Table 1.1 lists the peripheral functions to be used and their applications and Figure 1.1 shows
the operating environment.

Table 1.1 Peripheral Functions and Applications

| Peripheral Function                  | Application                                                                                                         |
| ------------------------------------ | ------------------------------------------------------------------------------------------------------------------- |
| Serial communication interface (SCI) | For communication with terminal software                                                                            |
| ΔΣ Interface (DSMIF Unit0 ch0)       | Filter 1-bit digital data from an external delta-sigma modulator and convert this into 16-bit data.                 |
| General PWM timer (GPT)              | Use for complementary PWM output of GPT1 ch0 to ch2                                                                 |
| Interrupt controller (ICU)           | Over current detection, short circuit detection, GPT overflow interrupt and SCI transmit/receive interrupt are used |
| Port Output Enable for GPT (POEG)    | When overcurrent detection or short circuit detection is detected by DSMIF, the PWM output is cut off.              |

![Operating_Environment.png](./images/Operating_Environment.png)

Figure 1.1 Operating Environment

![CN45_Connector.png](./images/CN45_Connector.png)

| Function | Connector      | Pin | Signal     | IOPORT | Remarks |
| -------- | -------------- | --- | ---------- | ------ | ------- |
| GPT      | CN49 Connector | 15  | GTIOC01_0A | P01_2  |         |
|          |                | 16  | GTIOC01_0B | P01_3  |         |
|          |                | 17  | GTIOC01_1A | P01_4  |         |
|          |                | 18  | GTIOC01_1B | P01_5  |         |
|          |                | 19  | GTIOC01_2A | P01_6  |         |
|          |                | 20  | GTIOC01_2B | P01_7  |         |

## 1.1 Switch Setting

DSW2

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | ON  | OFF | ON  | OFF | OFF | OFF |

DSW3

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | ON  | OFF | OFF | OFF | ON  | OFF |

DSW4

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | ON  | OFF | OFF | OFF | OFF | OFF | OFF |

DSW5

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | OFF | ON  | OFF | OFF | ON  | ON  | OFF |

DSW6

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | ON  | OFF | ON  | OFF | ON  | OFF | ON  |

DSW7

| 1   | 2   | 3   | 4   |
| --- | --- | --- | --- |
| ON  | OFF | ON  | OFF |

DSW8

| 1   | 2   |
| --- | --- |
| ON  | OFF |

DSW9

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | ON  | OFF | ON  | OFF | ON  | OFF |

DSW12

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | ON  | OFF | ON  | OFF | ON  | OFF | ON  |

DSW13

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | ON  | OFF | ON  | OFF | OFF | ON  |

DSW14

| 1   | 2   | 3   | 4   | 5   | 6   |
| --- | --- | --- | --- | --- | --- |
| ON  | OFF | ON  | OFF | ON  | OFF |

DSW15

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | ON  | OFF | ON  | OFF | ON  | OFF | OFF | OFF | ON  |

DSW16

| 1   | 2   | 3   | 4   |
| --- | --- | --- | --- |
| OFF | ON  | OFF | ON  |

DSW17

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | ON  | OFF | ON  | OFF | ON  | OFF | ON  |

DSW18

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | ON  | OFF | ON  | OFF | ON  | OFF | ON  | OFF |

DSW19

| 1   | 2   | 3   | 4   |
| --- | --- | --- | --- |
| ON  | OFF | ON  | OFF |

DSW20

| 1   | 2   | 3   | 4   | 5   | 6   |
| --- | --- | --- | --- | --- | --- |
| ON  | OFF | ON  | OFF | ON  | OFF |

DSW21

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | ON  | OFF | ON  | OFF | ON  | OFF |

# 2. Operating Environment

The sample program of this application is for the environment below.

Table 2.1 Operating Environment

| Item                               | Description                                                                                                                                                                  |
| ---------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Board                              | RZ/N2H Evaluation board                                                                                                                                                      |
| MPU                                | RZ/N2H Group                                                                                                                                                                 |
| sub-board                          | RV1S9353A                                                                                                                                                                    |
| Operating frequency                | CPU Core0: 1000 MHz (Arm Cortex-R52)                                                                                                                                         |
| Operating voltage                  | 3.3 V / 1.8 V / 1.1 V                                                                                                                                                        |

# 3. Peripheral Functions

The basics of the operating mode, serial communication interface (SCI), ΔΣ interfaces (DSMIF),
general PWM timer (GPT), interrupt controller (ICU), Port Output Enable for GPT (POEG), reset,
and general purpose I/O ports are found in RZ/N2H Group User's Manual Hardware.

# 4. Hardware

## 4.1 Pins

Table 4.1 shows pins to be used and their functions.

Table 4.1 Pins and Pin Functions

DSMIF

| Pin Name | I/O   | Function       |
| -------- | ----- | -------------- |
| MCLK00   | Input | Clock I/O pin  |
| MDAT00   | Input | Data input pin |

GPT

| Pin Name   | I/O    | Function                                                                       |
| ---------- | ------ | ------------------------------------------------------------------------------ |
| GTIOC01_0A | Output | GPT1 Channel0 output                                                           |
| GTIOC01_0B | Output | GPT1 Channel0' output (inverted-phase waveform output of GPT1 Channel0 output) |
| GTIOC01_1A | Output | GPT1 Channel1 output                                                           |
| GTIOC01_1B | Output | GPT1 Channel1' output (inverted-phase waveform output of GPT1 Channel1 output) |
| GTIOC01_2A | Output | GPT1 Channel2 output                                                           |
| GTIOC01_2B | Output | GPT1 Channel2' output (inverted-phase waveform output of GPT1 Channel2 output) |

## 4.2 Connecting the RV1S9353A Sub-board

Figure 4.1 shows the connection of the RV1S9353A sub-board.

![Connecting_the_RV1S9353A_Sub-board.png](./images/Connecting_the_RV1S9353A_Sub-board.png)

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

![Software_Configuration.png](./images/Software_Configuration.png)

Figure 5.1 Software Configuration

## 5.3 Interrupts

The interrupts used in this sample program are listed below.

Table 5.1 Interrupts Used in the Sample Program

| Interrupt                                                | Priority | Description                                                                                                                            |
| -------------------------------------------------------- | -------- | -------------------------------------------------------------------------------------------------------------------------------------- |
| Interrupt Controller (ICU)(PERIERR_STAT0)                | 12       | DSMIF error detection. Scan operation is stopped on detection of the following errors: Over current detection; Short circuit detection |
| GPT1 GTCNT overflow interrupt of General PWM Timer (GPT) | 12       | Read capture current data by GPT1 GTCNT overflow interrupt.                                                                            |
| Serial Communications Interface_ch1 (SCI1)               | 12       | Key input detection                                                                                                                    |

## 5.4 Functions

Table 5.2 lists the functions to be used.

Table 5.2 Functions

| Function                 | Description                          |
| ------------------------ | ------------------------------------ |
| `R_DSMIF_Open`           | DSMIF open function.                 |
| `R_DSMIF_ScanStart`      | DSMIF start function.                |
| `R_DSMIF_ScanStop`       | DSMIF stop function.                 |
| `R_DSMIF_CfgSet`         | DSMIF configuration function.        |
| `R_DSMIF_StatusGet`      | DSMIF status getting function.       |
| `R_DSMIF_ErrorStatusGet` | DSMIF error status getting function. |
| `R_DSMIF_Read`           | DSMIF current data reading function. |
| `R_DSMIF_Close`          | DSMIF close function.                |
| `R_DSMIF_CallbackSet`    | DSMIF callback function              |

## 5.5 Main function

Figure 5.2 and Figure 5.3 show the flowchart of the main function.

![Flowchart_of_Main_Function_(1_of_2).png](./images/Flowchart_of_Main_Function_(1_of_2).png)

![Flowchart_of_Main_Function_(2_of_2).png](./images/Flowchart_of_Main_Function_(2_of_2).png)

## 5.6 Sample program build procedure

### 5.6.1 EWARM

1. Start EWARM.
2. Select [File] - [Open Workspace] from the EWARM menu, and select
   [dsmif_gpt_poeg_rzn2h_evk_cr52_0_ep.eww] in the project folder.
3. Start the Smart Configurator from [Tools].
   - The Smart Configurator must be registered in advance under [Tools] - [Configure Tools].
   - Menu Text: `FSP Smart Configurator`
   - Command: `$RASC_EXE_PATH$`
   - Argument: `--compiler IAR configuration.xml`
   - Initial Directory: `$PROJ_DIR$`
4. Generate the code in the Smart Configurator.
5. Select [Project] - [Rebuild All] from the EWARM menu to build the project.

### 5.6.2 e²studio

1. Start e²studio.
2. Select [File] - [Import] - [Existing Projects into Workspace] from the e²studio menu.
3. Select [Select root directory], click the [Browse] button, and select the project folder.
4. Make sure that only one [Projects] checkbox is selected, and click the [Finish] button.
5. Generate the code in the Smart Configurator.
6. Select [Project] - [Build All] from the e²studio menu to build the project.

## 5.7 Execution procedure of sample program

After executing the [5.6 Sample program build procedure](#56-sample-program-build-procedure),
connect the target board and debugger correctly and perform the following operations.

- Since this sample program executes RAM, it is prohibited to press the "Reset" button during
  debugging.

1. Connect CN26 on the board and the USB connector of the host PC with a USB Micro-B cable (J-Link OB), and turn on the board.
2. Connect CN27 on the board and the USB connector of the host PC with a USB mini B cable.
3. Confirm the board is recognized as a COM port by the host PC.
4. Start the terminal software on the host PC and select the COM port recognized in (3).
5. Set the baud rate of the terminal software to `115200`.

### 5.7.1 EWARM

1. Select [Project] - [Download and Debug] from the EWARM menu. The program will break at
   `main();` in `main.c`.
2. Select [Debug] - [Go] from the EWARM menu to run the application program.

### 5.7.2 e²studio

1. Select [Run] - [Debug Configurations] from the e²studio menu.
2. Select [Renesas GDB Hardware Debugging] - [dsmif_gpt_poeg_rzn2h_evk_cr52_0_ep Debug_Flat].
   The program will break at `system_init();` in `startup.c`.
3. Click the [Resume] button. The program will break at `main();` in `main.c`.
4. Click the [Resume] button again to run the application program.

## 5.8 Sample Program Operation

This section describes the operation of the sample program in a terminal software on a host PC.

### 5.8.1 Start Measurement

The current value data converted to 16 bits by filtering is measured 100 times.
The capture current data is read by the overflow interrupt of GPT1.

After pressing `1` + [Enter], display the capture current data converted to 16 bits 100 times.
The capture current data of 100 times is shown below when +203 mV is applied to the ΔΣ modulator.

![Start_Measurement.png](./images/Start_Measurement.png)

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

- Overcurrent lower limit detection error

![Overcurrent_lower_limit_detection_error_display.png](./images/Overcurrent_lower_limit_detection_error_display.png)

- Overcurrent upper limit detection error

![Overcurrent_upper_limit_detection_error_display.png](./images/Overcurrent_upper_limit_detection_error_display.png)

- Short circuit error detection error

![Short_circuit_error_detection_error_display.png](./images/Short_circuit_error_detection_error_display.png)

When overcurrent lower limit detection error / overcurrent upper limit detection error / short
circuit error detection error occurs, GPT channel1 waveform:

![GPT1_waveform_when_error_is_detected.png](./images/GPT1_waveform_when_error_is_detected.png)

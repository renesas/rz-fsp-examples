RZ/T2L Group ΔΣ Interface (DSMIF) Sample Program

# Introduction

This application note describes how to configure the on-chip ΔΣ interface of RZ/T2L group products.

**Target Device:** RZ/T2L Group

When applying the sample program covered in this application note to another microcomputer,
modify the program according to the specifications for the target microcomputer and conduct
an extensive evaluation of the modified program.

# 1. Specifications

RZ/T2L microcontrollers have two ΔΣ interface (DSMIF) units for a total of six channels,
three for unit 0 (channels U, V, W) and three for unit 1, which are connected to up to four
external delta-sigma modulators. The interfaces filter 1-bit delta-sigma modulated data and
convert it to 16-bit data.

Table 1.1 lists the peripheral functions to be used and their applications and Figure 1.1 shows
the operating environment.

Table 1.1 Peripheral Functions and Applications

| Peripheral Function                  | Application                                                                                                                     |
| ------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------- |
| Serial communication interface (SCI) | For communication with terminal software                                                                                        |
| ΔΣ Interface (DSMIF Unit0 ch0)       | Filter 1-bit digital data from an external delta-sigma modulator and convert this into 16-bit data.                             |
| General PWM timer (GPT)              | Use for complementary PWM output of GPT1                                                                                        |
| Interrupt controller (ICU)           | Over current detection, short circuit detection, GPT overflow / underflow interrupt and SCI transmit/receive interrupt are used |
| Compare Match Timer W (CMTW ch1)     | For waiting time when DSMIF is started.                                                                                         |
| Port Output Enable for GPT (POEG)    | When overcurrent detection or short circuit detection is detected by DSMIF, the PWM output is cut off.                          |

Figure 1.1 Operating Environment

![Operating Environment](./images/Operating_Environment.png)

![CN3 Connector](./images/CN3_Connector.png)

| Function | Connector            | Pin | Signal  | IOPORT | Remarks |
| -------- | -------------------- | --- | ------- | ------ | ------- |
| GPT      | App header 2 (JA2-A) | 13  | GTIOC1A | P17_6  |         |
|          |                      | 14  | GTIOC1B | P18_1  |         |

## 1.1 Switch Setting

SW4

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | ON  | OFF | OFF | ON  | OFF | OFF | OFF |

SW5

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | OFF | OFF | OFF | OFF | OFF | OFF | ON  | OFF |

SW6

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | OFF | OFF | OFF | OFF | OFF | ON  | OFF | OFF |

SW7

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | OFF | ON  | OFF | ON  | OFF | OFF | OFF | ON  | OFF |

SW8

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | OFF | ON  | OFF | OFF | OFF | OFF | OFF | OFF |

## 1.2 Jumper Setting

Table 1.2 Renesas Starter Kit+ for RZ/T2L jumper setting

| No  | Jumper number | Setting          |
| --- | ------------- | ---------------- |
| 1   | CN17          | Jumper 1-2 short |
| 2   | CN18          | Jumper short     |
| 3   | CN23          | Jumper short     |
| 4   | CN32          | Jumper 1-2 short |
| 5   | CN34          | Jumper 1-2 short |
| 6   | CN35          | Jumper 1-2 short |

# 2. Operating Environment

The sample program of this application is for the environment below.

Table 2.1 Operating Environment

| Item                               | Description                                                                                                                                                              |
| ---------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| Board                              | Renesas Starter Kit+ for RZ/T2L                                                                                                                                          |
| MPU                                | RZ/T2L Group                                                                                                                                                             |
| sub-board                          | RV1S9353A                                                                                                                                                                |
| Operating frequency                | CPU Core0: 800 MHz (Arm® Cortex®-R52)                                                                                                                                    |
| Operating voltage                  | 3.3 V / 1.8 V / 1.1 V                                                                                                                                                    |
| Integrated development environment | Manufactured by IAR Systems: Embedded Workbench for ARM 9.60.3 + patch (Smart Configurator + RZ_FSP_Packs_v4.3.0); Manufactured by RENESAS: e²studio_2026-10 with RZ FSP |
| Emulator                           | Manufactured by IAR Systems: I-jet; Manufactured by SEGGER: J-Link Base Ver.11.0                                                                                         |
| Flexible Software Package          | RZ FSP version 4.3.0                                                                                                                                                     |
| Terminal Software                  | Tera Term (v5.40)                                                                                                                                                        |

# 3. Peripheral Functions

The basics of the operating mode, serial communication interface (SCI), ΔΣ interfaces (DSMIF),
general PWM timer (GPT), interrupt controller (ICU), Port Output Enable for GPT (POEG), reset,
and general purpose I/O ports are found in RZ/T2L Group User's Manual Hardware.

# 4. Hardware

## 4.1 Pins

Table 4.1 shows pins to be used and their functions.

Table 4.1 Pins and Pin Functions

### DSMIF

| Pin Name | I/O   | Function       |
| -------- | ----- | -------------- |
| MCLK0    | Input | Clock I/O pin  |
| MDAT0    | Input | Data input pin |

### GPT

| Pin Name | I/O    | Function                                                                     |
| -------- | ------ | ---------------------------------------------------------------------------- |
| GTIOC1A  | Output | GPT Channel1 output                                                          |
| GTIOC1B  | Output | GPT Channel1' output (inverted-phase waveform output of GPT Channel1 output) |

## 4.2 Connecting the RV1S9353A Sub-board

Figure 4.1 is shown the connection of the RV1S9353A sub-board.

Figure 4.1 Connecting the RV1S9353A Sub-board

| Sub-board | RSK board | Description |
| --------- | --------- | ----------- |
| 2pin      | 2pin      | 3.3 V       |
| 3pin      | 1pin      | 5 V         |
| 5pin      | 17pin     | MCLK        |
| 6pin      | 18pin     | MDAT        |
| 13pin     | 19pin     | GND         |
| 14pin     | 20pin     | GND         |

![Connecting the RV1S9353A Sub-board](./images/Connecting_the_RV1S9353A_Sub-board.png)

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

Figure 5.1 Software Configuration

![Software Configuration](./images/Software_Configuration.png)

## 5.3 Interrupts

The interrupts used in this sample program are listed below.

Table 5.1 Interrupts Used in the Sample Program

| Interrupt                                                          | Priority | Description                                                                                                                            |
| ------------------------------------------------------------------ | -------- | -------------------------------------------------------------------------------------------------------------------------------------- |
| Interrupt Controller (ICU) (PERIERR_STAT0)                         | 12       | DSMIF error detection. Scan operation is stopped on detection of the following errors: Over current detection; Short circuit detection |
| GPT1 GTCNT underflow/overflow interrupt of General PWM Timer (GPT) | 12       | Initialize decimation dividing counter by GPT1 GTCNT underflow interrupt. Read capture current data by GPT1 GTCNT overflow interrupt.  |
| Serial Communications Interface_ch0 (SCI0)                         | 12       | Key input detection                                                                                                                    |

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

Figure 5.3 is shown flowchart of the main function.

Figure 5.2 Flowchart of Main Function (1/2)

![Flowchart of Main Function (1/2)](./images/Flowchart_of_Main_Function_(1_of_2).png)

Figure 5.3 Flowchart of Main Function (2/2)

![Flowchart of Main Function (2/2)](./images/Flowchart_of_Main_Function_(2_of_2).png)

## 5.6 Sample program build procedure

### 5.6.1 EWARM

1. Start EWARM.
2. Select [File] - [Open Workspace] from the EWARM menu, 
   and select [dsmif_gpt_poeg_rzt2l_rsk_ep.eww] in the project folder.
3. Start the Smart Configurator from [Tools].
   - The Smart Configurator must be registered in advance under [Tools] - [Configure Tools].
   - Menu Text: `FSP Smart Configurator`
   - Command: `$RASC_EXE_PATH$`
   - Argument: `--compiler IAR configuration.xml`
   - Initial Directory: `$PROJ_DIR$`
4. Specify the absolute installation path of [rasc.exe] in `RASC_EXE_PATH` in [buildinfo.ipcf].
5. Generate the code in the Smart Configurator.
6. Select [Project] - [Rebuild All] from the EWARM menu to build the project.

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

- Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

1. Turn on the board.
2. Connect CN16 on the board and the USB connector of the host PC with a USB mini B cable.
3. Confirm the board is recognized as a COM port by the host PC.
4. Start the terminal software on the host PC and select the COM port recognized in (3).
5. Set the baud rate of the terminal software to `115200`.

### 5.7.1 EWARM

1. Select [Project] - [Download and Debug] from the EWARM menu. 
   The program will break at `system_init();` in `startup_core.c`.
2. Select [Debug] - [Go] from the EWARM menu to run the application program.

### 5.7.2 e²studio

1. Select [Run] - [Debug Configurations] from the e²studio menu.
2. Select [Renesas GDB Hardware Debugging] - [dsmif_gpt_poeg_rzt2l_rsk_ep Debug_Flat].
   The program will break at `system_init();` in `startup_core.c`.
3. Click the [Resume] button. 
   The program will break at `main();` in `main.c`.
4. Click the [Resume] button again to run the application program.

## 5.8 Sample Program Operation

This section describes the operation of the sample program in a terminal software on a host PC.

### 5.8.1 Start Measurement

The current value data converted to 16 bits by filtering is measured 100 times.
The capture current data is read by the overflow interrupt of GPT1.

After pressing `1` + [Enter], display the capture current data converted to 16 bits 100 times.
The capture current data of 100 times is shown below when +203 mV is applied to the ΔΣ modulator.

![Start Measurement](./images/Start_Measurement.png)

- How to convert from A/D conversion value to voltage value

When using a ΔΣ modulator (RV1S9353A) and current data: 32768 (= 0 mV) or more:

```
Voltage [mV] = (current data - 0x8000) * 320 [mV] / 0x7FFF
```

When current data: 32768 (= 0 mV) or less:

```
Voltage [mV] = (current data - 0x8000) * 320 [mV] / 0x8000
```

Ex) When current data: 53606,

```
203.521836 mV = (53606 - 32768 (= 0x8000)) * 320 [mV] / 32767 (0x7FFF)
```

### 5.8.2 Start Overcurrent/Short circuit Error Detection Measurement (When error detection)

After pressing `2` + [Enter], error detection (overcurrent lower limit / upper limit detection
error, short circuit error detection error) is performed. When error detection, GPT output is
cut off. After error detection, interrupt detection will finish.

If you want to output the current data again, restart the sample program.

- Overcurrent lower limit detection error

![Overcurrent lower limit detection error](./images/overcurrent_lower_limit_detection_error_hl.png)

- Overcurrent upper limit detection error

![Overcurrent upper limit detection error](./images/overcurrent_upper_limit_detection_error_hl.png)

- Short circuit error detection error

![Short circuit error detection error](./images/short_circuit_error_detection_error_hl.png)

When overcurrent lower limit detection error / overcurrent upper limit detection error / short
circuit error detection error occurs, GPT channel1 waveform:

![GPT channel1 waveform](./images/GPT_channel1_waveform.png)

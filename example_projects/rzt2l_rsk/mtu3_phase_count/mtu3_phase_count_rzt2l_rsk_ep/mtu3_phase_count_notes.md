RZ/T2L Group MTU3 Phase Count Sample Program

# Introduction

This application note uses the Multi-Function Timer Pulse Unit 3 (MTU3) phase counting mode
feature of the RZ/T2L.

This is a sample program that counts the number of pulses of a two-phase encoder (A phase,
B phase) using the phase counting mode (phase counting mode 1) function.

The main functions of the MTU3 Phase Count Mode (MTU3 Phase Count) sample program are
shown below.

- Command input from the terminal acquires the count value of the two-phase encoder
  (A phase, B phase) pulse number, sets the count value, and resets the count value

**Target Device:** RZ/T2L Group

When applying the sample program covered in this application note to another microcomputer,
modify the program according to the specifications for the target microcomputer and conduct
an extensive evaluation of the modified program.

# 1. Specifications

Table 1.1 lists the peripheral functions to be used and their applications and Figure 1.1 shows
the operating environment.

Table 1.1 Peripheral Functions and Applications

| Peripheral Function                      | Application                                                                       |
| ---------------------------------------- | --------------------------------------------------------------------------------- |
| Serial communication interface (SCI)     | Used for setting instructions from the terminal. (Get, Set or Reset instructions) |
| Multi-Function Timer Pulse Unit 3 (MTU3) | Counts the number of pulses of a two-phase encoder (A phase, B phase).            |

## 1.1 RZ/T2L operating environment

Figure 1.1 Operating Environment (RZ/T2L)

![Operating_Environment.png](./images/Operating_Environment.png)

| Function | Connector | Pin           | Signal         | Condition                                     |
| -------- | --------- | ------------- | -------------- | --------------------------------------------- |
| SCI      | CN16      | TXD0(P16_0)   | TXD0_P16_0_JA1 | USB on Renesas Starter Kit+ for RZ/T2L        |
|          |           | RXD0(P16_1)   | RXD0_P16_1_JA1 |                                               |
| MTU3     | JA2-A-25  | MTCLKA(P13_5) | M1_TRCCLK      | Pin header on Renesas Starter Kit+ for RZ/T2L |
|          | JA2-A-26  | MTCLKB(P13_6) | M1_TRDCLK      |                                               |

### 1.1.1 Switch Setting

SW4

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | ON  | OFF | OFF | ON  | ON  | OFF | OFF |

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
| OFF | OFF | ON  | ON  | OFF | OFF | ON  | OFF | OFF | OFF |

SW8

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | OFF | ON  | OFF | OFF | OFF | OFF | ON  | OFF |

### 1.1.2 Jumper Setting

Table 1.2 Renesas Starter Kit+ for RZ/T2L jumper setting

| No  | Jumper number | Setting                                                                        |
| --- | ------------- | ------------------------------------------------------------------------------ |
| 1   | CN17          | Jumper 2-3 short                                                               |
| 2   | CN32          | Jumper 1-2 short                                                               |
| 3   | CN34          | Jumper 1-2 short                                                               |
| 4   | CN35          | Jumper 1-2 short                                                               |
| 5   | J9            | Jumper 1-2 short (When using JTAG) <br> Jumper 1-2 open (When using J-Link OB) |

# 2. Operating Environment

The sample program covered in this application note is for the environment below.

Table 2.1 Operating Environment

| Item                               | Description                                                                                                                                                                  |
| ---------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Board                              | Renesas Starter Kit+ for RZ/T2L                                                                                                                                              |
| MPU                                | RZ/T2L Group (R9A07G074M04GBG)                                                                                                                                               |
| Motor                              | MB057GA003                                                                                                                                                                   |
| Encoder                            | MB057GA140                                                                                                                                                                   |
| Conversion board                   | RS-485 board                                                                                                                                                                 |
| Operating frequency                | CPU Core0: 800 MHz (Arm® Cortex®-R52)                                                                                                                                        |
| Operating voltage                  | 3.3 V / 1.8 V / 1.1 V                                                                                                                                                        |
| Integrated development environment | Manufactured by IAR Systems: Embedded Workbench for ARM 9.60.3 + patch (Smart Configurator + RZ_FSP_Packs_v4.3.0) <br> Manufactured by RENESAS: e²studio_2026-10 with RZ FSP |
| Emulator                           | Manufactured by IAR Systems: I-jet <br> Manufactured by SEGGER: J-Link Base Ver.11.0                                                                                         |
| Flexible Software Package (FSP)    | RZ FSP version 4.3.0                                                                                                                                                         |

# 3. Peripheral Functions

The basics of the operating modes, Serial communication interface (SCI), Multi-Function Timer
Pulse Unit 3 (MTU3), and general I/O ports are described in the RZ/T2L Group User's Manual.

# 4. Hardware

## 4.1 Hardware Configuration

The hardware configuration is shown below.

Figure 4.1 Hardware Configuration (RZ/T2L)

![Hardware_Configuration.png](./images/Hardware_Configuration.png)

## 4.2 Pins

The following table shows the pins and functions.

Table 4.1 Pins and Functions (RZ/T2L)

| Pin name          | I/O    | Function                         |
| ----------------- | ------ | -------------------------------- |
| TXD0(P16_0)       | Output | Send data to terminal            |
| RXD0(P16_1)       | Input  | Receive data from terminal       |
| M1_TRCCLK (P13_5) | Input  | Two-phase encoder Phase A signal |
| M1_TRDCLK (P13_6) | Input  | Two-phase encoder Phase B signal |

# 5. Software

## 5.1 Operation Outline

This software uses the serial communication interface (SCI) asynchronous communication to
communicate with the host PC and RS-232 interface COM port.

Do one of the following with a command from the terminal software on the host PC.

- When you enter the "g" command, the count value is obtained.
- After entering the "s" command, enter "value" to set the count value.
- When you enter the "r" command, the count value is reset to 0.

## 5.2 System Block Diagram

Figure 5.1 shows the software configuration of this sample program.

Figure 5.1 Software Configuration

![Software_Configuration.png](./images/Software_Configuration.png)

## 5.3 Application

### 5.3.1 Constants

Table 5.1 shows the Constants.

Table 5.1 Constants

| Constant Name           | Setting Value | Description                                          |
| ----------------------- | ------------- | ---------------------------------------------------- |
| `CHARACTER_LENGTH_BYTE` | 20            | Maximum data length of character string (unit: Byte) |
| `DATA_LENGTH_BYTE`      | 2             | Maximum data length that can be entered (unit: Byte) |

### 5.3.2 Main function

Figure 5.2 shown flowchart of the main function flowchart.

Figure 5.2 FLOWCHART (Initialize, Mode select)

![FLOWCHART_1](./images/FLOWCHART_1.png)

Figure 5.3 FLOWCHART (Set instruction)

![FLOWCHART_2](./images/FLOWCHART_2.png)

## 5.4 FSP driver functions

### 5.4.1 SCI module functions

Table 5.3 lists the functions to be used.
Please refer to "RZ Flexible Software Package Documentation" for the function details.

Table 5.3 Functions

| Function                   | Description                                       |
| -------------------------- | ------------------------------------------------- |
| `R_SCI_UART_Open`          | SCI_UART open function                            |
| `R_SCI_UART_Close`         | SCI_UART close function                           |
| `R_SCI_UART_Read`          | Read from UART device                             |
| `R_SCI_UART_Write`         | Write to UART device                              |
| `R_SCI_UART_CallbackSet`   | User callback function                            |
| `R_SCI_UART_BaudSet`       | Update SCI_UART baud rate                         |
| `R_SCI_UART_InfoGet`       | Provides driver information                       |
| `R_SCI_UART_Abort`         | Provides an API to abort an in-progress transfer  |
| `R_SCI_UART_ReadStop`      | Provides an API to abort a read in progress       |
| `R_SCI_UART_BaudCalculate` | Calculate the set value of the baud rate register |

### 5.4.2 MTU3 Phase Count module functions

Table 5.4 lists the functions to be used.
Please refer to "RZ Flexible Software Package Documentation" for the function details.

Table 5.4 Functions

| Function                 | Description                                                      |
| ------------------------ | ---------------------------------------------------------------- |
| `R_MTU3_Open`            | MTU3 module open function                                        |
| `R_MTU3_Stop`            | Stop the MTU3 module                                             |
| `R_MTU3_Start`           | Start the MTU3 module                                            |
| `R_MTU3_Reset`           | Reset the MTU3 Phase Count timer                                 |
| `R_MTU3_PeriodSet`       | Sets period value provided.                                      |
| `R_MTU3_DutyCycleSet`    | Set the duty cycle                                               |
| `R_MTU3_CompareMatchSet` | Sets the value of the compare match function                     |
| `R_MTU3_InfoGet`         | Get information such as MTU3 timer cycle settings.               |
| `R_MTU3_StatusGet`       | Get the status of MTU3 timer such as timer count value.          |
| `R_MTU3_CounterSet`      | Sets the MTU3 Phase Count timer counter value                    |
| `R_MTU3_OutputEnable`    | Enable output for MTIOCA and/or MTIOCB.                          |
| `R_MTU3_OutputDisable`   | Disable output for MTIOCA and/or MTIOCB.                         |
| `R_MTU3_Enable`          | Enable external event triggers to capture counters               |
| `R_MTU3_Disable`         | Disable external event triggers that capture counters            |
| `R_MTU3_AdcTriggerSet`   | Sets the compare match value for the A/D converter start request |
| `R_MTU3_CallbackSet`     | User callback function                                           |
| `R_MTU3_Close`           | MTU3 module close function                                       |

# 6. How the sample application works

## 6.1 How the EWARM version works

Build the sample program and load it into RAM using IAR Embedded Workbench.

Note: Please install FSP Smart Configurator in advance.
Please search r01an6434 (documentation number) on www.renesas.com/contact/

1. Open a sample project.
2. Open [FSP Smart Configurator].
   Note: Smart Configurator must be registered in advance in [Tools] - [Configure Tools…].
   [Tools] - [Configure Tools…] select [New] and enter the following:
   - Menu Text: `FSP Smart Configurator`
   - Command: `$RASC_EXE_PATH$`
   - Argument: `--compiler IAR configuration.xml`
   - Initial Directory: `$PROJ_DIR$`
   Specify the absolute installation path of [rasc.exe] in `RASC_EXE_PATH` in [buildinfo.ipcf].
3. Click [Generate Project Content] to generate the code.
4. Select [Rebuild All] from the [Project] menu to rebuild the project.
5. Press the [RESET] switch on the RSK board.
6. After connecting the board and I-jet, select [Download and Debug] from the [Project] menu.
7. Select [Go] from the [Debug] menu to run the program.

## 6.2 How the GCC version works

Build the sample program and load it into RAM using Renesas Electronics e²studio.

Note: Please install e²studio and apply FSP_Packs in advance.
Please search r01an6434 (documentation number) on www.renesas.com/contact/.

1. Import the sample project. After launching e²studio, select [File] → [Import] → [Existing Projects into Workspace].
   Check [Select root directory:], select [mtu3_phase_count_rzt2l_rsk_ep], then select [Finish].
2. Open "configuration.xml" of the project.
3. Click [Generate Project Content] to generate the code.
4. Select your project and run the build.
5. Press the [RESET] switch on the RSK board.
6. After connecting the board and J-Link, start debugging by following the steps below.
   1. Select [Debug Configurations...] from the [Run] menu.
   2. In the [Renesas GDB Hardware Debugging] → [mtu3_phase_count_rzt2l_rsk_ep Debug_Flat] item, press [Debug].
   3. The dialog will be displayed. Please switch to the debug screen.
7. Debugging starts when you press the [Resume] button, and the program is interrupted at `main();` in `main.c`. 
   Press the [Resume] button again to run the program.

## 6.3 How the sample application works

This sample program will communicate with a PC, so the preparations for its execution will be
explained.

1. Start the terminal software on the host PC and set the serial port as follows.
   (When using COM7 with Tera Term)

Figure 6.14 Serial port settings

| Item           | Setting                  |
| -------------- | ------------------------ |
| Port           | COM7                     |
| Speed          | 115200                   |
| Data           | 8 bit                    |
| Parity         | none                     |
| Stop bits      | 1 bit                    |
| Flow control   | none                     |
| Transmit delay | 0 msec/char, 0 msec/line |

### 6.3.1 Operation

When the sample program is executed and communication becomes possible, the sample program
menu will be displayed on the terminal software.

Note: Enter commands in lower case only.

Figure 6.15 Display of terminal software after running the sample program

![Display_of_terminal_software.png](./images/Display_of_terminal_software.png)

#### 6.3.1.1 Count Get operation

In the state of Figure 6.15 input "g" and press [Enter] to read the MTU3 counter value.

Figure 6.16 Count Get mode input example

![Count_Get_mode.png](./images/Count_Get_mode.png)

#### 6.3.1.2 Count Set operation

In the state of Figure 6.15 input "s" and press [Enter] to transition to setting mode.
In setting mode, enter the set counter value as shown in the figure below.

Note: If you enter 5 or more characters for the data, the 4th character for the data
counted from the beginning will be used for writing.

e.g. For "Data: 12345"  
The data is "1234".

Figure 6.17 Count Set mode input example

![Count_Set_mode_1.png](./images/Count_Set_mode_1.png)
![Count_Set_mode_2.png](./images/Count_Set_mode_2.png)

#### 6.3.1.3 Count Reset operation

In the state of Figure 6.15 input "r" and press [Enter] to clear the MTU3 counter value.

Figure 6.18 Count Reset mode input example

![Count_Reset_mode.png](./images/Count_Reset_mode.png)

# 7. About phase counting mode

The operation of each mode of the phase counting mode is shown below.

In the condition tables, `rise` is a rising edge and `fall` is a falling edge.
`MTCLKA` / `MTCLKB` are the MTU1 pins. The same rows also apply to `MTCLKC` / `MTCLKD`
of MTU2. `PCB[1:0]` is `MTUn.TCR2.PCB[1:0]` (n = 1, 2).

## 7.1 Phase counting mode 1

Figure 7.1 Phase count mode 1

![Phase_count_mode_1.png](./images/Phase_count_mode_1.png)

## 7.2 Phase counting mode 2

Figure 7.2 Phase count mode 2 waveform

![Phase_count_mode_2_waveform.png](./images/Phase_count_mode_2_waveform.png)

![Phase_count_mode_2_counting.png](./images/Phase_count_mode_2_counting.png)

## 7.3 Phase counting mode 3

Figure 7.4 Phase count mode 3 waveform

![Phase_count_mode_3_waveform.png](./images/Phase_count_mode_3_waveform.png)

![Phase_count_mode_3_counting.png](./images/Phase_count_mode_3_counting.png)

## 7.4 Phase counting mode 4

Figure 7.6 Phase count mode 4

![Phase_count_mode_4.png](./images/Phase_count_mode_4.png)

## 7.5 Phase counting mode 5

Figure 7.7 Phase count mode 5 waveform

![Phase_count_mode_5_waveform.png](./images/Phase_count_mode_5_waveform.png)

![Phase_count_mode_5_counting.png](./images/Phase_count_mode_5_counting.png)

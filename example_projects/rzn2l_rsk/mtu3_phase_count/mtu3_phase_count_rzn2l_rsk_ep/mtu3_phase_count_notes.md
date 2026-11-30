RZ/N2L Group MTU3 Phase Count Sample Program

# Introduction

This application note uses the Multi-Function Timer Pulse Unit 3 (MTU3) phase counting mode
feature of the RZ/N2L.

This is a sample program that counts the number of pulses of a two-phase encoder (A phase,
B phase) using the phase counting mode (phase counting mode 1) function.

The main functions of the MTU3 Phase Count Mode (MTU3 Phase Count) sample program are
shown below.

- Command input from the terminal acquires the count value of the two-phase encoder
  (A phase, B phase) pulse number, sets the count value, and resets the count value

**Target Device:** RZ/N2L Group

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

## 1.1 RZ/N2L operating environment

![Operating Environment](./images/Operating_Environment_(RZN2L).png)

Figure 1.1 Operating Environment (RZ/N2L)

| Function | Connector | Pin           | Signal               | Condition                                     |
| -------- | --------- | ------------- | -------------------- | --------------------------------------------- |
| SCI      | CN16      | TXD0(P16_5)   | UART_USB_TX          | USB on Renesas Starter Kit+ for RZ/N2L        |
|          |           | RXD0(P16_6)   | UART_USB_RX          |                                               |
| MTU3     | JA2-A-25  | MTCLKA(P13_5) | DIP_SW2_18_M1_TRCCLK | Pin header on Renesas Starter Kit+ for RZ/N2L |
|          | JA2-A-26  | MTCLKB(P13_6) | DIP_SW1_18_M1_TRDCLK |                                               |

## 1.1.1 Switch Setting

SW4

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   |
| --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | ON  | ON  | OFF | OFF | ON  | ON  |

SW8

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| OFF | ON  | OFF | ON  | OFF | OFF | ON  | OFF | OFF | ON  |

SW11

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | OFF | OFF | ON  | OFF | ON  | OFF | OFF | ON  |

## 1.1.2 Jumper Setting

Table 1.2 Renesas Starter Kit+ for RZ/N2L jumper setting

| No  | Jumper number | Setting                                |
| --- | ------------- | -------------------------------------- |
| 1   | CN17          | Jumper 2-3 short                       |
| 2   | CN29          | Jumper 1-2 short                       |
| 3   | J9            | Jumper 1-2 short (When using JTAG)     |
|     |               | Jumper 1-2 open (When using J-Link OB) |

# 2. Operating Environment

The sample program covered in this application note is for the environment below.

Table 2.1 Operating Environment

| Item                               | Description                                                                                                            |
| ---------------------------------- | ---------------------------------------------------------------------------------------------------------------------- |
| Board                              | Renesas Starter Kit+ for RZ/N2L                                                                                        |
| MPU                                | RZ/N2L Group (R9A07G084M04GBG)                                                                                         |
| Motor                              | MB057GA003                                                                                                             |
| Encoder                            | MB057GA140                                                                                                             |
| Conversion board                   | RS-485 board                                                                                                           |
| Operating frequency                | CPU Core0: 400 MHz (Arm® Cortex®-R52)                                                                                  |
| Operating voltage                  | 3.3 V / 1.8 V / 1.1 V                                                                                                  |
| Integrated development environment | IAR Embedded Workbench for ARM 9.60.3 + patch (Smart Configurator + RZ_FSP_Packs_v4.3.0); e²studio_2026-10 with RZ FSP |
| Toolchain version                  | GNU ARM Embedded: 13.3.1 arm-13-24                                                                                     |
| Emulator                           | IAR Systems I-jet; SEGGER J-Link Base Ver.11.0                                                                         |
| Flexible Software Package (FSP)    | RZ FSP version 4.3.0                                                                                                   |

# 3. Peripheral Functions

The basics of the operating modes, Serial communication interface (SCI), Multi-Function Timer
Pulse Unit 3 (MTU3), and general I/O ports are described in the RZ/N2L Group User's Manual.

# 4. Hardware

## 4.1 Hardware Configuration

The hardware configuration is shown below.

![Hardware Configuration](./images/Hardware_Configuration_(RZN2L).png)

Figure 4.1 Hardware Configuration (RZ/N2L)

## 4.2 Pins

The following table shows the pins and functions.

Table 4.1 Pins and Functions (RZ/N2L)

| Pin name                     | I/O    | Function                         |
| ---------------------------- | ------ | -------------------------------- |
| TXD0(P16_5)                  | Output | Send data to terminal            |
| RXD0(P16_6)                  | Input  | Receive data from terminal       |
| DIP_SW2_18_M1_TRCCLK (P13_5) | Input  | Two-phase encoder Phase A signal |
| DIP_SW1_18_M1_TRDCLK (P13_6) | Input  | Two-phase encoder Phase B signal |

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

![Software Configuration](./images/Software_Configuration.png)

Figure 5.1 Software Configuration

## 5.3 Application

## 5.3.1 Constants

Table 5.1 shows the Constants.

Table 5.1 Constants

| Constant Name           | Setting Value | Description                                          |
| ----------------------- | ------------- | ---------------------------------------------------- |
| `CHARACTER_LENGTH_BYTE` | 20            | Maximum data length of character string (unit: Byte) |
| `DATA_LENGTH_BYTE`      | 2             | Maximum data length that can be entered (unit: Byte) |

## 5.3.2 Main function

Figure 5.2 shows the flowchart of the main function.

![FLOWCHART_1](./images/FLOWCHART_1.png)

Figure 5-2 FLOWCHART (Initialize, Mode select)

![FLOWCHART_2](./images/FLOWCHART_2.png)

Figure 5-2 FLOWCHART (Set instruction)

## 5.4 FSP driver functions

## 5.4.1 SCI module functions

Table 5.3 lists the functions to be used.

Please refer to "RZ/N2L Flexible Software Package Documentation" for the function details.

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

## 5.4.2 MTU3 Phase Count module functions

Table 5.4 lists the functions to be used.

Please refer to "RZ/N2L Flexible Software Package Documentation" for the function details.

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
Please search r01an6434 (documentation number) on www.renesas.com/contact/.

1. Open a sample project.
2. Open "RZ Smart Configurator".

    Note: Smart Configurator must be registered in advance in [Tools] - [Configure Tools…].
    [Tools] - [Configure Tools…] select [New] and enter the following:

    | Item              | Value                              |
    | ----------------- | ---------------------------------- |
    | Menu Text         | FSP Smart Configurator             |
    | Command           | `$RASC_EXE_PATH$`                  |
    | Argument          | `--compiler IAR configuration.xml` |
    | Initial Directory | `$PROJ_DIR$`                       |

    Specify the absolute installation path of [rasc.exe] in `RASC_EXE_PATH` in [buildinfo.ipcf].

3. Click "Generate Project Content" to generate the code.
4. Select "Rebuild All" from the "Project" menu to rebuild the project.
5. Press the "RESET" switch on the RSK board.
6. After connecting the board and I-jet, select "Download and Debug" from the "Project" menu.
7. Select "Go" from the "Debug" menu to run the program.

## 6.2 How the GCC version works

Build the sample program and load it into RAM using Renesas Electronics e²studio.

Note: Please install e²studio and apply FSP in advance.
Please search r01an6434 (documentation number) on www.renesas.com/contact/.

1. Import the sample project. After launching e2studio, select [File] - [Import] - [Existing Projects into Workspace].
    Check [select root directory], select [mtu3_phase_count_rzn2l_rsk_ep], then select [Finish].
2. Open "configuration.xml" of the project.
3. Click "Generate Project Content" to generate the code.
4. Select your project and run the build.
5. Press the "RESET" switch on the RSK board.
6. After connecting the board and J-Link, start debugging by following the steps below.
    1. Select "Debug Configurations..." from the "Run" menu.
    2. In the [Renesas GDB Hardware Debugging] - [mtu3_phase_count_rzn2l_rsk_ep.elf] item, press [Debug].
    3. The following dialog will be displayed. Please switch to the debug screen.
7. Debugging starts when you press the "Resume" button, and the program is interrupted at `hal_entry();` in `main.c`. 
    Press the "Resume" button again to run the program.

## 6.3 How the sample application works

This sample program will communicate with a PC, so the preparations for its execution will be explained.

1. Start the terminal software on the host PC and set the serial port as follows. (When using COM7 with Tera Term)

| Item           | Setting                  |
| -------------- | ------------------------ |
| Port           | COM7                     |
| Speed          | 115200                   |
| Data           | 8 bit                    |
| Parity         | none                     |
| Stop bits      | 1 bit                    |
| Flow control   | none                     |
| Transmit delay | 0 msec/char, 0 msec/line |

## 6.3.1 Operation

When the sample program is executed and communication becomes possible, the sample program
menu will be displayed on the terminal software.

Note: Enter commands in lower case only.

![Display_of_terminal_software](./images/Display_of_terminal_software.png)

Figure 6.15 Display of terminal software after running the sample program


## 6.3.1.1 Count Get operation

In the state of Figure 6.15 input "g" and press [Enter] to read the MTU3 counter value.

![Count_Get_mode](./images/Count_Get_mode.png)

Figure 6.16 Count Get mode input example

## 6.3.1.2 Count Set operation

In the state of Figure 6.15 input "s" and press [Enter] to transition to setting mode.
In setting mode, enter the set counter value as shown in the figure below.

Note: If you enter 5 or more characters for the data, the 4th character for the data
counted from the beginning will be used for writing.

e.g. For "Data: 12345"  
The data is "1234"

![Count_Set_mode_1](./images/Count_Set_mode_1.png)
![Count_Set_mode_2](./images/Count_Set_mode_2.png)

Figure 6.17 Count Set mode input example

## 6.3.1.3 Count Reset operation

In the state of Figure 6.15 input "r" and press [Enter] to clear the MTU3 counter value.

![Count_Reset](./images/Count_Reset.png)

Figure 6.18 Count Reset

# 7. About phase counting mode

The operation of each mode of the phase counting mode is shown below.

## 7.1 Phase counting mode 1

![Phase_count_mode_1](./images/Phase_count_mode_1.png)

Figure 7.1 Phase count mode 1

## 7.2 Phase counting mode 2

![Phase_count_mode_2_waveform](./images/Phase_count_mode_2_waveform.png)

Figure 7.2 Phase count mode 2 waveform

![Phase_count_mode_2_counting_conditions](./images/Phase_count_mode_2_counting_conditions.png)

Figure 7.3 Phase count mode 2 counting conditions


## 7.3 Phase counting mode 3

![Phase_count_mode_3_waveform](./images/Phase_count_mode_3_waveform.png)

Figure 7.4 Phase count mode 3 waveform

![Phase_count_mode_3_counting_conditions](./images/Phase_count_mode_3_counting_conditions.png)

Figure 7.5 Phase count mode 3 counting conditions

## 7.4 Phase counting mode 4

![Phase_count_mode_4](./images/Phase_count_mode_4.png)

Figure 7.6 Phase count mode 4

## 7.5 Phase counting mode 5

![Phase_count_mode_5_waveform](./images/Phase_count_mode_5_waveform.png)

Figure 7.7 Phase count mode 5 waveform

![Phase_count_mode_5_counting_conditions](./images/Phase_count_mode_5_counting_conditions.png)

Figure 7.8 Phase count mode 5 counting conditions

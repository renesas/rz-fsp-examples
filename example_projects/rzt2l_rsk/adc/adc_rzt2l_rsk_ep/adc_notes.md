RZ/T2L Group ADC Sample Program

# Introduction

This application note explains a sample program that performs A/D conversion by using the 12-bit
successive approximation A/D converter of RZ/T2L group products.

The major features of the ADC sample program are listed below.

-   The input voltage to the potentiometer is A/D converted.
-   Conversion results are classified into four scales, which are displayed to each of LED0, LED2, LED4 and
    LED5.

**Target Device:** RZ/T2L Group

When applying the sample program covered in this application note to another microcomputer,
modify the program according to the specifications for the target microcomputer and conduct
an extensive evaluation of the modified program.

# 1. Specifications

Table 1.1 shows peripheral Functions and Applications, and Figure 1.1 shows the Operating Environment.

Table 1.1 Peripheral Functions and Applications

| Peripheral Function   | Application                                   |
| --------------------- | --------------------------------------------- |
| A/D converter (ADC12) | 12-bit successive approximation A/D converter |

Figure 1.1 Operating Environment

![Operating_Environment.png](./images/Operating_Environment.png)

| Function | Connector        | Pin | Signal | Condition                                        |
| -------- | ---------------- | --- | ------ | ------------------------------------------------ |
| ADC      | Potentiometer R5 | -   | AN000  | Potentiometer on Renesas Starter Kit+ for RZ/T2L |

## 1.1 Switch Setting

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
| OFF | OFF | ON  | OFF | OFF | ON  | OFF | OFF | OFF | ON  |

SW8

| 1   | 2   | 3   | 4   | 5   | 6   | 7   | 8   | 9   | 10  |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| ON  | OFF | OFF | ON  | OFF | OFF | OFF | OFF | ON  | OFF |

## 1.2 Jumper Setting

Table 1.2 Renesas Starter Kit+ for RZ/T2L jumper setting

| No  | Jumper number | Setting      |
| --- | ------------- | ------------ |
| 1   | CN18          | Jumper short |
| 2   | CN23          | Jumper short |

# 2. Operating Environment

The sample code covered in this application note is for the environment below.

Table 2.1 Operating Environment

| Item                               | Description                                                                                                                                                              |
| ---------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| Board                              | Renesas Starter Kit+ for RZ/T2L                                                                                                                                          |
| Microcomputer                      | RZ/T2L Group                                                                                                                                                             |
| Operating frequency                | CPU: 800 MHz (Arm® Cortex®-R52)                                                                                                                                          |
| Operating voltage                  | 3.3 V / 1.8 V / 1.1 V                                                                                                                                                    |
| Integrated development environment | Manufactured by IAR Systems: Embedded Workbench for ARM 9.60.3 + patch (Smart Configurator + RZ_FSP_Packs_v4.3.0); Manufactured by RENESAS: e²studio_2026-10 with RZ FSP |
| Emulator                           | Manufactured by IAR Systems: I-jet; Manufactured by SEGGER: J-Link Base Ver.11.0                                                                                         |
| Flexible Software Package (FSP)    | RZ FSP version 4.3.0                                                                                                                                                     |

# 3. Peripheral Functions

The basics of the operating modes, 12-bit successive approximation A/D converter (ADC12), interrupt
controller unit (ICU), and general I/O ports are described in the RZ/T2L Group User's Manual.

# 4. Hardware

## 4.1 Hardware Configuration

Figure 4.1 shows the hardware configuration.

Figure 4.1 Hardware Configuration

![Hardware_Configuration.png](./images/Hardware_Configuration.png)

## 4.2 Pins

Table 4.1 shows the pins and functions.

Table 4.1 Pins and Functions

| Pin name | Input/Output | Function      |
| -------- | ------------ | ------------- |
| AN000    | Input        | ADC Unit0 Ch0 |
| P20_3    | Output       | User LED2     |
| P20_4    | Output       | User LED5     |
| P21_3    | Output       | User LED0     |
| P21_6    | Output       | User LED4     |

# 5. Software

## 5.1 Operation Outline

Table 5.1 Operation Outline presents a functional overview of the ADC sample program.

Table 5.1 Operation Outline

<table>
<thead>
<tr>
<th>Item</th>
<th>Description</th>
</tr>
</thead>
<tbody>
<tr>
<td>Key functions</td>
<td>12-bit successive approximation A/D converter.</td>
</tr>
<tr>
<td>ADC sampling and LED display</td>
<td>
<p>This ADC sample program displays the LED meter, based on the A/D conversion result.</p>
<table>
<thead>
<tr>
<th>Measurement target</th>
<th>Operation of sample software</th>
<th></th>
<th></th>
</tr>
<tr>
<th></th>
<th>Analog Input pin</th>
<th>A/D Start trigger</th>
<th>How to wait for scan end.</th>
</tr>
</thead>
<tbody>
<tr>
<td>On board Potentiometer</td>
<td>AN000</td>
<td>Software trigger</td>
<td>ADC0 scan end interrupt</td>
</tr>
</tbody>
</table>
<p>The LED display changes depending on the voltage.</p>
<img alt="LED_display_changes.png" src="./images/LED_display_changes.png">
<p>The sample program collects the ADC values of <code>ADC_SAMPLE_COUNT</code> times and averages them.</p>
</td>
</tr>
<tr>
<td>Clock</td>
<td>ADC source clock = 25 MHz</td>
</tr>
</tbody>
</table>

## 5.2 System Block Diagram

Figure 5.1 shows the software configuration of this sample program.

Figure 5.1 Software Configuration

![Software_Configuration.png](./images/Software_Configuration.png)

## 5.3 Application

### 5.3.1 Constants

Table 5.2 shows the Constants.

Table 5.2 Constants

| Constant Name        | Setting Value | Description                                                                          |
| -------------------- | ------------- | ------------------------------------------------------------------------------------ |
| `ADC_LEVEL0`         | 820u          | Threshold equivalent to 0.36 V (1.8 V * 1/5)                                         |
| `ADC_LEVEL1`         | 1639u         | Threshold equivalent to 0.72 V (1.8 V * 2/5)                                         |
| `ADC_LEVEL2`         | 2458u         | Threshold equivalent to 1.08 V (1.8 V * 3/5)                                         |
| `ADC_LEVEL3`         | 3277u         | Threshold equivalent to 1.44 V (1.8 V * 4/5)                                         |
| `ADC_SAMPLE_COUNT`   | 5             | The number of data when calculating the average value. Please set the value of 3~18. |
| `ADC_SAMPLE_MIN_VAL` | 0             | ADC value range (min)                                                                |
| `ADC_SAMPLE_MAX_VAL` | 4095          | ADC value range (max)                                                                |

### 5.3.2 Main function

Figure 5.2 shown flowchart of the main function flowchart.

Figure 5.2 FLOWCHAT（1/2）

![FLOWCHAT_1of2.png](./images/FLOWCHAT_1of2.png)

![FLOWCHAT_2of2.png](./images/FLOWCHAT_2of2.png)

## 5.4 ADC functions

Table 5.4 lists the ADC functions.
For function details, refer to "RZ Flexible Software Package Documentation".

Table 5.4 ADC Function list

| Function                      | Description                                         |
| ----------------------------- | --------------------------------------------------- |
| `R_ADC_Open()`                | ADC open function                                   |
| `R_ADC_ScanCfg()`             | Configures the ADC scan parameters                  |
| `R_ADC_CallbackSet()`         | callback function                                   |
| `R_ADC_ScanStart()`           | ADC start function                                  |
| `R_ADC_ScanStop`              | ADC stop function                                   |
| `R_ADC_StatusGet()`           | ADC status getting function                         |
| `R_ADC_Read()`                | AD conversion results reading function              |
| `R_ADC_Read32()`              | Reads conversion results as a 32-bit result         |
| `R_ADC_SampleStateCountSet()` | Sets the sample state count for individual channels |
| `R_ADC_InfoGet()`             | Read the result of the set channel                  |
| `R_ADC_Close()`               | ADC close function                                  |

## 5.5 Sample program build procedure

### 5.5.1 EWARM

1.  Start EWARM.
2.  Select [File] - [Open Workspace] from the EWARM menu, and select [adc_rzt2l_rsk_ep.eww] in the project folder.
3.  Start the Smart Configurator from [Tools].
    -   The Smart Configurator must be registered in advance under [Tools] - [Configure Tools].
    -   Menu Text: `FSP Smart Configurator`
    -   Command: `$RASC_EXE_PATH$`
    -   Argument: `--compiler IAR configuration.xml`
    -   Initial Directory: `$PROJ_DIR$`
4.  Specify the absolute installation path of [rasc.exe] in `RASC_EXE_PATH` in [buildinfo.ipcf].
5.  Generate the code in the Smart Configurator.
6.  Select [Project] - [Rebuild All] from the EWARM menu to build the project.

### 5.5.2 e2 studio

1.  Start e2 studio.
2.  Select [File] - [Import] - [Existing Projects into Workspace] from the e2 studio menu.
3.  Select [Select root directory], click the [Browse] button, and select the project folder.
4.  Make sure that only one [Projects] checkbox is selected, and click the [Finish] button.
5.  Generate the code in the Smart Configurator.
6.  Select [Project] - [Build All] from the e2 studio menu to build the project.

## 5.6 Execution procedure of sample program

After executing the [5.5 Sample program build procedure](#55-sample-program-build-procedure),
connect the target board and debugger correctly and perform the following operations.

-   Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

### 5.6.1 EWARM

1.  Select [Project] - [Download and Debug] from the EWARM menu. 
    The program will break at `main();` in `main.c`.
2.  Select [Debug] - [Go] from the EWARM menu to run the application program.

### 5.6.2 e2 studio

1.  Select [Run] - [Debug Configurations] from the e2 studio menu.
2.  Select [Renesas GDB Hardware Debugging] - [adc_rzt2l_rsk_ep Debug_Flat]. 
    The program will break at `system_init();` in `startup_core.c`.
3.  Click the [Resume] button. 
    The program will break at `main();` in `main.c`.
    Click the [Resume] button again to run the application program.

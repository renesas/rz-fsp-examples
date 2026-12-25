/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This sample program initializes SCI0 as a UART after connecting to the board for debugging.
    After debug connection to Evaluation board, this sample program initializes TSU function.
    Start TSU and perform temperature measurements.

    Relationship between SCRR register and temperature
    -   The following is from "Temperature Sensor Characteristics" in "RZ/T2H and RZ/N2H Groups User's Manual:Hardware".
        Temperature slope : 0.0625 ℃/LSB
        Output code(at 25C) : 1751(SCRR register)

        SCRR increases by +16 per 1℃ increase.
        In the case of 36℃, the SCRR value is "1751(25℃) + 11(℃) * 16 = 1927".

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM A-Profile (AArch64 bare-metal): Version 13.2 rel1
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    -   Target board
        : RZ/N2H Evaluation board

    -   Target Core
        : Cortex-A55 Core0

    -   Boot mode
        : RAM execution

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication)
        : USB Type-C cable supporting power delivery(PD) and 15V/3A DC (for power supply)
        : AC adapter for USB supporting 15V/3A

4. Hardware Configurations:
    -   The operating mode of the RZ/N2H
        DSW3.1  : ON
        DSW3.2  : OFF
        DSW3.3  : ON

    -   CPU0 ATCM wait cycle = 1 wait cycle
        DSW3.4  : OFF

    -   Reception of UART data for USB-to-serial conversion
        DSW9.1  : ON
        DSW9.2  : OFF

    -   Transmission of UART data for USB-to-serial conversion
        DSW9.3  : ON
        DSW9.4  : OFF

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        Connect the CN26 port on the board to the PC using a USB Micro-B cable for J-Link OB debugging.
        For power supply and further connection details, refer to Getting Started with Flexible Software Package
        (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN27 port on the board to the PC using a USB Mini-B cable for serial terminal communication.

6. Verifying Operations:
    The details of the operation flow are shown below.

    1.  Start the debugging and sample program as hal_entry().

    2.  R_SCI_UART_Open() initialize SCI0 settings.

    3.  Start configuring and testing TSU program().

    4.  R_TSU_B_ScanStart() is executed and A/D conversion start.

    5.  Confirm the completion of A/D conversion using R_TSU_B_StatusGet().

    6.  After A/D conversion is completed, read the measurement results using R_TSU_B_Read().

    7.  Calculate the temperature from the measurement results.

    -   EWARM environment

    1.  Connect the CN26 port on the board to the PC using a USB Micro-B cable (J-Link OB) and start EWARM.

    2.  Select [File]-[Open Workspace] from the EWARM menu,
        and open "tsu_rzn2h_evk_ca55_0_ep.eww" in the project folder.

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].
    
            Menu Text           : "FSP Smart Configurator"
            Command             : "$RASC_EXE_PATH$"
            Argument            : "--compiler IAR configuration.xml"
            Initial Directory   : "$PROJ_DIR$"
    
        -   Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Generate the code in the Smart Configurator.

    5.  Select [Project]-[Rebuild All] from the EWARM menu.

    6.  While the board and J-Link OB (CN26) are connected, select [Project]-[Download and Debug]
        from the EWARM menu.

    7.  Select [Debug]-[Go] from the EWARM menu to run the program.

    -   e²studio environment

    1. Connect J-Link OB (CN26 USB Micro-B) and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select tsu_rzn2h_evk_ca55_0_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Right click the "tsu_rzn2h_evk_ca55_0_ep" node and select [Build Project] to build the project.

    5.  Right click the "tsu_rzn2h_evk_ca55_0_ep" node in the [Project Explorer] view
        and select the [Debug As] → [Renesas GDB Hardware Debugging] menu.

    6.  Click "Yes" in the "Proceed with launch?" window.

    7.  Click "Switch" in the "Confirm Perspective Switch" window.

    8.  The program will break at "system_init();"in startup_core.c of "tsu_rzn2h_evk_ca55_0_ep".
        Press the "Resume" button.

    9.  The program will break at "hal_entry();"in main.c of "tsu_rzn2h_evk_ca55_0_ep".
        Press the "Resume" button.

Note:
1.  This sample program is a program that displays TSU test results on a PC (terminal software) via a COM port.
    Set the serial port as follows.
    Port            :   When connected to a PC via a USB serial port, you will see two COM ports.
                        Connect to the smaller numbered COM port of the two ports.
                        If no characters are output to the terminal when the program is running, 
                        try connecting the other COM.
    Baud rate       :   115200
    Data            :   8bit
    Parity          :   None
    Stop            :   1bit
    Flow control    :   none

2.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

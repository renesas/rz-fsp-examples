/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After starting debugging, if you connect a memory device, 
    the host will write TESTFILE.txt file to the memory device.
    After writing, read the TESTFILE.txt file.
    * The content of TESTFILE.txt is a list of 10kB character data.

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
        : IAR I-jet (for debugging in IAR EWARM)
        : USB Type-C cable supporting power delivery(PD) and 15V/3A DC (for power supply)
        : AC adapter for USB supporting 15V/3A
        : SD Card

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

    -   Use SD Slot(CN21)
        DSW5.1  : OFF
        DSW5.2  : ON

        DSW15.1 : OFF
        DSW15.2 : ON
        DSW15.3 : OFF
        DSW15.4 : ON

        DSW17.5 : OFF
        DSW17.6 : ON
        DSW17.7 : OFF
        DSW17.8 : ON

        JP23    : 3-4 short

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN27 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Connect the SD card to the SD Slot (CN21).

6. Verifying Operations:
    The details of the operation flow are shown below.

    1.  Start the debugging and sample program as hal_entry().

    2.  Create file data(ASCII code 33 to 126, 10240 bytes) and init read buffer.

    3.  R_SCI_UART_Open() initializes SCI0 as UART settings.

    4.  RM_FREERTOS_PLUS_FAT_Open() is executed and initializes lower layer media device settings.

    5.  RM_FREERTOS_PLUS_FAT_MediaInit() is executed and initialize the media and the disk.

    6.  RM_FREERTOS_PLUS_FAT_DiskInit() is executed and initialize one disk for each partition used in the application.

    7.  The terminal will display the following and wait for your input.

        [Terminal Display]
            [INFO] To mount the SD card, it needs to be partitioned and formatted.
            [PROMPT] Do you want to format the SD card?
                [1] Format the SD card (FAT32)
                [2] Mount without formatting
                [3] Cancel and exit program
            Enter your choice >

    8.  Program processing changes depending on the value you enter.
        When [1] is selected, the case is STATE_FORMAT.
        When [2] is selected, the case is STATE_MOUNT.
        When [3] is selected, the case is STATE_REMOVE.

        Case : STATE_FORMAT
            1.  FF_Partition() is executed and the partitions of a disk are created/initialized.
            2.  FF_FormatDisk() is executed and a partition of a disk is formatted.
            3.  Set the g_state variable to "STATE_MOUNT".

        Case : STATE_MOUNT
            1.  FF_Mount() is executed and mounts by the Specified partition, (FF_IOManager_t object) provided.
            2.  If the mount fails, set the g_state variable to "STATE_REMOVE".
                If the mount succeeds, set the g_state variable to "STATE_DATA_WRITE".

        Case : STATE_DATA_WRITE
            1.  FF_FS_Add() is executed and adds a mounted partition to the FreeRTOS-Plus-FAT virtual file system.
            2.  ff_fopen() is executed and open a source file(TESTFILE.txt) for writing.
            3.  If opening the file fails, set the g_state variable to "STATE_FINISH".
                If opening the file succeeds, ff_fwrite() is executed and the file data is written.
            4.  ff_fclose() is executed and the file is closed.
            5.  Set the g_state variable to "STATE_FILE_READ".

        Case : STATE_FILE_READ
            1.  ff_fopen() is executed and open a source file(TESTFILE.txt) for reading.
            2.  If opening the file fails, set the g_state variable to "STATE_FINISH".
                If opening the file succeeds, ff_fread() is executed and the file data is read.
            3.  ff_fclose() is executed and the file is closed.
            4.  Verify the read data.
            5.  If the verification is successful, set the g_state variable to "STATE_REMOVE".

        Case : STATE_REMOVE
            1.  FF_Unmount () is executed, unmounts the active partition.
            2.  Set the g_state variable to "STATE_FINISH".

        Case : STATE_FINISH
            1.  The end of the program is displayed on the terminal.

    -   EWARM environment

    1.  Connect ICE and start EWARM.

    2.  Select [File]-[Open Workspace] from the EWARM menu,
        and open "FreeRTOSplusFAT_sdhi_rzn2h_evk_ca55_0_ep.eww" in the project folder.

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

            Menu Text           : "FSP Smart Configurator"
            Command             : "$RASC_EXE_PATH$"
            Argument            : "--compiler IAR configuration.xml"
            Initial Directory   : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Select [Project]-[Rebuild All] from the EWARM menu.

    5.  Select [Project]-[Download and Debug] from the EWARM menu.

    6.  Select [Debug]-[Go] from the EWARM menu to run the program.

    Note:
        To check memory with EWARM, set it as follows.
        1.  Select [I-jet]-[Memory Configuration] from the EWARM menu.
        2.  Select [New] under "Used ranges" from the Memory Configuration .
        3.  Set the "Start address" and "End address" in "Memory range" from Edit Memory Range as follows.
            Start address   : 0x10200000
            End address     : 0x103FFFFF

    -   e²studio environment

    1.  Connect ICE and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select FreeRTOSplusFAT_sdhi_rzn2h_evk_ca55_0_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Right click the "FreeRTOSplusFAT_sdhi_rzn2h_evk_ca55_0_ep" node and select [Build Project] to build the project.

    5.  Right click the "FreeRTOSplusFAT_sdhi_rzn2h_evk_ca55_0_ep" node in the [Project Explorer] view
        and select the [Debug As] → [Renesas GDB Hardware Debugging] menu.

    6.  Click "Yes" in the "Proceed with launch?" window.

    7.  Click "Switch" in the "Confirm Perspective Switch" window.

    8.  The program will break at "system_init();"in startup_core.c of "FreeRTOSplusFAT_sdhi_rzn2h_evk_ca55_0_ep".
        Press the "Resume" button.

    9.  The program will break at "hal_entry();"in main.c of "FreeRTOSplusFAT_sdhi_rzn2h_evk_ca55_0_ep".
        Press the "Resume" button.

Note:
1.  This sample program is a program that displays FreeRTOSplusFAT_sdhi test results 
    on a PC (terminal software) via a COM port.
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

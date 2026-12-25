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
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    -   Target board
        : RZ/N2H Evaluation board

    -   Target Core
        : Cortex-R52 CPU0

    -   Boot mode
        : RAM execution

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication)
        : USB Type-C cable supporting power delivery(PD) and 15V/3A DC (for power supply)
        : AC adapter for USB supporting 15V/3A
        : USB flash memory

4. Hardware Configurations:
    -   The operating mode of the RZ/N2H
        DSW3.1  : ON
        DSW3.2  : OFF
        DSW3.3  : ON

    -   CPU0 ATCM wait cycle = 1 wait cycle
        DSW3.4  : OFF

    -   Reception of UART data for USB-to-serial conversion
        DSW5.8  : OFF

        DSW9.5  : ON
        DSW9.6  : OFF

    -   Transmission of UART data for USB-to-serial conversion
        DSW9.7  : ON
        DSW9.8  : OFF

    -   Use USB Host(CN7)
        DSW2.5  : ON

        DSW5.8  : OFF

        DSW14.1 : ON
        DSW14.2 : OFF
        DSW14.3 : ON
        DSW14.4 : OFF
        DSW14.5 : ON
        DSW14.6 : OFF

        DSW16.3 : OFF
        DSW16.4 : ON

5. Hardware Connections:
    (1) Connect the CN13 port on evaluation board to a 15V3A power source using a USB Type-C cable for board power supply.
    (2) Connect the CN26 port on evaluation board to the PC using micro-USB cable for debugging.
    (3) Connect the CN27 port on evaluation board to the PC using Mini-USB cable for serial terminal communication.
    (4) Slide the power switch SW1 "POWER_SW" to the ON side to turn on the power supply.
    (5) Connect the USB flash memory to USB Host(CN7) on evaluation board.

6. Verifying Operations:
    The details of the operation flow are shown below.

    1.  Start the debugging and sample program as hal_entry().

    2.  Create file data(ASCII code 33 to 126, 10240 bytes) and init read buffer.

    3.  R_SCI_UART_Open() initializes SCI1 as UART settings.

    4.  RM_FREERTOS_PLUS_FAT_Open() is executed and initializes lower layer media device settings.

    5.  R_USB_EventGet() is executed and gets the USB event.

    6.  RM_FREERTOS_PLUS_FAT_MediaInit() is executed and initialize the media and the disk.

    7.  RM_FREERTOS_PLUS_FAT_DiskInit() is executed and initialize one disk for each partition used in the application.

    8.  The terminal will display the following and wait for your input.

        [Terminal Display]
            [INFO] To mount the USB memory, it needs to be partitioned and formatted.
            [PROMPT] Do you want to format the USB memory ?
                [1] Format the USB memory (FAT32)
                [2] Mount without formatting
                [3] Cancel and exit program
            Enter your choice >

    9.  Program processing changes depending on the value you enter.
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
            2.  R_USB_EventGet() is executed and gets the USB event.
            3.  RM_FREERTOS_PLUS_FAT_DiskDeinit() is executed, deinitializes a FreeRTOS+FAT disk structure.
            4.  Set the g_state variable to "STATE_FINISH".

        Case : STATE_FINISH
            1.  The end of the program is displayed on the terminal.

    -   EWARM environment

    1.  Connect J-Link OB on the board (CN26) to the PC using a USB Micro-B cable and start EWARM.

    2.  Open the sample project "usb_hmsc_rzn2h_evk_cr52_0_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

            Menu Text           : "FSP Smart Configurator"
            Command             : "$RASC_EXE_PATH$"
            Argument            : "--compiler IAR configuration.xml"
            Initial Directory   : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Generate the code in the Smart Configurator.

    5.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    6.  While the board and J-Link OB are connected, click on the "Download and debug" button in the "Project" toolbar.
        The program will break at the first code in "main".

    7.  Press the "Go" button again to execute the program.
        Initial settings of cores and registers in SSLB and the sample application program will be run.

    -   e²studio environment

    1.  Connect J-Link OB (CN26 USB Micro-B) and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select usb_hmsc_rzn2h_evk_cr52_0_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-LINK are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6.  Press the "Resume" button.
        The program will break at "hal_entry();"in main.c .

    7.  Press the "Resume" button again to execute the application program.

Note:
1.  This sample program is a program that displays usb_hmsc test results on a PC (terminal software) via a COM port.
    Set the serial port as follows.
    Port            :   When connected to a PC via a USB serial port, you will see two COM ports.
                        Connect to the higher numbered COM port of the two ports.
                        If no characters are output to the terminal when the program is running, 
                        try connecting the other COM.
    Baud rate       :   115200
    Data            :   8bit
    Parity          :   None
    Stop            :   1bit
    Flow control    :   none

2.  when using "printf()" or "gets()" in this sample program, 
    uncheck the default "Use newlib-nano" and check "Do not use syscalls".
    These settings are in Properties -> C/C++ Build -> Setting -> Tool Settings.

3.  (e²studio environment only)
    After building the project, the build completes normally, 
    but there are times when warning markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "usb_hmsc_rzn2h_evk_cr52_0_ep" 
    in Project Explorer, it can be deleted by "Index" > "Rebuild".

4.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

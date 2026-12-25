/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After starting debugging, if you connect a memory device,
    the host will write TESTFILE.txt file to the memory device.
    After writing, read the TESTFILE.txt file.
    The content of TESTFILE.txt is a list of 10kB character data.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    -   Target board
        : Renesas Starter Kit+ for RZ/T2M

    -   Target Core
        : Cortex-R52 CPU0

    -   Boot mode
        : RAM execution

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication)
        : IAR I-jet (for debugging in IAR EWARM)
        : USB Type-C cable supporting 5VDC (for power supply)
        : AC adapter for USB supporting 5VDC
        : USB flash memory

4. Hardware Configurations:
    -   External flash memory must be blank to start this sample program (RAM execution).
        NOR flash memory on this board is blank, so set the operating mode switch for 16-bit bus boot mode (NOR flash).
        SW4.1 : ON
        SW4.2 : OFF
        SW4.3 : ON
        SW4.4 : ON

    -   This sample program runs on TCM and CPU frequency is set to 800MHz in the start up process.
        Therefore, the following settings (MDW = 1) are required.
        SW4.5 : OFF

    -   Jumper Setting
        J9    : Jumper 1-2 short (When using I-jet)
              : Jumper 1-2 open (When using J-Link OB)

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Connect the USB flash memory to USB Host(CN10).

6. Verifying Operations:
    The details of the operation flow are shown below.

    1.  Start the debugging and sample program as hal_entry().

    2.  Create file data(ASCII code 33 to 126, 10240 bytes) and init read buffer.

    3.  R_SCI_UART_Open() initializes SCI0 as UART settings.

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

    1.  Connect the debugger (I-jet) and start EWARM.

    2.  Open the sample project "usb_hmsc_rzt2m_rsk_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text          : "FSP Smart Configurator"
        Command            : "$RASC_EXE_PATH$"
        Argument           : "--compiler IAR configuration.xml"
        Initial Directory  : "$PROJ_DIR$"

    4.  Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    5.  Generate the code in the Smart Configurator.

    6.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    7.  While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.

    8.  Press the "Go" button again to execute the program.

    -   e² studio environment

    1.  Connect the debugger (J-Link OB) and start e² studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e² studio toolbar.
        -   Check the "select root directory" and select usb_hmsc_rzt2m_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();"in startup_core.c .

    7.  Press the "Resume" button.
        The program will break at "main();"in main.c .

    8.  Press the "Resume" button again to execute the application program.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  (e² studio environment only)
    when using "printf()" or "gets()" in this sample program,
    uncheck the default "Use newlib-nano" and check "Do not use syscalls".
    These settings are in Properties -> C/C++ Build -> Setting -> Tool Settings.

3.  (e² studio environment only)
    After building the project, the build completes normally,
    but there are times when warning markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "usb_hmsc_rzt2m_rsk_ep" in Project Explorer,
    it can be deleted by "Index" > "Rebuild".

4.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

5.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

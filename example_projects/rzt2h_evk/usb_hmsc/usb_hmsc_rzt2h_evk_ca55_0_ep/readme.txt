/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After starting debugging, if you connect a memory device, the host will write TESTFILE.txt file
    to the memory device. After writing, read the TESTFILE.txt file.
    The content of TESTFILE.txt is a list of 10kB character data.


2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM A-Profile (AArch64 bare-metal): Version 13.2 rel1
    Terminal Console Application: Tera Term or a similar application


3. Hardware Requirements:
    - Target board
      : RZ/T2H Evaluation board

    - Target Core
      : Cortex-A55 Core0

    - Boot mode
      : RAM execution

    - Miscellaneous
      : USB Micro-B cable (for J-Link OB)
      : USB Mini-B cable (for serial communication)
      : IAR I-jet (for debugging in IAR EWARM)
      : USB Type-C cable supporting power delivery(PD) and 15V/3A DC (for power supply)
      : AC adapter for USB supporting 15V/3A


4. Hardware Configurations:
    - The operating mode of the RZ/T2H : xSPI1 boot mode (x1 boot serial flash)
      SW14.1 : ON
      SW14.2 : OFF
      SW14.3 : ON
      SW14.6 : OFF

    - CPU0 ATCM wait cycle = 1 wait cycle
      SW14.4 : OFF

    - Use UART data for USB-to-serial conversion
      SW4.5  : ON
      SW4.6  : OFF
      SW4.7  : ON
      SW4.8  : OFF

    - Use USB Host(CN80)
      SW 1.5  : ON
      SW 7.9  : OFF
      SW 7.10 : ON


5. Hardware Connections:
    (1) Connect the CN14 port on evaluation board to the PC using USB Micro-B cable for debugging.
    (2) Connect the CN34 port on evaluation board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (3) Connect the CN46 port on evaluation board to a power source using a USB Type-C cable for board
        power supply.
    (4) Slide SW16 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.


6. Verifying Operations:
    This sample program displays usb_hmsc test results on a PC (terminal software) via a COM port.
    Set the serial port as follows.
        Port         : When connected to a PC via a USB serial port, you will see two COM ports.
                       Connect to the smaller numbered COM port of the two ports.
        Baud rate    : 115200
        Data         : 8bit
        Parity       : None
        Stop         : 1bit
        Flow control : none

    The details of the operation flow are shown below.

    1. Start the debugging and sample program as hal_entry().

    2. Create file data(ASCII code 33 to 126, 10240 bytes) and init read buffer.

    3. R_SCI_UART_Open() initializes SCI0 as UART settings.

    4. RM_FREERTOS_PLUS_FAT_Open() is executed and initializes lower layer media device settings.

    5. R_USB_EventGet() is executed and gets the USB event.

    6. RM_FREERTOS_PLUS_FAT_MediaInit() is executed and initialize the media and the disk.

    7. RM_FREERTOS_PLUS_FAT_DiskInit() is executed and initialize one disk for each partition used in
       the application.

    8. The terminal will display the following and wait for your input.

       [Terminal Display]
        [INFO] To mount the USB memory, it needs to be partitioned and formatted.
        [PROMPT] Do you want to format the USB memory ?
          [1] Format the USB memory (FAT32)
          [2] Mount without formatting
          [3] Cancel and exit program
        Enter your choice >

    9. Program processing changes depending on the value you enter.
       When [1] is selected, the case is STATE_FORMAT.
       When [2] is selected, the case is STATE_MOUNT.
       When [3] is selected, the case is STATE_REMOVE.

       Case : STATE_FORMAT
              1. FF_Partition() is executed and the partitions of a disk are created/initialized.
              2. FF_FormatDisk() is executed and a partition of a disk is formatted.
              3. Set the g_state variable to "STATE_MOUNT".

       Case : STATE_MOUNT
              1. FF_Mount() is executed and mounts by the Specified partition, (FF_IOManager_t
                 object) provided.
              2. If the mount fails, set the g_state variable to "STATE_REMOVE".
                 If the mount succeeds, set the g_state variable to "STATE_DATA_WRITE".

       Case : STATE_DATA_WRITE
              1. FF_FS_Add() is executed and adds a mounted partition to the FreeRTOS-Plus-FAT
                 virtual file system.
              2. ff_fopen() is executed and open a source file(TESTFILE.txt) for writing.
              3. If opening the file fails, set the g_state variable to "STATE_FINISH".
                 If opening the file succeeds, ff_fwrite() is executed and the file data is written.
              4. ff_fclose() is executed and the file is closed.
              5. Set the g_state variable to "STATE_FILE_READ".

       Case : STATE_FILE_READ
              1. ff_fopen() is executed and open a source file(TESTFILE.txt) for reading.
              2. If opening the file fails, set the g_state variable to "STATE_FINISH".
                 If opening the file succeeds, ff_fread() is executed and the file data is read.
              3. ff_fclose() is executed and the file is closed.
              4. Verify the read data.
              5. If the verification is successful, set the g_state variable to "STATE_REMOVE".

       Case : STATE_REMOVE
              1. FF_Unmount () is executed, unmounts the active partition.
              2. R_USB_EventGet() is executed and gets the USB event.
              3. RM_FREERTOS_PLUS_FAT_DiskDeinit() is executed, deinitializes a FreeRTOS+FAT disk
                 structure.
              4. Set the g_state variable to "STATE_FINISH".

       Case : STATE_FINISH
              1. The end of the program is displayed on the terminal.

    - EWARM environment

    1. Connect ICE and start EWARM.

    2. Select [File]-[Open Workspace] from the EWARM menu,
       and open "usb_hmsc_rzt2h_evk_ca55_0_ep.eww" in the project folder.

    3. Start the Smart Configurator from [Tools].
       The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

       Menu Text          : "FSP Smart Configurator"
       Command            : "$RASC_EXE_PATH$"
       Argument           : "--compiler IAR configuration.xml"
       Initial Directory  : "$PROJ_DIR$"

    4. Specify the absolute installation path of [rase.exe] in "RASC_EXE_PATH" in
       [buildinfo.ipcf].

    5. Select [Project]-[Rebuild All] from the EWARM menu.

    6. Select [Project]-[Download and Debug] from the EWARM menu.

    7. Select [Debug]-[Go] from the EWARM menu to run the program.

    - e²studio environment

    1. Connect ICE and start e²studio.

    2. Import the sample project.
       - Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio
         toolbar.
       - Check the "select root directory" and select usb_hmsc_rzt2h_evk_ca55_0_ep and push "Finish".

    3. Generate the code in the Smart Configurator.
       Click "Generate Project Content" under "configuration.xml".

    4. Right click the "usb_hmsc_rzt2h_evk_ca55_0_ep" node and select [Build Project] to build the
       project.

    5. While the board and J-LINK are connected, in [Project Explorer] view,
       right click the "usb_hmsc_rzt2h_evk_ca55_0_ep" node and select
       [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6. Click "Yes" in the "Proceed with launch?" window.

    7. Click "Switch" in the "Confirm Perspective Switch" window.

    8. The program will break at "system_init();"in startup_core.c of "usb_hmsc_rzt2h_evk_ca55_0_ep".
       Press the "Resume" button.

    9. The program will break at "hal_entry();"in main.c of "usb_hmsc_rzt2h_evk_ca55_0_ep".
       Press the "Resume" button.


Note:
1. Set the configuration of Terminal Emulator (Tera Term) as follows:
   Port: is COM port provided by the RZ board.
   Speed: 115200 bps
   Data: 8 bit
   Parity: none
   Stop bits: 1 bit
   Flow control: none

2. To check memory with EWARM, set it as follows.
   1. Select [I-jet]-[Memory Configuration] from the EWARM menu.
   2. Select [New] under "Used ranges" from the Memory Configuration .
   3. Set the "Start address" and "End address" in "Memory range" from Edit Memory Range as follows.
      Start address : 0x10200000
      End address : 0x103FFFFF

3. Since this sample program executes RAM, it is prohibited to press the "Reset" button during
   debugging.

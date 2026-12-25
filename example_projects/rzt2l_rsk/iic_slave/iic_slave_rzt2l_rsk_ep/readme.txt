/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    On e2studio:
    The example project demonstrates typical use of the IIC slave HAL module APIs. The project initializes both the IIC slave 
    and IIC master module with standard rate and is made interfaced with loop-back mechanism. It performs Slave read and write 
    operation continuously once initialization is successful. 

    On successful I2C transaction (6 bytes), Data transceived is compared. LED blinks on data match else it is turned ON 
    as sign of failure. Output message for both corresponding slave operations is displayed on the J-Link RTT Viewer or serial terminal.
    Any API/event failure message is also displayed.

    On IAR: After debug connection to RSK board, this sample program initializes IIC(Slave) function.
    Send and receive data in response to requests from IIC(Master).

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    SEGGER J-Link RTT Viewer: Version 9.70 (for e2studio)
    Terminal Console Application: Tera Term or a similar application (for IAR)

3. Hardware Requirements:
    RZ supported boards: RZ/T2L-RSK.
    1 x RZ board (In case of IAR environment: 2x RZ boards required)
    1 x USB Type-C cable.
    1 x IAR I-jet (for debugging in IAR EWARM).
    1 x USB Type-A to Mini-B cable (for serial communication in EWARM).
    1 x USB Type-A to micro USB cable.

4. Hardware Configurations:
    -   SW4 settings must be below to start this sample program.
        SW4.1   : ON
        SW4.2   : ON
        SW4.3   : OFF

    -   ATCM wait cycle = 1 wait cycle
        SW4.4   : OFF

    -   This sample program uses the UART data transmission/reception function on SCI0.
        Therefore, the following settings are required.
        SW4.7   : OFF
        CN32    : 1-2 Short
        CN34    : 1-2 Short
        CN35    : 1-2 Short

    -   This sample program uses (I2C)
        Therefore, the following settings are required.
        SW8.10  : OFF

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.

        IAR only:
    -   Connect IIC(Slave) to J27 Grove (I2C).
        Pins : Master side  - Slave side
        ------------------------------------
        SCL  : J27.1(P21_1) - J27.1(P21_1)
        SDA  : J27.2(P21_2) - J27.2(P21_2)
        p3v3 : J27.3        - J27.3
        GND  : J27.4        - J27.4

        The ground(0V) is shared between the two RSK boards.

        e2studio only:
        Configuring the RSK board circuit
        Connect SDA pins and SCL pins between 2 channels.
        |   J22 mikroBUS (I2C)  |    JA1-A header 26way    |
        |   (Channel 1: slave)  |   (Channel 0: master)    |
        |-----------------------|--------------------------|
        |  J22.5 |---SCL1  <----|---->  SCL0---|JA1-A.26|  |
        |  J22.6 |---SDA1  <----|---->  SDA0---|JA1-A.25|  |
        |-----------------------|--------------------------|
6. Verifying Operations:
    The details of the operation flow are shown below.

    1.  Start the debugging and sample program as hal_entry().

    2.  R_IIC_SLAVE_Open() initializes IIC(Slave) settings.

    3.  R_IIC_SLAVE_Read() is executed, receive data from IIC(Master).

    4.  After, send data back in response to requests from IIC(Master).

    -   EWARM environment

    1.  Connect I-Jet to J20 on the board to host PC and start EWARM.

    2.  Open the sample project "iic_slave_rzt2l_rsk_ep.eww".

    3.  Start the Smart Configurator from [Tools].
        The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text           : "FSP Smart Configurator"
        Command             : "$RASC_EXE_PATH$"
        Argument            : "--compiler IAR configuration.xml"
        Initial Directory   : "$PROJ_DIR$"

    4.  Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    5.  Generate the code in the Smart Configurator.

    6.  Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    7.  While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.

    8.  Press the "Go" button again to execute the program.

    -   e²studio environment

    1.  Connect J-Link OB (J10) on the board to host PC and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select iic_slave_rzt2l_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();" in startup_core.c .

    7.  Press the "Resume" button.
        The program will break at "main();" in main.c .

    8.  Press the "Resume" button again to execute the application program.

Note:
1. (e²studio environment only)
   Segger RTT block address may be needed to download and observe EP operation using a hex file with RTT-Viewer.
   RTT Block address for hex file committed in repository are as follows:
   a. e2studio: 0x30080000

2. (e²studio environment only)
   If an EP is modified, compiled, and downloaded please find the block address (for the variable in RAM called _SEGGER_RTT) 
   in .map file generated in the build configuration folder (Debug/Release).

3.  (EWARM environment only)
    Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

4.  (e²studio environment only)
    After building the project, the build completes normally, 
    but there are times when warning markers such as "Cannot resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "iic_slave_rzt2l_rsk_ep" in Project Explorer, 
    it can be deleted by "Index" > "Rebuild".

5.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

6.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

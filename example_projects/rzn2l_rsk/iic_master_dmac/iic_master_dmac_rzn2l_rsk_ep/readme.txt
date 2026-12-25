/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    The e²studio project and the EWARM project of this example project are different sample programs.
    Items that differ between the two environments are marked with (e²studio environment) / (EWARM environment).

    -   e²studio environment
        This Example Project demonstrates the use of the IIC Master module with DMAC support on the RZ/N2L device.
        The project initializes IIC master module with fast mode and interfaces with PmodACL™ Board for ADXL345.

        On power up after establishing the connection of sensor with the board, it displays accelerometer axis data on
        RTTviewer. Any API/event failure will be displayed on RTTviewer.

    -   EWARM environment
        After debug connection to RSK board, this sample program initializes IIC(Master) function.
        Send "abcd" from IIC(Master) to IIC(Slave). After that, it receives "abcd" from IIC(slave).
        The IIC (slave) must be free-run before running the IIC (master).
        The slave side must also be set so that it can read and write in 4 bytes.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    SEGGER J-Link RTT Viewer: Version 9.70 (e²studio environment)
    Terminal Console Application: Tera Term or a similar application (EWARM environment)

3. Hardware Requirements:
    -   Target board
        : Renesas Starter Kit+ for RZ/N2L

    -   Target Core
        : Cortex-R52 CPU0

    -   Boot mode
        : RAM execution

    -   Miscellaneous
        : USB Micro-B cable (for J-Link OB)
        : USB Mini-B cable (for serial communication, EWARM environment)
        : IAR I-jet (for debugging in IAR EWARM)
        : USB Type-C cable supporting 5VDC (for power supply)
        : AC adapter for USB supporting 5VDC
        : Pmod ACL (e²studio environment)
        : Second RSK board running the iic_slave EWARM project (EWARM environment)

4. Hardware Configurations:
    -   External flash memory must be blank to start this sample program (RAM execution).
        NOR flash memory on this board is blank, so set the operating mode switch for 16-bit bus boot mode (NOR flash).
        SW4.1 : ON
        SW4.2 : OFF
        SW4.3 : ON

    -   Signals other than the external bus are enabled (CAN, Debugger, I2C, etc.).
        SW4.7   : ON

    -   Set SW8 and SW11 as follows (e²studio environment).
        SW8.2   : ON
        SW8.4   : ON
        SW8.7   : ON
        SW8.10  : ON
        SW11.1  : ON
        SW11.5  : ON
        SW11.7  : ON
        SW11.10 : ON

    -   Jumper Setting
        J9      : Jumper 1-2 short (When using IAR I-jet, EWARM environment)
                : Jumper 1-2 open  (When using J-Link OB, e²studio environment)

5. Hardware Connections:
    (1) Connect IAR I-jet to the J20 (JTAG) connector on RSK board and to the PC for debugging
        (EWARM environment).
    (2) Connect the J10 port on RSK board to the PC using USB Micro-B cable for debugging with J-Link OB
        (e²studio environment).
    (3) Connect the CN16 port on RSK board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term) (EWARM environment).
    (4) Connect the CN5 port on RSK board to a power source using a USB Type-C cable for board
        power supply.
    (5) Connect Pmod ACL and RSK board as follows (e²studio environment).
        Pmod ACL has two on board connectors, J2 is used for I2C communication (RZ/N2L RSK uses IIC1).
        J2 (Pmod ACL)       J27 Grove (I2C)
        |1  5|---SCL  --->  J27.1
        |2  6|---SDA  --->  J27.2
        |3  7|---GND  --->  J27.4
        |4  8|---VCC  --->  J27.3
    (6) Connect J27 Grove (I2C) of this board (master) to J27 of the other RSK board (slave) (EWARM environment).
        Pins :  Master side  -  Slave side
        ------------------------------------
        SCL  : J27.1(P05_2) - J27.1(P05_2)
        SDA  : J27.2(P05_3) - J27.2(P05_3)
        GND  : J27.4        - J27.4
        The ground(0V) is shared between the two RSK boards.

6. Verifying Operations:
    The details of the operation flow are shown below.

    -   EWARM environment

        1.  Start the debugging and sample program as hal_entry().

        2.  R_IIC_MASTER_Open() initializes IIC(Master) and DMAC settings.

        3.  Verify Transfer Settings Are Null.

        4.  R_IIC_MASTER_Write() is executed, send data to IIC(Slave).

        5.  R_IIC_MASTER_Read() is executed, receive data back from the IIC(Slave).

        6.  Verify send and receive data.

        7.  Check transfer settings.

            -   The buffer set by R_IIC_MASTER_Read() and R_IIC_MASTER_Write() is automatically set as the transfer
                destination of dmac.

    -   e²studio environment

        Accelerometer axis data of the Pmod ACL is displayed on J-Link RTT Viewer.
        Any API / event failure is also displayed on J-Link RTT Viewer.

    The procedure to run the sample program is shown below.

    -   EWARM environment

    1.  Connect IAR I-jet to the J20 (JTAG) connector on RSK board and start EWARM.

    2.  Select [File]-[Open Workspace] from the EWARM menu,
        and open "iic_master_dmac_rzn2l_rsk_ep.eww" in the project folder.

    3.  Start the Smart Configurator from [Tools].
        -   The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

            Menu Text           : "FSP Smart Configurator"
            Command             : "$RASC_EXE_PATH$"
            Argument            : "--compiler IAR configuration.xml"
            Initial Directory   : "$PROJ_DIR$"

        -   Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4.  Click "Generate Project Content" in the Smart Configurator to generate the code.

    5.  Select [Project]-[Rebuild All] from the EWARM menu.

    6.  Select [Project]-[Download and Debug] from the EWARM menu.

    7.  Select [Debug]-[Go] from the EWARM menu to run the program.

    -   e²studio environment

    1.  Connect the J10 port (J-Link OB) on RSK board and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select iic_master_dmac_rzn2l_rsk_ep and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Select the "Build All" item from the "Project" menu to rebuild the project.

    5.  While the board and J-Link OB are connected, in [Project Explorer] view,
        right click the node of the project to be debugged and select [Debug As]->[Renesas DBG Hardware Debugging] menu.

    6.  Click "Switch" in the "Confirm Perspective Switch" window.
        The program will break at "system_init();" in startup_core.c .

    7.  Press the "Resume" button.
        The program will break at "main();" in main.c .

    8.  Press the "Resume" button again to execute the application program.

    9.  Start J-Link RTT Viewer to observe the log (see Note 2).

Note:
1.  (EWARM environment only)
    Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  (e²studio environment only)
    Segger RTT block address may be needed to download and observe EP operation using a hex file with RTT-Viewer.
    RTT Block address for hex file committed in repository are as follows:
    a. e2studio: 0x30100000
    If an EP is modified, compiled, and downloaded please find the block address (for the variable in RAM called _SEGGER_RTT)
    in .map file generated in the build configuration folder (Debug/Release).

3.  (e²studio environment only)
    After building the project, the build completes normally, but there are times when warning markers such as "Cannot
    resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "iic_master_dmac_rzn2l_rsk_ep" in Project Explorer, it can be
    deleted by "Index" > "Rebuild".

4.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

5.  (EWARM environment only)
    Two RSK boards are required. Start the iic_slave EWARM project on one board first, then start
    the iic_master (or iic_master_dmac) EWARM project on the other board.

/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    [IAR project]
    After debug connection to the RSK board, this sample program initializes IIC(Master) function.
    Send "abcd" from IIC(Master) to IIC(Slave). After that, it receives "abcd" from IIC(slave).
    The IIC (slave) must be free-run before running the IIC (master).

    [e² studio project]
    This Example Project demonstrates the use of the IIC Master module with DMAC support on the RZ/T2M device.
    The project initializes the IIC master module at a standard rate and communicates with the PmodACL™ Board featuring
    the ADXL345 accelerometer.

    Upon power-up, after establishing the sensor connection with the RZT board, the system displays real-time
    accelerometer axis data via RTT Viewer.
    Any API or event failure will also be reported on RTT Viewer for debugging purposes.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    SEGGER J-Link RTT Viewer: Version 9.70 (e² studio project)
    Terminal Console Application: Tera Term or a similar application (IAR project)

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
        : Pmod ACL x 1 (for the e² studio project)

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

    -   Set SW6 following.
        SW6.1 : OFF

    -   Jumper Setting
        J9    : Jumper 1-2 short (When using I-jet)
              : Jumper 1-2 open (When using J-Link OB)

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Connect IIC(Slave) to J27 Grove (I2C).
        Pins :  Master side -  Slave side
        ------------------------------------
        SCL  : J27.1(P22_6) - J27.1(P22_6)
        SDA  : J27.2(P22_7) - J27.2(P22_7)
        GND  : J27.4        - J27.4
        The ground(0V) is shared between the two RSK boards.
    -   e² studio project only
        Connect the Pmod ACL board (J2) instead of the peer board (RZ/T2M uses IIC1):
            SCL : J2.1/J2.5 - J27.1
            SDA : J2.2/J2.6 - J27.2
            GND : J2.3/J2.7 - J27.4
            VCC : J2.4/J2.8 - J27.3

6. Verifying Operations:
    The details of the operation flow are shown below.

    1.  Start the debugging and sample program as hal_entry().

    2.  R_IIC_MASTER_Open() initializes IIC(Master) and DMAC settings.

    3.  Verify Transfer Settings Are Null.

    4.  R_IIC_MASTER_Write() is executed, send data to IIC(Slave).

    5.  R_IIC_MASTER_Read() is executed, receive data back from the IIC(Slave).

    6.  Verify send and receive data.

    7.  Check transfer settings.

        -   The buffer set by R_IIC_MASTER_Read() and R_IIC_MASTER_Write() is automatically set as the transfer
            destination of dmac.

    -   EWARM environment

    1.  Connect the debugger (I-jet) and start EWARM.

    2.  Open the sample project "iic_master_dmac_rzt2m_rsk_ep.eww".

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
        -   Check the "select root directory" and select iic_master_dmac_rzt2m_rsk_ep and push "Finish".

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

    The e² studio project uses the SEGGER J-Link RTT Viewer as its console. Open the RTT Viewer while the program
    is running, then follow the messages and the menu of the program.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows (IAR project):
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  (e² studio environment only)
    After building the project, the build completes normally, but there are times when warning markers such as "Cannot
    resolve symbol '****'" do not disappear.
    In that case, there is no problem in debugging as it is.
    If you want to remove the warning mark, after right-clicking "iic_master_dmac_rzt2m_rsk_ep" in Project Explorer, it
    can be deleted by "Index" > "Rebuild".

3.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

4.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

5.  (e² studio project only)
    SEGGER RTT block address may be needed to download and observe EP operation using a hex file with RTT Viewer.
    RTT block address for the hex file committed in the repository is as follows:
        e2studio: 0x30180000
    If an EP is modified, compiled, and downloaded, please find the block address (for the variable in RAM called
    _SEGGER_RTT) in the .map file generated in the build configuration folder (Debug/Release).

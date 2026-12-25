/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This example project sends CAN FD messages.

    This example project runs on a CAN FD transmitter board and
    requires a counterpart board operating as the CAN FD receiver.

    (Use the RZ/T2M RSK board on the corresponding side.)
    Compare the sent data with the received data.
    The outgoing message is ID: 0x20, and the outgoing data is 64-57, 8 bytes (using a Classical CAN frame).
    Send in transmit buffer 0 and receive in receive FIFO buffer 0.
    (You need to start can_fd_rx_rzt2m_rsk_ep on another RZ/T2M RSK board to wait for reception.)

    After debug connection to the RSK board, this sample program initializes CANFD function.

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    -   Target board
        : 2x Renesas Starter Kit+ for RZ/T2M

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

    -   Use CAN FD
        SW6.1  : OFF
        SW6.9  : OFF
        SW6.10 : ON

    -   Jumper Setting
        J9    : Jumper 1-2 short (When using I-jet)
              : Jumper 1-2 open (When using J-Link OB)

5. Hardware Connections:
    -   Debugger Connection and Power Supply
        For connection details, refer to Getting Started with Flexible Software Package (Document No. R01AN6434).
    -   Serial Terminal Communication
        Connect the CN16 port on the board to the PC using a USB Mini-B cable for serial terminal communication.
    -   Connect J33 to J33
        TX side -   RX side
        --------------------
        J33.1   -   J33.1
        J33.2   -   J33.2
        J33.3   -   J33.3

6. Verifying Operations:
    The details of the operation flow are shown below.

    1.  Start the debugging and sample program as hal_entry().

    2.  R_CANFD_Open() initializes the CANFD settings.

    3.  R_CANFD_Write() is executed and the data is sent.

    4.  Wait for the transmission to complete. Waits for the data sent from the other side to be received.

    5.  After the reception is completed, check the received data.
        When the frame ID is valid, "Reception successful." is displayed.
        When the frame ID is invalid, "Received frame ID error." is displayed.

    -   EWARM environment

    1.  Connect the debugger (I-jet) and start EWARM.

    2.  Open the sample project "can_fd_tx_rzt2m_rsk_ep.eww"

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

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

3.  For details on how to install and use tools, refer to the document
    "Getting Started with Flexible Software Package(Documentation No:R01AN6434)".

/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This example project sends CAN FD messages.

    This example project runs on a CAN FD transmitter board and 
    requires a counterpart board operating as the CAN FD receiver.

    (Use the RZ/N2H Evaluation Board on the corresponding side.)
    Compare the sent data with the received data.
    The outgoing message is ID: 0x20, and the outgoing data is 64-57, 8 bytes (using a Classical CAN frame).
    Send in transmit buffer 0 and receive in receive FIFO buffer 0.
    (You need to start can_fd_rx_rzn2h_evk_ca55_0_ep on another RZ/N2H Evaluation Board to wait for reception.)

    After debug connection to the board, this sample program initializes CAN FD function.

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

    -   Use CAN
        DSW5.1  : ON
        DSW5.2  : OFF

5. Hardware Connections:
    (1) Connect the CN26 port on evaluation board to the PC using USB Micro-B cable for debugging.
    (2) Connect the CN27 port on evaluation board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (3) Connect the CN13 port on evaluation board to a power source using a USB Type-C cable for board
        power supply.
    (4) Slide SW1 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.
    (5) Connect the two boards with a CN35.
        TX side -   RX side
        --------------------
        CN35.1  -   CN35.1
        CN35.2  -   CN35.2
        CN35.3  -   CN35.3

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

    1.  Connect the CN26 port on the evaluation board to the PC using a USB Micro-B cable (J-Link OB) and start EWARM.

    2.  Select [File]-[Open Workspace] from the EWARM menu,
        and open "can_fd_rzn2h_evk_ca55_0_ep.eww" in the project folder.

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

    -   e²studio environment

    1.  Connect J-Link OB (CN26 USB Micro-B) and start e²studio.

    2.  Import the sample project.
        -   Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
        -   Check the "select root directory" and select can_fd_rzn2h_evk_ca55_0_ep
            (or can_fd_tx_rzn2h_evk_ca55_0_ep, can_fd_rx_rzn2h_evk_ca55_0_ep) and push "Finish".

    3.  Generate the code in the Smart Configurator.
        Click "Generate Project Content" under "configuration.xml".

    4.  Right click the "can_fd_rzn2h_evk_ca55_0_ep" node and select [Build Project] to build the project.

    5.  Right click the "can_fd_rzn2h_evk_ca55_0_ep" node in the [Project Explorer] view
        and select the [Debug As] → [Renesas GDB Hardware Debugging] menu.

    6.  Click "Yes" in the "Proceed with launch?" window.

    7.  Click "Switch" in the "Confirm Perspective Switch" window.

    8.  The program will break at "system_init();"in startup_core.c of "can_fd_rzn2h_evk_ca55_0_ep".
        Press the "Resume" button.

    9.  The program will break at "hal_entry();"in main.c of "can_fd_rzn2h_evk_ca55_0_ep".
        Press the "Resume" button.

Note:
1.  Set the configuration of Terminal Emulator (Tera Term) as follows:
    Port: is COM port provided by the RZ board.
    Speed: 115200 bps
    Data: 8 bit
    Parity: none
    Stop bits: 1 bit
    Flow control: none

2.  Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

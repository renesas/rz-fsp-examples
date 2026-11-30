/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This sample program consists of three parts. Please use it according to your needs.

    a: RZT2H_EvaluationBoard_canfd : Perform loopback by itself.
        In RZ/T2H Self-Test Mode 0 (External Loopback Mode), loopback operation is performed with CANFD 0ch.
        The sent message is ID: 0x20, and the sent data is 0-63, 64 bytes (using FD frames).
        Send in transmit buffer 0 and receive in receive FIFO buffer 0.
        After receiving in loopback, you can check the received data with g_can_rx_frame.
        You can check the CAN signal with the CN55 connector.
        After debug connection to Evaluation Board, this sample program initializes CANFD function.

    b: RZT2H_EvaluationBoard_canfd_tx : Send CAN FD.
        (Use the RZ/T2H Evaluation Board for reception on the corresponding side.)
        Compare the sent data with the received data.
        The outgoing message is ID: 0x20, and the outgoing data is 64-57, 8 bytes
        (using a Classical CAN frame).
        Send in transmit buffer 0 and receive in receive FIFO buffer 0.
        (You need to start RZT2H_EvaluationBoard_canfd_rx on another RZ / T2H Evaluation Board
        to wait for reception.)
        After debug connection to Evaluation Board, this sample program initializes CANFD function.

    c: RZT2H_EvaluationBoard_canfd_rx : Receive CAN FD.
        (Use the RZ/T2H Evaluation Board for reception on the corresponding side.)
        Sends the received data (using FD frames).
        Receives in receive FIFO buffer 0 and sends in transmit buffer 0.
        (You need to start RZT2H_EvaluationBoard_canfd_tx on another RZ / T2H Evaluation Board.)
        After debug connection to RSK board, this sample program initializes CANFD function.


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

    - Use CAN
      SW 7.1  : OFF
      SW 7.2  : ON
      SW 7.3  : OFF
      SW 7.4  : ON


5. Hardware Connections:
    (1) Connect the CN14 port on evaluation board to the PC using USB Micro-B cable for debugging.
    (2) Connect the CN34 port on evaluation board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (3) Connect the CN46 port on evaluation board to a power source using a USB Type-C cable for board
        power supply.
    (4) Slide SW16 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.
    (5) CN55 connector : You can check the CAN signal.
    (6) For tx/rx between two boards: Connect CN55 to CN55.


6. Verifying Operations:
    a: RZT2H_EvaluationBoard_canfd
    The details of the operation flow are shown below.

    1. Start the debugging and sample program as hal_entry().

    2. R_CANFD_Open () initializes the CANFD settings.

    3. Set R_CANFD_ModeTransition () to Self-Test Mode 0 (External Loopback Mode) mode.

    4. R_CANFD_Write () is executed and the data is sent.

    5. Wait for transmission completion and reception completion.

    6. After the reception is completed, check the data received by loopback.

    b: RZT2H_EvaluationBoard_canfd_tx
    The details of the operation flow are shown below.

    1. Start the debugging and sample program as hal_entry().

    2. R_CANFD_Open() initializes the CANFD settings.

    3. R_CANFD_Write() is executed and the data is sent.

    4. Wait for the transmission to complete. Waits for the data sent from the other side to be
       received.

    5. After the reception is completed, check the received data.

    c: RZT2H_EvaluationBoard_canfd_rx
    The details of the operation flow are shown below.

    1. Start the debugging and sample program as hal_entry().

    2. R_CANFD_Open() initializes the CANFD settings.

    3. Wait for the reception to complete.

    4. After the reception is completed, the received data is stored in g_can_rx0_frame.

    5. Set g_can_rx0_frame to g_can_tx0_frame.

    6. R_CANFD_Write() sends the data and waits for the transmission to complete.

    - EWARM environment

    1. Connect ICE and start EWARM.

    2. Select [File]-[Open Workspace] from the EWARM menu,
       and open "can_fd_tx_rzt2h_evk_ca55_0_ep.eww" in the project folder.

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
       - Check the "select root directory" and select can_fd_tx_rzt2h_evk_ca55_0_ep and push
         "Finish".

    3. Generate the code in the Smart Configurator.
       Click "Generate Project Content" under "configuration.xml".

    4. Right click the "can_fd_tx_rzt2h_evk_ca55_0_ep" node and select [Build Project] to build the
       project.

    5. While the board and J-LINK are connected, in [Project Explorer] view,
       right click the "can_fd_tx_rzt2h_evk_ca55_0_ep" node and select
       [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6. Click "Yes" in the "Proceed with launch?" window.

    7. Click "Switch" in the "Confirm Perspective Switch" window.

    8. The program will break at "system_init();"in startup_core.c of
       "can_fd_tx_rzt2h_evk_ca55_0_ep".
       Press the "Resume" button.

    9. The program will break at "hal_entry();"in main.c of "can_fd_tx_rzt2h_evk_ca55_0_ep".
       Press the "Resume" button.


Note:
1. Set the configuration of Terminal Emulator (Tera Term) as follows:
   Port: is COM port provided by the RZ board.
   Speed: 115200 bps
   Data: 8 bit
   Parity: none
   Stop bits: 1 bit
   Flow control: none

2. Since this sample program executes RAM, it is prohibited to press the "Reset" button during
   debugging.

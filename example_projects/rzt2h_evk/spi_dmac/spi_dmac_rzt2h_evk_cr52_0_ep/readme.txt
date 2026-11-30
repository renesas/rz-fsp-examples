/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After debug connection to Evaluation board, this sample program initializes the SPI.
    Loopback communication is performed using SPI ch0 and ch1.


2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    Terminal Console Application: Tera Term or a similar application


3. Hardware Requirements:
    - Target board
      : RZ/T2H Evaluation board

    - Target Core
      : Cortex-R52 CPU0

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
      SW8.5  : ON
      SW8.6  : OFF
      SW8.7  : ON
      SW8.8  : OFF

    - Supply 3.3V power to VCC1833_2
      CN39   : 2-3 short

    - Use SPI ch0
      SW2.7  : OFF
      E2     : Short
      E3     : Short
      E4     : Open
      E5     : Open


5. Hardware Connections:
    (1) Connect the CN14 port on evaluation board to the PC using USB Micro-B cable for debugging.
    (2) Connect the CN34 port on evaluation board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (3) Connect the CN46 port on evaluation board to a power source using a USB Type-C cable for board
        power supply.
    (4) Slide SW16 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.
    (5) Connect SPI ch0 and ch1 pins following.
        Pins   : SPI ch0  SPI ch1
        ---------------------------
        SSL    : CN50.1 - CN53.3
        MOSI   : CN50.2 - CN53.6
        MISO   : CN50.3 - CN53.5
        SCK    : CN50.4 - CN53.4


6. Verifying Operations:
    The details of the operation flow are shown below.

    1. Start the debugging and sample program as hal_entry().

    2. R_SPI_Open() initializes SPI settings.

    3. Verify dmac transfer settings are Null.

    4. R_SPI_WriteRead() is executed, and start a sending and reciving transfer.

    5. Wait for SPI_EVENT_TRANSFER_COMPLETE callback event.

    6. Check dmac transfer settings.

    7. R_SPI_Read() and R_SPI_Write() are executed, and start a master sending and slave reciving
       transfer.

    8. Wait for SPI_EVENT_TRANSFER_COMPLETE callback event.

    9. Check dmac transfer settings.

    10. R_SPI_Write() and R_SPI_Read() are executed, and start a master reciving and slave sending
        transfer.

    11. Wait for SPI_EVENT_TRANSFER_COMPLETE callback event.

    12. Check dmac transfer settings.

    - EWARM environment

    1. Connect ICE and start EWARM.

    2. Open the sample project "spi_dmac_rzt2h_evk_cr52_0_ep.eww".

    3. Start the Smart Configurator from [Tools].
       The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

       Menu Text          : "FSP Smart Configurator"
       Command            : "$RASC_EXE_PATH$"
       Argument           : "--compiler IAR configuration.xml"
       Initial Directory  : "$PROJ_DIR$"

    4. Specify the absolute installation path of [rase.exe] in "RASC_EXE_PATH" in
       [buildinfo.ipcf].

    5. Generate the code in the Smart Configurator.

    6. Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    7. While the board and I-jet are connected, click on the "Download and debug" button in the
       "Project" toolbar.
       The program will break at the first code in "main".

    8. Press the "Go" button again to execute the program.
       Initial settings of cores and registers in SSLB and the sample application program will be
       run.

    - e²studio environment

    1. Connect ICE and start e²studio.

    2. Import the sample project.
       - Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio
         toolbar.
       - Check the "select root directory" and select spi_dmac_rzt2h_evk_cr52_0_ep and push "Finish".

    3. Generate the code in the Smart Configurator.
       Click "Generate Project Content" under "configuration.xml".

    4. Select the "Build All" item from the "Project" menu to rebuild the project.

    5. While the board and J-LINK are connected, in [Project Explorer] view,
       right click the node of the project to be debugged and select
       [Debug As]->[Renesas DBG Hardware Debugging] menu.

    6. Press the "Resume" button.
       The program will break at "hal_entry();"in main.c .

    7. Press the "Resume" button again to execute the application program.


Note:
1. Set the configuration of Terminal Emulator (Tera Term) as follows:
   Port: is COM port provided by the RZ board.
   Speed: 115200 bps
   Data: 8 bit
   Parity: none
   Stop bits: 1 bit
   Flow control: none

2. In the sample program, MRCLK is selected in the configuration settings (MRCLK/MRIOCLK selection),
   but please check the selection of MRCLK and MRIOCLK depending on the board design.

3. (e²studio environment only)
   After building the project, the build completes normally, but there are times when warning
   markers such as "Cannot resolve symbol '****'" do not disappear.
   In that case, there is no problem in debugging as it is.
   If you want to remove the warning mark, after right-clicking "spi_dmac_rzt2h_evk_cr52_0_ep" in
   Project Explorer, it can be deleted by "Index" > "Rebuild".

4. Since this sample program executes RAM, it is prohibited to press the "Reset" button during
   debugging.

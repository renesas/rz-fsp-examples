/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    This example project demonstrates typical use of the xSPI_QSPI driver with an external
    Serial NOR flash. Upon successful initialization, the project erases a memory sector.
    Issue Page Program (0x02) and Fast Read (0xEB) at a test address and verify the data.
    Read the same location via the memory-mapped region (direct read) and verify again.
    Finally, write a small data to buffer and confirm via memory-mapping read.
    Any API or event is printed on the terminal software.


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

    - Use XSPI1
      SW1.6  : ON

    - Debugging function selection
      CN62   : Short (When using IAR I-jet, EWARM environment)
             : Open  (When using J-Link OB, e²studio environment)


5. Hardware Connections:
    (1) Connect IAR I-jet to the CN61 (MIPI-20) or CN60 (MIPI-10) connector on evaluation board and to
        the PC for debugging (EWARM environment).
    (2) Connect the CN14 port on evaluation board to the PC using USB Micro-B cable for debugging with
        J-Link OB (e²studio environment).
    (3) Connect the CN34 port on evaluation board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (4) Connect the CN46 port on evaluation board to a power source using a USB Type-C cable for board
        power supply.
    (5) Slide SW16 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.


6. Verifying Operations:
    The details of the operation flow are shown below.

    1. Start the debugging and sample program as hal_entry().

    2. R_XSPI_QSPI_Open() initializes xSPI as QSPI I/F settings.

    3. R_XSPI_QSPI_Erase() erases the sector (4 KB) of the Serial Flash.
       (Chip Erase is commented out by default. See Note.)

    4. R_XSPI_QSPI_DirectTransfer() sends the Write Enable command (06h) and the Page Program command (02h),
       then writes the data "0x12" to the Serial Flash address 0x00000234.

    5. R_XSPI_QSPI_Write() writes a small data buffer to the Serial Flash.

    6. qspi_set_Quad_Mode_enable() sets the Serial Flash to Quad mode.

    7. R_XSPI_QSPI_DirectTransfer() sends the Fast Read command (EBh) from the address 0x00000234,
       and the read data is verified.

    8. The data is read from the address 0x00000234 via the memory-mapped region and verified.

    9. The data written by R_XSPI_QSPI_Write() is verified via memory-mapping read.

    10. qspi_set_Quad_Mode_disable() sets the Serial Flash back from Quad mode.

    The log is displayed on the terminal software (Tera Term) via CN34 (COM port).

    - EWARM environment

    1. Connect IAR I-jet to the CN61 (MIPI-20) or CN60 (MIPI-10) connector on evaluation board and start
       EWARM.

    2. Select [File]-[Open Workspace] from the EWARM menu,
       and open "xspi_qspi_rzt2h_evk_ca55_0_ep.eww" in the "iar" folder of the project.

    3. Start the Smart Configurator from [Tools].
       - The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

         Menu Text          : "FSP Smart Configurator"
         Command            : "$RASC_EXE_PATH$"
         Argument           : "--compiler IAR configuration.xml"
         Initial Directory  : "$PROJ_DIR$"

       - Specify the absolute installation path of [rasc.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4. Click "Generate Project Content" in the Smart Configurator to generate the code.

    5. Select [Project]-[Rebuild All] from the EWARM menu.

    6. Select [Project]-[Download and Debug] from the EWARM menu.

    7. Select [Debug]-[Go] from the EWARM menu to run the program.

    - e²studio environment

    1. Connect the CN14 port (J-Link OB) on evaluation board to the PC and start e²studio.

    2. Import the sample project.
       - Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio
         toolbar.
       - Check the "select root directory" and select xspi_qspi_rzt2h_evk_ca55_0_ep ("e2studio" folder) and push
         "Finish".

    3. Generate the code in the Smart Configurator.
       Click "Generate Project Content" under "configuration.xml".

    4. Select the "Build All" item from the "Project" menu to build the project.

    5. While the board and J-Link OB are connected, in [Project Explorer] view,
       right click the node of the project to be debugged and select
       [Debug As]->[Renesas GDB Hardware Debugging] menu.

    6. Click "Yes" in the "Proceed with launch?" window.

    7. Click "Switch" in the "Confirm Perspective Switch" window.

    8. The program will break at "system_init();" in startup_core.c .
       Press the "Resume" button.

    9. The program will break at "hal_entry();" in main.c .
       Press the "Resume" button.


Note:
1. Set the configuration of Terminal Emulator (Tera Term) as follows:
   Port: is COM port provided by the RZ board.
   Speed: 115200 bps
   Data: 8 bit
   Parity: none
   Stop bits: 1 bit
   Flow control: none

2. Do not set the XSPI1 clock speed (XSPI_CLK1) to 12.5MHz. The project may not work properly.

3. Chip Erase is a time-consuming process (about 3 minutes), so it is commented out when the example
   project is provided.
   How to use Chip Erase:
   (1) Comment out the "Sector Erase" code block in hal_entry() function.
   (2) Uncomment the "Chip Erase" code block in hal_entry() function.
   (3) Re-build the project.
   (4) Download EP to RZ board and run the project. Then confirm Chip Erase operation via
       the terminal software.

4. Since this sample program executes RAM, it is prohibited to press the "Reset" button during
   debugging.

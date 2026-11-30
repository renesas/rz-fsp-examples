/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    After debug connection to Evaluation board, this sample program initializes IIC(Master) function.
    Send "abcd" from IIC(Master) to IIC(Slave). After that, it receives "abcd" from IIC(slave).

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM A-Profile (AArch64 bare-metal): Version 13.2 rel1
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    - Target board
      : RZ/N2H Evaluation board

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
    - The operating mode of the RZ/N2H
      DSW3.1   : ON
      DSW3.2   : OFF
      DSW3.3   : ON

    - CPU0 ATCM wait cycle = 1 wait cycle
      DSW3.4   : OFF

    - Reception of UART data for USB-to-serial conversion
      DSW9.1   : ON
      DSW9.2   : OFF

    - Transmission of UART data for USB-to-serial conversion
      DSW9.3   : ON
      DSW9.4   : OFF

    - Use IIC(Master)
      DSW7.1   : ON
      DSW7.2   : OFF
      DSW7.3   : ON
      DSW7.4   : OFF

5. Hardware Connections:
    (1) Connect the CN26 port on evaluation board to the PC using USB Micro-B cable for debugging.
    (2) Connect the CN27 port on evaluation board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (3) Connect the CN13 port on evaluation board to a power source using a USB Type-C cable for board
        power supply.
    (4) Slide SW1 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.
    (5) Connect IIC(Slave) to CN29 Grove 1.
         Note : Prepare the counterpart board.

          Example of connection to RZ/N2H Evaluation board
           Pins : Master side(N2H) - Slave side(N2H)
          -------------------------------------------
           SCL  : CN29-1(P03_3)    - CN29-1(P03_3)
           SDA  : CN29-2(P03_4)    - CN29-2(P03_4)
           GND  : CN29-4           - CN29-4

6. Verifying Operations:
    The details of the operation flow are shown below.

    1. Start the debugging and sample program as hal_entry().

    2. R_IIC_MASTER_Open() initializes IIC(Master) and DMAC settings.

    3. Verify Transfer Settings Are Null.

    4. R_IIC_MASTER_Write() is executed, send data to IIC(Slave).

    5. R_IIC_MASTER_Read() is executed, receive data back from the IIC(Slave).

    6. Verify send and receive data.

    7. Check transfer settings.

    - EWARM environment

    1. Connect ICE and start EWARM.

    2. Select [File]-[Open Workspace] from the EWARM menu,
       and open "iic_master_dmac_rzn2h_evk_ca55_0_ep.eww" in the project folder.

    3. Start the Smart Configurator from [Tools].
      - The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text          : "FSP Smart Configurator"
        Command            : "$RASC_EXE_PATH$"
        Argument           : "--compiler IAR configuration.xml"
        Initial Directory  : "$PROJ_DIR$"

      - Specify the absolute installation path of [rase.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4. Select [Project]-[Rebuild All] from the EWARM menu.

    5. Select [Project]-[Download and Debug] from the EWARM menu.

    6. Select [Debug]-[Go] from the EWARM menu to run the program.

    7. Select [I-jet]-[Memory Configuration] from the EWARM menu.
    8. Select [New] under "Used ranges" from the Memory Configuration .
    9. Set the "Start address" and "End address" in "Memory range" from Edit Memory Range as follows.
          Start address : 0x10200000
          End address : 0x103FFFFF

    - e²studio environment

    1. Connect ICE and start e²studio.

    2. Import the sample project.
      - Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
      - Check the "select root directory" and select iic_master_dmac_rzn2h_evk_ca55_0_ep and push "Finish".

    3. Generate the code in the Smart Configurator.
       Click "Generate Project Content" under "configuration.xml".

    4. Right click the "iic_master_dmac_rzn2h_evk_ca55_0_ep" node and select [Build Project] to build the project.

    5. Right click the "iic_master_dmac_rzn2h_evk_ca55_0_ep" node in the [Project Explorer] view
       and select the [Debug As] → [Renesas GDB Hardware Debugging] menu.

    6. Click "Yes" in the "Proceed with launch?" window.

    7. Click "Switch" in the "Confirm Perspective Switch" window.

    8. The program will break at "system_init();"in startup_core.c of "iic_master_dmac_rzn2h_evk_ca55_0_ep".
       Press the "Resume" button.

    9. The program will break at "hal_entry();"in main.c of "iic_master_dmac_rzn2h_evk_ca55_0_ep".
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

3. Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

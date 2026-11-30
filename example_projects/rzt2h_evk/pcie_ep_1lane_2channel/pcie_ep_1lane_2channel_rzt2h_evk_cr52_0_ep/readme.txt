/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    RZT2H Evaluation board(1)(hereinafter, RC Device) ... Board programming
    "pcie_rc_1lane_2channel_rzt2h_evk_cr52_0_ep"
    RZT2H Evaluation board(2)(hereinafter, EP Device) ... Board programming
    "pcie_ep_1lane_2channel_rzt2h_evk_cr52_0_ep"

    This sample program debugs two RZT2H Evaluation boards, an "RC Device" and an "EP Device",
    at the same time and tests the following PCIe functions.
    Also, each functional test can be skipped by writing 0 to the macro variable in
    r_pcie_rc_apl.c and building.

    | func No. | Macro variable                   | Test details                                                    |
    |----------|----------------------------------|-----------------------------------------------------------------|
    | func 1.  | PCI_CONFIG_READ_WRITE_TEST       | Read EP device configuration register from RC device            |
    | func 2.  | PCI_CONFIG_READ_WRITE_TEST       | Write EP device configuration register from RC device           |
    | func 3.  | PCI_MEMORY_READ_WRITE_TEST       | Read/write EP device memory from RC device                      |
    | func 4.  | PCI_DMAC_READ_WRITE_TEST         | Read and write EP device memory from RC device using DMAC       |
    | func 5.  | PCI_MEMORY_READ_WRITE_SPEED_TEST | Measure memory read and write speed from RC device to EP device |
    | func 6.  | PCI_DMAC_READ_WRITE_SPEED_TEST   | Measure memory read/write speed from RC to EP using DMAC        |

    Below is the explanation of the macro variables in r_pcie_rc_apl.c.
    After setting these numbers, you can change the operation of the sample program by building
    it.

    [pcie_rc_1lane_2channel_rzt2h_evk_cr52_0_ep]
    | Macro variable                   | Default     | Macro variable details                                         |
    |----------------------------------|-------------|----------------------------------------------------------------|
    | PCIE_DMAC_CH                     | 0           | DMAC channel settings for PCIe module (0 - 7)                  |
    | PCI_CONFIG_READ_WRITE_TEST       | 1           | Switching R/W test of configuration settings                   |
    | PCI_MEMORY_READ_WRITE_TEST       | 1           | Switching of memory R/W test (DMAC not used)                   |
    | PCI_DMAC_READ_WRITE_TEST         | 1           | Switching of memory R/W test (DMAC used)                       |
    | PCI_MEMORY_READ_WRITE_SPEED_TEST | 1           | Switching the speed measurement test of memory R/W (no DMAC)   |
    | PCI_DMAC_READ_WRITE_SPEED_TEST   | 1           | Switching the speed measurement test of memory R/W (DMAC used) |
    | PCI_DMAC_WRITE_ADDR              | 0x10110000  | R/W test data storage destination when using DMAC (source)     |
    | PCI_WRITE_BUF                    | 0x1000      | R/W test data buffer size                                      |
    | PCIE_MIRROR_BASE_ADDR            | ---         | Mirror addr 0xA0000000 (0ch) / 0xB0000000 (1ch). No change.    |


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
      : USB Mini-B cable (for serial communication)
      : IAR I-jet (for debugging in IAR EWARM)
      : USB Type-C cable supporting power delivery(PD) and 15V/3A DC (for power supply)
      : AC adapter for USB supporting 15V/3A
      : PCIe x1 or x4 cable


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

    - RZT2H Evaluation board 1 (EVB1) ... [pcie_rc_1lane_2channel_rzt2h_evk_cr52_0_ep]
      * Root Complex (Link Mode: 1Lane/2Channel)
      SW 2.8 : OFF
      SW15.1 : ON
      SW15.2 : ON
      SW15.3 : ON
      SW15.5 : ON
      SW15.6 : ON
      SW15.7 : ON
      SW15.8 : ON

    - RZT2H Evaluation board 2 (EVB2) ... [pcie_ep_1lane_2channel_rzt2h_evk_cr52_0_ep]
      * Endpoint (Link Mode: 1Lane/2Channel)
      SW15.1 : OFF
      SW15.2 : OFF
      SW15.3 : ON
      SW15.5 : OFF
      SW15.6 : OFF
      SW15.7 : OFF
      SW15.8 : OFF

    Depending on the connector used, configure the FSP settings as follows.

    *CN32
     [pcie_rc_1lane_2channel_rzt2h_evk_cr52_0_ep]
      - [Stack]->[g_pci_rc0 PCI(r_pcie_rc)]->[Module g_pci_rc0 PCI(r_pcie_rc)]->[General]->
        [Channel]->0(default)
      - [Stack]->[g_pci_rc0 PCI(r_pcie_rc)]->[Module g_pci_rc0 PCI(r_pcie_rc)]->
        [PCIe Window Setting]->[PCIe Window Setting 0]->
        [PCIe Window Base(64bit width,4KB boundary)]->0x0000000400000000(default)

     [pcie_ep_1lane_2channel_rzt2h_evk_cr52_0_ep]
      - [Stack]->[g_pci_ep0 PCI(r_pcie_ep)]->[Module g_pci_ep0 PCI(r_pcie_ep)]->[General]->
        [Channel]->0(default)

    *CN8
     [pcie_rc_1lane_2channel_rzt2h_evk_cr52_0_ep]
      - [Stack]->[g_pci_rc0 PCI(r_pcie_rc)]->[Module g_pci_rc0 PCI(r_pcie_rc)]->[General]->
        [Channel]->1
      - [Stack]->[g_pci_rc0 PCI(r_pcie_rc)]->[Module g_pci_rc0 PCI(r_pcie_rc)]->
        [PCIe Window Setting]->[PCIe Window Setting 0]->
        [PCIe Window Base(64bit width,4KB boundary)]->0x0000000600000000

     [pcie_ep_1lane_2channel_rzt2h_evk_cr52_0_ep]
      - [Stack]->[g_pci_ep0 PCI(r_pcie_ep)]->[Module g_pci_ep0 PCI(r_pcie_ep)]->[General]->
        [Channel]->1


5. Hardware Connections:
    (1) Connect the CN14 port on evaluation board to the PC using USB Micro-B cable for debugging.
    (2) Connect the CN34 port on evaluation board to the PC using USB Mini-B cable for serial
        terminal communication (Tera Term).
    (3) Connect the CN46 port on evaluation board to a power source using a USB Type-C cable for
        board power supply.
    (4) Slide SW16 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation
        board.
    (5) USB connection between Evaluation board and PC
        CN34 - USB Mini-B
    (6) Connecting Evaluation boards
        Note : Prepare the counterpart board.

        Example of connection
        |   | EVB1 | EVB2 |  cable  |
        |---|------|------|---------|
        | 1 | CN32 | CN32 | PCIe x4 |
        | 2 | CN32 | CN32 | PCIe x1 |
        | 3 | CN8  | CN32 | PCIe x1 |
        | 4 | CN8  | CN8  | PCIe x1 |


6. Verifying Operations:
    The details of the operation flow are shown below.

    1. Window : pcie_ep_1lane_2channel_rzt2h_evk_cr52_0_ep
       Start debugging the EP Device.

    2. R_SCI_UART_Open() is executed and initializes the SCI5 settings.

    3. R_PCIE_EP_Open() is executed and initializes the PCIe EP settings.

    4. The following will be displayed on the EP device terminal.
       After this, if you enter "1" at any time, the data in the AXI Window will be output,
       and then the program will enter an infinite loop (end of program operation).

        [EP device terminal]
           * Display AXI Window of EP Device
           [1] = Scan start.
           [2] = The end of the program.
           Select No.>

    5. Change Window : pcie_rc_1lane_2channel_rzt2h_evk_cr52_0_ep
       Start debugging the RC Device.

    6. R_SCI_UART_Open() is executed and initializes the SCI5 settings.

    7. R_PCIE_RC_Open() is executed and initializes the PCIe RC settings.

    8. R_PCIE_RC_LinkStatusGet() is executed and the RC Device waits for linkup with the EP
       Device.

    9. After completing each setting of the Device, link up the RC Device and EP Device.

   10. The test operation of "func1" will start.
       Read the values of the following two registers of the EP device and display them on the
       RC device terminal.
         * PCI_EP_RID_CC_F0
         * PCI_EP_SUBSID_F0

   11. The test operation of "func2" will start.
       Set the value of bit10 of the PCI_EP_COM_STA_F0 register of the EP device to "1".
       The before and after values of the register are displayed on the RC device terminal.

   12. The test operation of "func3" will start.
       Write data to the AXI Window of the EP Device set in step 4.
       If the transfer fails without showing that the "transfer complete" on the RC device
       terminal, please check the notes.

   13. The test operation of "func4" will start.
       Use the DMAC to perform R/W to the AXI window of the EP device set up in step 4.
       If the transfer fails without showing that the "transfer complete" on the RC device
       terminal, please check the notes.

   14. The test operation of "func5" will start.
       Perform the same operation as in step 12 and measure the speed.
       If the measurement results are not displayed on the RC device terminal and an error
       occurs, please check the notes.

   15. The test operation of "func6" will start.
       Perform the same operation as in step 13 and measure the speed.
       If the measurement results are not displayed on the RC device terminal and an error
       occurs, please check the notes.

   16. Function confirmation of PCIe func1 to func6 is completed.

    Step12 - 15 Note
    - If a memory transfer fails, check the FSP settings for each project to ensure they comply
      with the following rules.

      1. Make the values of "PCIe Window Mask" of RC project and "AXI Window Mask" of EP project
         equal.

      2. Make the values of "PCIe Window Destination" of RC project and "AXI Window Base" of EP
         project equal.

      3. Do not set each Window to a reserved area.

      4. Set the AXI Window Base, PCIe Window Destination, and AXI Window Destination to the
         non-cache area of System SRAM.

    PCIe Window of the RC Device, AXI Window of the EP Device setting example and Memory write
    results

      Example1) RC project(CN32): PCIe Window Base...0x400000000, PCIe Window Mask...0x00000FFF,
                PCIe Window Destination...0x10180000
                EP project(CN32): AXI Window Base...0x10180000, AXI Window Mask...0x00000FFF,
                AXI Window Destination...0x10180000
      Result1 ) If you write any value to the RC Device memory (0xA0000000 - 0xA0000FFF),
                it will be written to the EP Device memory (0x10180000 - 0x10180FFF).

      Example2) RC project(CN8): PCIe Window Base...0x600000000, PCIe Window Mask...0x00000FFF,
                PCIe Window Destination...0x10200000
                EP project(CN8): AXI Window Base...0x10200000, AXI Window Mask...0x00000FFF,
                AXI Window Destination...0x10201000
      Result2 ) If you write any value to the RC Device memory (0xB0000000 - 0xB0000FFF),
                it will be written to the EP Device memory (0x10201000 - 0x10201FFF).

      Example3) RC project(CN32): PCIe Window Base...0x400000000, PCIe Window Mask...0x00000FFF,
                PCIe Window Destination...0x10180000
                EP project(CN8): AXI Window Base...0x10180000, AXI Window Mask...0x00000FFF,
                AXI Window Destination...0x10181000
      Result3 ) If you write any value to the RC Device memory (0xA0000000 - 0xA0000FFF),
                it will be written to the EP Device memory (0x10181000 - 0x10181FFF).

    - EWARM environment

    1. Connect ICE and start EWARM.

    2. Open the sample project "pcie_rc_1lane_2channel_rzt2h_evk_cr52_0_ep.eww"
       (or pcie_ep_1lane_2channel_rzt2h_evk_cr52_0_ep.eww).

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
       Initial settings of cores and registers in SSLB and the sample application program will
       be run.

    - e²studio environment

    1. Connect ICE and start e²studio.

    2. Import the sample project.
       - Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio
         toolbar.
       - Check the "select root directory" and select
         pcie_rc_1lane_2channel_rzt2h_evk_cr52_0_ep
         (or pcie_ep_1lane_2channel_rzt2h_evk_cr52_0_ep) and push "Finish".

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
   (When connected to a PC via a USB serial port, you will see two COM ports.
   Connect to the higher numbered COM port of the two ports.)
   Speed: 115200 bps
   Data: 8 bit
   Parity: none
   Stop bits: 1 bit
   Flow control: none

2. When using "printf()" or "gets()" in this sample program, uncheck the default
   "Use newlib-nano" and check "Do not use syscalls".
   These settings are in Properties -> C/C++ Build -> Setting -> Tool Settings.

3. (e²studio environment only)
   After building the project, the build completes normally, but there are times when warning
   markers such as "Cannot resolve symbol '****'" do not disappear.
   In that case, there is no problem in debugging as it is.
   If you want to remove the warning mark, after right-clicking
   "pcie_rc_1lane_2channel_rzt2h_evk_cr52_0_ep" in Project Explorer, it can be deleted by
   "Index" > "Rebuild".

4. Since this sample program executes RAM, it is prohibited to press the "Reset" button during
   debugging.

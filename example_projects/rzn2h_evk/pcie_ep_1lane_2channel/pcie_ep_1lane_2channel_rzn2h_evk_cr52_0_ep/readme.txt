/***********************************************************************************************************************
* File Name    : readme.txt
* Description  : Contains general information about Example Project and detailed instructions.
***********************************************************************************************************************/

1. Project Overview:
    RZN2H Evaluation board(1)(hereinafter, RC Device) ... Board programming "pcie_rc_1lane_2channel_rzn2h_evk_cr52_0_ep"
    RZN2H Evaluation board(2)(hereinafter, EP Device) ... Board programming "pcie_ep_1lane_2channel_rzn2h_evk_cr52_0_ep"

    This sample program debugs two RZN2H Evaluation boards,
    an "RC Device" and an "EP Device", at the same time and tests the following PCIe functions.
    Also, each functional test can be skipped by writing 0 to the macro variable in r_pcie_rc_apl.c and building.

    | func No. | Macro variable                   | Test details                                                       |
    | -------- | -------------------------------- | ------------------------------------------------------------------ |
    | func 1.  | PCI_CONFIG_READ_WRITE_TEST       | Read EP device configuration register from RC device               |
    | func 2.  | PCI_CONFIG_READ_WRITE_TEST       | Write EP device configuration register from RC device              |
    | func 3.  | PCI_MEMORY_READ_WRITE_TEST       | Read/write EP device memory from RC device                         |
    | func 4.  | PCI_DMAC_READ_WRITE_TEST         | Read and write EP device memory from RC device using DMAC          |
    | func 5.  | PCI_MEMORY_READ_WRITE_SPEED_TEST | Measure memory read and write speed from RC device to EP device    |
    | func 6.  | PCI_DMAC_READ_WRITE_SPEED_TEST   | Measure memory read and write speed from RC device to EP device    |
    |          |                                  | using DMAC                                                         |

2. Software Requirements:
    Renesas Flexible Software Package (FSP): Version 4.3.0
    e2 studio: Version 2026-10
    FSP Smart Configurator: Version 2026-10
    IAR: Version 9.60.3
    GCC ARM Embedded Toolchain: Version 13.3.1.arm-13-24
    Terminal Console Application: Tera Term or a similar application

3. Hardware Requirements:
    - Target board
      : RZ/N2H Evaluation board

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

    - RZN2H Evaluation board 1 (EVB1) ... [pcie_rc_1lane_2channel_rzn2h_evk_cr52_0_ep]
      * Root Complex (Link Mode: 1Lane/2Channel)
      DSW4.1   : ON
      DSW4.2   : ON
      DSW4.3   : ON
      DSW4.5   : ON
      DSW4.6   : ON
      DSW4.7   : ON
      DSW4.8   : ON

      DSW5.1   : OFF
      DSW5.2   : OFF
      DSW5.8   : OFF

      DSW9.5   : OFF
      DSW9.6   : ON
      DSW9.7   : OFF
      DSW9.8   : ON

    - RZN2H Evaluation board 2 (EVB2) ... [pcie_ep_1lane_2channel_rzn2h_evk_cr52_0_ep]
      * Endpoint (Link Mode: 1Lane/2Channel)
      DSW4.1   : OFF
      DSW4.2   : OFF
      DSW4.3   : ON
      DSW4.5   : OFF
      DSW4.6   : OFF
      DSW4.7   : OFF
      DSW4.8   : OFF

      DSW5.1   : OFF
      DSW5.2   : OFF
      DSW5.8   : OFF

5. Hardware Connections:
    (1) Connect the CN26 port on evaluation board to the PC using USB Micro-B cable for debugging.
    (2) Connect the CN27 port on evaluation board to the PC using USB Mini-B cable for serial terminal
        communication (Tera Term).
    (3) Connect the CN13 port on evaluation board to a power source using a USB Type-C cable for board
        power supply.
    (4) Slide SW1 "POWER_SW" from OFF to ON side to turn on the power supply for evaluation board.
    (5) Connecting Evaluation boards
        Note : Prepare the counterpart board.

        Example of connection
        |     | EVB1 | EVB2 | cable   |
        | --- | ---- | ---- | ------- |
        | 1   | CN11 | CN11 | PCIe x4 |
        | 2   | CN11 | CN11 | PCIe x1 |
        | 3   | CN12 | CN11 | PCIe x1 |
        | 4   | CN12 | CN12 | PCIe x1 |

6. Verifying Operations:
    FSP Configuration
      Depending on the connector used, configure the FSP settings as follows.

      *CN11
        [pcie_rc_1lane_2channel_rzn2h_evk_cr52_0_ep]
          - [Stack]->[g_pci_rc0 PCI(r_pcie_rc)]->[Module g_pci_rc0 PCI(r_pcie_rc)]->[General]->[Channel]->0(default)
          - [Stack]->[g_pci_rc0 PCI(r_pcie_rc)]->[Module g_pci_rc0 PCI(r_pcie_rc)]->[PCIe Window Setting]->[PCIe Window
            Setting 0]->[PCIe Window Base(64bit width,4KB boundary)]->0x0000000400000000(default)

        [pcie_ep_1lane_2channel_rzn2h_evk_cr52_0_ep]
          - [Stack]->[g_pci_ep0 PCI(r_pcie_ep)]->[Module g_pci_ep0 PCI(r_pcie_ep)]->[General]->[Channel]->0(default)

      *CN12
        [pcie_rc_1lane_2channel_rzn2h_evk_cr52_0_ep]
          - [Stack]->[g_pci_rc0 PCI(r_pcie_rc)]->[Module g_pci_rc0 PCI(r_pcie_rc)]->[General]->[Channel]->1
          - [Stack]->[g_pci_rc0 PCI(r_pcie_rc)]->[Module g_pci_rc0 PCI(r_pcie_rc)]->[PCIe Window Setting]->[PCIe Window
            Setting 0]->[PCIe Window Base(64bit width,4KB boundary)]->0x0000000600000000

        [pcie_ep_1lane_2channel_rzn2h_evk_cr52_0_ep]
          - [Stack]->[g_pci_ep0 PCI(r_pcie_ep)]->[Module g_pci_ep0 PCI(r_pcie_ep)]->[General]->[Channel]->1

    Macro Variable
      Below is the explanation of the macro variables in r_pcie_rc_apl.c.
      After setting these numbers, you can change the operation of the sample program by building it.

      [pcie_rc_1lane_2channel_rzn2h_evk_ca55_0_ep]
      | Macro variable                   | Default    | Macro variable details                                         |
      | -------------------------------- | ---------- | -------------------------------------------------------------- |
      | PCIE_DMAC_CH                     | 0          | DMAC channel settings for PCIe module (0 - 7)                  |
      | PCI_CONFIG_READ_WRITE_TEST       | 1          | Switching R/W test of configuration settings                   |
      | PCI_MEMORY_READ_WRITE_TEST       | 1          | Switching of memory R/W test (DMAC not used)                   |
      | PCI_DMAC_READ_WRITE_TEST         | 1          | Switching of memory R/W test (DMAC used)                       |
      | PCI_MEMORY_READ_WRITE_SPEED_TEST | 1          | Switching the speed measurement test of memory R/W             |
      |                                  |            | (DMAC not used)                                                |
      | PCI_DMAC_READ_WRITE_SPEED_TEST   | 1          | Switching the speed measurement test of memory R/W (DMAC used) |
      | PCI_DMAC_WRITE_ADDR              | 0x10110000 | R/W test data storage destination when using DMAC              |
      |                                  |            | (DMAC source address)                                          |
      | PCI_WRITE_BUF                    | 0x1000     | R/W test data buffer size                                      |
      | PCIE_MIRROR_BASE_ADDR            | ---        | PCIe mirror address is 0xA0000000 for 0ch and 0xB0000000       |
      |                                  |            | for 1ch.(No changes are required.)                             |

    1. Window : pcie_ep_1lane_2channel_rzn2h_evk_cr52_0_ep
       Start debugging the EP Device.

    2. R_SCI_UART_Open() is executed and initializes the SCI0 settings.

    3. R_PCIE_EP_Open() is executed and initializes the PCIe EP settings.

    4. The following will be displayed on the EP device terminal.
       After this, if you enter "1" at any time, the data in the AXI Window will be output,
       and then the program will enter an infinite loop (end of program operation).

          [EP device terminal]
             * Display AXI Window of EP Device
             [1] = Scan start.
             [2] = The end of the program.
             Select No.>

    5. Change Window : pcie_rc_1lane_2channel_rzn2h_evk_cr52_0_ep
       Start debugging the RC Device.

    6. R_SCI_UART_Open() is executed and initializes the SCI0 settings.

    7. R_PCIE_RC_Open() is executed and initializes the PCIe RC settings.

    8. R_PCIE_RC_LinkStatusGet() is executed and the RC Device waits for linkup with the EP Device.

    9. After completing each setting of the Device, link up the RC Device and EP Device.

    10. The test operation of "func1" will start.
        Read the values of the following two registers of the EP device and display them on the RC device terminal.
          * PCI_EP_RID_CC_F0
          * PCI_EP_SUBSID_F0

    11. The test operation of "func2" will start.
        Set the value of bit10 of the PCI_EP_COM_STA_F0 register of the EP device to "1".
        The before and after values of the register are displayed on the RC device terminal.

    12. The test operation of "func3" will start.
        Write data to the AXI Window of the EP Device set in step 4.
        If the transfer fails without showing that the "transfer complete" on the RC device terminal, please check the
        notes.

    13. The test operation of "func4" will start.
        Use the DMAC to perform R/W to the AXI window of the EP device set up in step 4.
        If the transfer fails without showing that the "transfer complete" on the RC device terminal, please check the
        notes.

    14. The test operation of "func5" will start.
        Perform the same operation as in step 12 and measure the speed.
        If the measurement results are not displayed on the RC device terminal and an error occurs, please check the
        notes.

    15. The test operation of "func6" will start.
        Perform the same operation as in step 13 and measure the speed.
        If the measurement results are not displayed on the RC device terminal and an error occurs, please check the
        notes.

    16. Function confirmation of PCIe func1 to func6 is completed.

    Step12 - 15 Note
    - If a memory transfer fails, check the FSP settings for each project to ensure they comply with the following
      rules.

      1. Make the values of "PCIe Window Mask" of RC project and "AXI Window Mask" of EP project equal.

      2. Make the values of "PCIe Window Destination" of RC project and "AXI Window Base" of EP project equal.

      3. Do not set each Window to a reserved area.

      4. Set the AXI Window Base, PCIe Window Destination, and AXI Window Destination to the non-cache area of System
         SRAM.

      PCIe Window of the RC Device, AXI Window of the EP Device setting example and Memory write results.

        Example1)
            RC project(CN11):
                PCIe Window Base...0x400000000, PCIe Window Mask...0x00000FFF, PCIe Window Destination...0x10180000
            EP project(CN11):
                AXI Window Base...0x10180000, AXI Window Mask...0x00000FFF, AXI Window Destination...0x10180000
        Result1 )
            If you write any value to the RC Device memory (0xA0000000 - 0xA0000FFF),
            it will be written to the EP Device memory (0x10180000 - 0x10180FFF).

        Example2)
            RC project(CN12):
                PCIe Window Base...0x600000000, PCIe Window Mask...0x00000FFF, PCIe Window Destination...0x10200000
            EP project(CN12):
                AXI Window Base...0x10200000, AXI Window Mask...0x00000FFF, AXI Window Destination...0x10201000
        Result2 )
            If you write any value to the RC Device memory (0xB0000000 - 0xB0000FFF),
            it will be written to the EP Device memory (0x10201000 - 0x10201FFF).

        Example3)
            RC project(CN11):
                PCIe Window Base...0x400000000, PCIe Window Mask...0x00000FFF, PCIe Window Destination...0x10180000
            EP project(CN12):
                AXI Window Base...0x10180000, AXI Window Mask...0x00000FFF, AXI Window Destination...0x10181000
        Result3 )
            If you write any value to the RC Device memory (0xA0000000 - 0xA0000FFF),
            it will be written to the EP Device memory (0x10181000 - 0x10181FFF).

    - EWARM environment

    1. Connect ICE and start EWARM.

    2. Open the sample project "pcie_rc_1lane_2channel_rzn2h_evk_cr52_0_ep.eww"(or
       pcie_ep_1lane_2channel_rzn2h_evk_cr52_0_ep.eww).

    3. Start the Smart Configurator from [Tools].
      - The Smart Configurator must be registered in advance under [Tools]-[Configure Tools].

        Menu Text          : "FSP Smart Configurator"
        Command            : "$RASC_EXE_PATH$"
        Argument           : "--compiler IAR configuration.xml"
        Initial Directory  : "$PROJ_DIR$"

      - Specify the absolute installation path of [rase.exe] in "RASC_EXE_PATH" in [buildinfo.ipcf].

    4. Generate the code in the Smart Configurator.

    5. Select the "Rebuild All" item from the "Project" menu to rebuild the project.

    6. While the board and I-jet are connected, click on the "Download and debug" button in the "Project" toolbar.
       The program will break at the first code in "main".

    7. Press the "Go" button again to execute the program.
       Initial settings of cores and registers in SSLB and the sample application program will be run.

    - e²studio environment

    1. Connect ICE and start e²studio.

    2. Import the sample project.
      - Select "File" -> "Import" -> General "Existing Projects into Workspace" from e²studio toolbar.
      - Check the "select root directory" and select pcie_rc_1lane_2channel_rzn2h_evk_cr52_0_ep (or
        pcie_ep_1lane_2channel_rzn2h_evk_cr52_0_ep) and push "Finish".

    3. Generate the code in the Smart Configurator.
       Click "Generate Project Content" under "configuration.xml".

    4. Select the "Build All" item from the "Project" menu to rebuild the project.

    5. While the board and J-LINK are connected, in [Project Explorer] view,
       right click the node of the project to be debugged and select [Debug As]->[Renesas DBG Hardware Debugging] menu.

    6. Press the "Resume" button.
       The program will break at "hal_entry();"in main.c .

    7. Press the "Resume" button again to execute the application program.

Note:

1. This sample program is a program that displays PCIe test results on a PC (terminal software) via a COM port.
   Set the serial ports on the RC and EP devices as follows.
   Port         : When connected to a PC via a USB serial port, you will see two COM ports.
                  Connect to the higher numbered COM port of the two ports.
                  If no characters are output to the terminal when the program is running,
                  try connecting the other COM.
   Baud rate    : 115200
   Data         : 8bit
   Parity       : None
   Stop         : 1bit
   Flow control : none

   The details of the operation flow are shown below.

2. During the build, if a window appears searching for Smart Configurator, enter the number that indicates fsp v4.3.0
   and press Enter.

3. when using "printf()" or "gets()" in this sample program, uncheck the default "Use newlib-nano" and check "Do not use
   syscalls".
   These settings are in Properties -> C/C++ Build -> Setting -> Tool Settings.

4. (e²studio environment only)
   After building the project, the build completes normally, but there are times when warning markers such as "Cannot
   resolve symbol '****'" do not disappear.
   In that case, there is no problem in debugging as it is.
   If you want to remove the warning mark, after right-clicking "pcie_rc_1lane_2channel_rzn2h_evk_cr52_0_ep" in Project
   Explorer, it can be deleted by "Index" > "Rebuild".

5. Since this sample program executes RAM, it is prohibited to press the "Reset" button during debugging.

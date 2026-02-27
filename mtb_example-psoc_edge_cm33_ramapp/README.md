# PSOC&trade; Edge CM33 RAM APP
This code example demonstrates how to leverage the Alternate Serial Interface (ASF) capabilities of the Extended Boot to load and execute a CM33 RAM APP directly from SRAM. This process enables the application to run from the SRAM, without the need for storing any code on the flash memory.

CM33 RAM APP is designed to execute in the Secure Processing Environment (SPE), with CM33 CPU running in secure mode.It can program an application into the external flash QSPI memory using the Device Firmware Update (DFU) protocol.This code example uses the SPI interface demonstrate the serial commuincation.

Since this code is not programmed to the flash memory, on every power cycle, it is necessary to follow a series of steps to load the application into RAM and subsequently launch it.

[View this README on GitHub.](replace_code_example_github_readme_url)

[Provide feedback on this code example.](replace_code_example_voc_survey_url)

See [Design and Implementation](docs/design_and_implementation.md) for the functional description of this code example. <br>


## Requirements

- [ModusToolbox&trade; software](https://www.infineon.com/modustoolbox) v3.7 or later (tested with v3.7)
- Board support package (BSP) minimum required version: 1.0.0
- Programming language: C
- DFU Host Tool : v2.5.1 or above
- Associated parts: All [PSOC&trade; Edge MCU](https://www.infineon.com/products/microcontroller/32-bit-psoc-arm-cortex/32-bit-psoc-edge-arm) parts


## Supported toolchains (make variable 'TOOLCHAIN')

- GNU Arm&reg; embedded compiler v14.2.1 (`GCC_ARM`) - Default value of `TOOLCHAIN`
- Arm&reg; Compiler v6.22 (`ARM`)
- IAR C/C++ Compiler v9.50.2 (`IAR`)
- LLVM Embedded Toolchain for Arm&reg; v19.1.5 (`LLVM_ARM`)


## Supported kits (make variable 'TARGET')

- [PSOC&trade; Edge E84 Evaluation Kit](https://www.infineon.com/KIT_PSE84_EVAL) (`KIT_PSE84_EVAL_EPC2`) – Default value of `TARGET`
- [PSOC&trade; Edge E84 Evaluation Kit](https://www.infineon.com/KIT_PSE84_EVAL) (`KIT_PSE84_EVAL_EPC4`)


## Hardware setup

<details><summary><b> For PSOC&trade; Edge E84 Evaluation Kit `KIT_PSE84_EVAL` </b>'
</summary>

   1. Extended Boot Serial Interface selection <br>
   To select SPI Interface as Extended Boot Alternate Serial Interface, make the following connection:
      - Keep J20 Jumper in 2-3 position

      **Table 1** provides the details on how to select other Interface as Extended Boot Alternate Serial Interface. This CE uses SPI as the default interface.
               
      **Table 1 : Serial interface selection**

      Serial connection | J20 position | J21 position 
      -------  | --------------------- |------
      Disabled | NC | X 
      SPI | 2-3 | NC / 2-3
      I2C | 2-3 | 1-2
      UART | 1-2 | X

      <br> 

   2. Serial communication pin connection <br>
      To use the SPI transport of Extended Boot Alternate Serial Interface, make the following connections:
      1. Connect SERIAL_INT3 PIN on EVK to SCLK (Pin 3) of MiniProg4
      2. Connect SERIAL_INT2 PIN on EVK to MOSI (Pin 7) of MiniProg4
      3. Connect SERIAL_INT1 PIN on EVK to MISO (Pin 9) of MiniProg4
      4. Connect SERIAL_INT0 PIN on EVK to SS (Pin 5) of MiniProg4
      5. Make the required VDD (1.8 V) and GND connections

      **Table 2** and **Figure 1** provides the details on how to make the connection to use other interface. This CE uses SPI as the default interface.         

         **Table 2: Serial interface connection**
         <table>
         <tr> 
         <th>Interface </th>
         <th> Signal <br> (MiniProg4 Pins) </th>
         <th>EVK pins</th> </tr>

         <tr>
         <th rowspan=2> UART </th>
         <td> RX </td>
         <td> SERIAL_INT3</td>
         </tr>
         <tr>
         <td>TX</td>
         <td>SERIAL_INT2</td></tr>

         <tr>
         <th rowspan=2> I2C </th>
         <td> SCL </td>
         <td> SERIAL_INT3</td>
         </tr>
         <tr>
         <td>SDA</td>
         <td>SERIAL_INT2</td></tr>

         <tr>
         <th rowspan=4> SPI </th>
         <td> MOSI</td>
         <td> SERIAL_INT2</td>
         </tr>
         <tr>
         <td>SCLK</td>
         <td>SERIAL_INT3</td></tr>
         <tr>
         <td>SS</td>
         <td>SERIAL_INT0</td></tr>
         <tr>
         <td>MISO</td>
         <td>SERIAL_INT1</td></tr>
         </table>

         <br>

      **Figure 1. Sample interface connection**

      ![](images/serial-interface.png)

   3. This CE requires to use both KitProg3 (onboard EVK) and MiniProg4 (external) to the PC. **Figure 2** shows the sample hardware connection required for the CE
   
      **Figure 2. Sample hardware connection**
      
      ![](images/serial_hw_conn.png)

   </details>


## Software setup

See the [ModusToolbox&trade; tools package installation guide](https://www.infineon.com/ModusToolboxInstallguide) for information about installing and configuring the tools package.

Install a terminal emulator if you do not have one. Instructions in this document use [Tera Term](https://teratermproject.github.io/index-en.html).


## Operation

See [Using the code example](docs/using_the_code_example.md) for instructions on creating a project, opening it in various supported IDEs, and performing tasks, such as building, programming, and debugging the application within the respective IDEs.

**Note**: This code example demostrates the programming of [Hello World](https://github.com/Infineon/mtb-example-psoc-edge-hello-world/tree/master) application. User needs to create the PSOC Edge Hello World application separately. 

1. Connect the board to your PC using the provided USB cable through the KitProg3 USB connector
   > **Note**: This is required to get the logs printed from CM33 RAM APP.

2. Open a terminal program and select the KitProg3 COM port. Set the serial port parameters to 8N1 and 115200 baud

3. Enable and select the desired Alternate Serial Interface of Extended boot. <br> Refer to **Table 1** in  [**Hardware setup**](#hardware-setup) for configuration details

4. Connect Minprog4 to your PC and make required pin connections to MiniProg4 for the selected serial interface.
<br> Refer to **Table 2** in [**Hardware setup**](#hardware-setup) for connection details

5. Download and launch CM33 RAM APP using the Extended Boot's ASF as per the following steps 
   > **Note:** DFU Host Tool is required to communicate with the target.

      1. ***mdbdfu*** file having the required command sequence is provided here - **`<CM33 RAM Application>`/RAMAPP.mtbdfu**. Open the file and update the `dataFile` field in "commands" section with absolute path of the project hex file **`<CM33 RAM Application>`/build/app_combined.hex**

      2. Ensure that the instructions in the [**Hardware Setup**](#hardware-setup) section are followed

      3. Connect MinProg4 to the PC and perform a XRES/Power cycle of the board

      4. Use either the DFU Host Tool GUI or CLI to download and launch the CM33 RAM APP

         <details><summary><b>Using DFU Host Tool GUI</b></summary>
         
         1. Open the DFU Host Tool GUI by double-clicking on **`<install-path>`/ModusToolbox/tools_3.7/dfuh-tool/dfuh-tool.exe**

         3. Select **`<CM33 RAM Application>`/RAMAPP.mtbdfu** as the input file to DFU Host Tool

         4. Select the SPI interface and update the configuration as per [Serial transport configurations](docs/design_and_implementation.md#alternate-serial-interfaces) in the **Design and Implementation** section

         5. Click on the **Execute** button. See **Figure 3**

            **Figure 3. DFU Host Tool GUI**
            
            ![](images/gui.png)

         </details>

         <details><summary><b>Using DFU Host Tool CLI</b></summary>
         
         1. Open the modus-shell terminal, move to DFU Host Tool directory - **`<install-path>`/ModusToolbox/tools_3.7/dfuh-tool**

         2. Execute the below DFU CLI command from the DFU Host Tool directory in the shell terminal

               
               dfuh-cli.exe --custom-command path-to-mtbdfu-file --hwid Probe-id/COM Port  --interface-params 
              
               For example: To use SPI interface, use the following command
              
               dfuh-cli.exe --custom-command  `<CM33 RAM Application>`/RAMAPP.mtbdfu --hwid MiniProg4-111B0FD101310400 --spi-clockspeed 1.0 --spi-mode 0

               **Figure 4. Terminal output of DFU Host Tool CLI**
               
               ![](images/cli.png)

         </details>

         > **Note:** 
            1. Above command is given for the default Interface (SPI) configurations, change the above command as required for other interface/configurations.
            2. Refer to [DFU Host Tool for ModusToolbox User Guide](https://www.infineon.com/ModusToolboxDFUHostTool) for details.
            3. DFU Host Tool depends on *QTSerialBus* and *libusb*, it's implementation may vary accross different Operating Systems or even between versions of the same Operationg System. As a result, performance of DFU Host Tool may differ - it could run faster or slower potentially causing communication failures during application download. To mitigate this, please update *delayMS* and *timeoutMS* fields in **RAMAPP.mtbdfu** file to fine-tune the timing as needed.

            
      5. Observe the logs on Tera Term for the CM33 RAM application . See **Figure 5** 

         **Figure 5. Sample output as displayed on Tera Term**

         ![](images/output.png)

6. Next, build the PSOC Edge Hello World code example. Do not program.
7. Keep J20 Jumper in NC position. This is required to ensure that on the next boot , Extended boot will boot from the NVM location.
7. Download and launch the Hello world application using the CM33 RAM Application.

      1. ***mdbdfu*** file having the required command sequence is provided here - **`<CM33 RAM Application>`/Program.mtbdfu**. Open the file and update the `dataFile` field in "commands" section with absolute path of the project hex file **`<Hello World Application>`/build/app_combined.hex**

      2. Ensure that the instructions in the [**Hardware Setup**](#hardware-setup) section are followed

      3. Connect MinProg4 to the PC and perform a XRES/Power cycle of the board

      4. Use either the DFU Host Tool GUI or CLI to program and launch the Hello World application

          <details><summary><b>Using DFU Host Tool GUI</b></summary>
         
          1. Open the DFU Host Tool GUI by double-clicking on **`<install-path>`/ModusToolbox/tools_3.7/dfuh-tool/dfuh-tool.exe**

          2. Select **`<CM33 RAM Application>`/Program.mtbdfu** as the input file to DFU Host Tool

          3. Select the SPI interface and update the configuration as per [Serial transport configurations](docs/design_and_implementation.md#alternate-serial-interfaces) in the **Design and Implementation** section

          4. Click on the **Execute** button. See **Figure 6**

            **Figure 6. DFU Host Tool GUI**
            
            ![](images/gui_2.png)

         </details>

         <details><summary><b>Using DFU Host Tool CLI</b></summary>

         1. Open the modus-shell terminal, move to DFU Host Tool directory - **`<install-path>`/ModusToolbox/tools_3.7/dfuh-tool**
         2. Execute the below DFU CLI command from the DFU Host Tool directory in the shell terminal

               
               dfuh-cli.exe --custom-command path-to-mtbdfu-file --hwid Probe-id/COM Port  --interface-params 
               
               For example: To use SPI interface, use the following command
               
               dfuh-cli.exe --custom-command  `<CM33 RAM Application>`/Program.mtbdfu --hwid MiniProg4-111B0FD101310400 --spi-clockspeed 1.0 --spi-mode 0


               **Figure 7. Terminal output of DFU Host Tool CLI**
               
               ![](images/cli_2.png)

         </details>

         > **Note:** 
            1. Above command is given for the default Interface (SPI) configurations, change the above command as required for other interface/configurations.
            2. Refer to [DFU Host Tool for ModusToolbox User Guide](https://www.infineon.com/ModusToolboxDFUHostTool) for details.
            3. DFU Host Tool depends on *QTSerialBus* and *libusb*, it's implementation may vary accross different Operating Systems or even between versions of the same Operationg System. As a result, performance of DFU Host Tool may differ - it could run faster or slower potentially causing communication failures during application download. To mitigate this, please update *delayMS* and *timeoutMS* fields in **Program.mtbdfu** file to fine-tune the timing as needed.

      5. Observe the logs on Tera Term for succesful application programming and lauching  See **Figure 8** 

            **Figure 8. Sample output as displayed on Tera Term**

            ![](images/output_2.png)

   ### Firmware update using CM33 RAM Application and Edge Protect Bootloader 

   Follow the next instructions only if you require to perform firmware update using the CM33 RAM application .

   1.  Program boot image of the application.
       1. Follow the instructions in [AN237857](https://www.infineon.com/assets/row/public/documents/30/42/infineon-an237857-edge-protect-bootloader-psoc-edge-mcu-applicationnotes-en.pdf) **Edge Protect Bootloader for PSOC&trade Edge MCU** to add the proj_bootloader to the Hello World application. 
       2. Configure the application as instructed in [AN237857](https://www.infineon.com/assets/row/public/documents/30/42/infineon-an237857-edge-protect-bootloader-psoc-edge-mcu-applicationnotes-en.pdf) for firmware update.
       3. Use the **boot_with_bldr.json** combiner signer file for the boot image in the common.mk of the Hello World application

          COMBINE_SIGN_JSON?=bsps/TARGET_APP_KIT_PSE84_EVAL_EPC2/config/GeneratedSource/boot_with_bldr.json

       4. Build and program the boot image of the Hello World application.

   2. Perform firmware update using the CM33 RAM application
       1. Use the **boot_with_bldr_upgr.json** combiner signer file for the upgrade image in the common.mk of the Hello World application

          COMBINE_SIGN_JSON?=bsps/TARGET_APP_KIT_PSE84_EVAL_EPC2/config/GeneratedSource/boot_with_bldr_upgr.json

      2. Build the Hello World application. Do not program
      3. Use either the DFU Host Tool GUI or CLI to program and launch the Hello World application

         <details><summary><b>Using DFU Host Tool GUI</b></summary>
         
          1. Open the DFU Host Tool GUI by double-clicking on **`<install-path>`/ModusToolbox/tools_3.7/dfuh-tool/dfuh-tool.exe**

          2. Select **`<Workspace>/<CodeExampleName>`/Program.mtbdfu** as the input file to DFU Host Tool

          3. Select the SPI interface and update the configuration as per [Serial transport configurations](docs/design_and_implementation.md#alternate-serial-interfaces) in the **Design and Implementation** section

          4. Click on the **Execute** button. See **Figure 9**

            **Figure 9. DFU Host Tool GUI**
            
            ![](images/gui_2.png)

         </details>

         <details><summary><b>Using DFU Host Tool CLI</b></summary>

         1. Open the modus-shell terminal, move to DFU Host Tool directory - **`<install-path>`/ModusToolbox/tools_3.7/dfuh-tool**
         2. Execute the below DFU CLI command from the DFU Host Tool directory in the shell terminal

               
               dfuh-cli.exe --custom-command path-to-mtbdfu-file --hwid Probe-id/COM Port  --interface-params 
               
               For example: To use SPI interface, use the following command
               
               dfuh-cli.exe --custom-command  `<Workspace>/<CodeExampleName>`/Program.mtbdfu --hwid MiniProg4-111B0FD101310400 --spi-clockspeed 1.0 --spi-mode 0


               **Figure 10. Terminal output of DFU Host Tool CLI**
               
               ![](images/cli_2.png)

         </details>

         > **Note:** 
             1. Above command is given for the default Interface (SPI) configurations, change the above command as required for other interface/configurations.<br>
             2. Refer to [DFU Host Tool for ModusToolbox User Guide](https://www.infineon.com/ModusToolboxDFUHostTool) for details.<br>
             3. DFU Host Tool depends on *QTSerialBus* and *libusb*, it's implementation may vary accross different Operating Systems or even between versions of the same Operationg System. As a result, performance of DFU Host Tool may differ - it could run faster or slower potentially causing communication failures during application download. To mitigate this, please update *delayMS* and *timeoutMS* fields in **Program.mtbdfu** file to fine-tune the timing as needed.

      4. Observe the logs on Tera Term for succesful application programming and lauching  

## Related resources

Resources  | Links
-----------|----------------------------------
Application notes  | [AN235935](https://www.infineon.com/AN235935) – Getting started with PSOC&trade; Edge E8 MCU on ModusToolbox&trade; software <br> [AN237849](https://www.infineon.com/AN237849) –  PSoC&trade; Edge E84 MCU on Security User Guide <br>**DFU Host Tool UG** – [ModusToolbox™ DFU Host tool user guide](https://www.infineon.com/ModusToolboxDFUHostTool)
Code examples  | [Using ModusToolbox&trade;](https://github.com/Infineon/Code-Examples-for-ModusToolbox-Software) on GitHub
Device documentation | [PSOC&trade; Edge MCU datasheets](https://www.infineon.com/products/microcontroller/32-bit-psoc-arm-cortex/32-bit-psoc-edge-arm#documents) <br> [PSOC&trade; Edge MCU reference manuals](https://www.infineon.com/products/microcontroller/32-bit-psoc-arm-cortex/32-bit-psoc-edge-arm#documents)
Development kits | Select your kits from the [Evaluation board finder](https://www.infineon.com/cms/en/design-support/finder-selection-tools/product-finder/evaluation-board)
Libraries  | [mtb-dsl-pse8xxgp](https://github.com/Infineon/mtb-dsl-pse8xxgp) – Device support library for PSE8XXGP <br> [retarget-io](https://github.com/Infineon/retarget-io) – Utility library to retarget STDIO messages to a UART port <br> [serial-memory](https://github.com/Infineon/serial-memory) – Serial Flash Middleware for External memory interface
Tools  | [ModusToolbox&trade;](https://www.infineon.com/modustoolbox) – ModusToolbox&trade; software is a collection of easy-to-use libraries and tools enabling rapid development with Infineon MCUs for applications ranging from wireless and cloud-connected systems, edge AI/ML, embedded sense and control, to wired USB connectivity using PSOC&trade; Industrial/IoT MCUs, AIROC&trade; Wi-Fi and Bluetooth&reg; connectivity devices, XMC&trade; Industrial MCUs, and EZ-USB&trade;/EZ-PD&trade; wired connectivity controllers. ModusToolbox&trade; incorporates a comprehensive set of BSPs, HAL, libraries, configuration tools, and provides support for industry-standard IDEs to fast-track your embedded application development


## Other resources

Infineon provides a wealth of data at [www.infineon.com](https://www.infineon.com) to help you select the right device, and quickly and effectively integrate it into your design.


## Document history


Document title: *CE239202* - *PSOC™ Edge CM33 RAM APP*

 Version | Description of change
 ------- | ---------------------
 1.x.0   | New code example <br> Early access release
 2.0.0   | GitHub release
 2.1.0   | Enabled and configured PPC<br> README Update
 2.2.0   | Update PPC configuration
 3.0.0   | Updated to use SPI interface. <br> Added DFU MW support for programming application

<br>

All referenced product or service names and trademarks are the property of their respective owners.

The Bluetooth&reg; word mark and logos are registered trademarks owned by Bluetooth SIG, Inc., and any use of such marks by Infineon is under license.

---------------------------------------------------------

© Cypress Semiconductor Corporation, 2023-2025. This document is the property of Cypress Semiconductor Corporation, an Infineon Technologies company, and its affiliates ("Cypress").  This document, including any software or firmware included or referenced in this document ("Software"), is owned by Cypress under the intellectual property laws and treaties of the United States and other countries worldwide.  Cypress reserves all rights under such laws and treaties and does not, except as specifically stated in this paragraph, grant any license under its patents, copyrights, trademarks, or other intellectual property rights.  If the Software is not accompanied by a license agreement and you do not otherwise have a written agreement with Cypress governing the use of the Software, then Cypress hereby grants you a personal, non-exclusive, nontransferable license (without the right to sublicense) (1) under its copyright rights in the Software (a) for Software provided in source code form, to modify and reproduce the Software solely for use with Cypress hardware products, only internally within your organization, and (b) to distribute the Software in binary code form externally to end users (either directly or indirectly through resellers and distributors), solely for use on Cypress hardware product units, and (2) under those claims of Cypress's patents that are infringed by the Software (as provided by Cypress, unmodified) to make, use, distribute, and import the Software solely for use with Cypress hardware products.  Any other use, reproduction, modification, translation, or compilation of the Software is prohibited.
<br>
TO THE EXTENT PERMITTED BY APPLICABLE LAW, CYPRESS MAKES NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, WITH REGARD TO THIS DOCUMENT OR ANY SOFTWARE OR ACCOMPANYING HARDWARE, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.  No computing device can be absolutely secure.  Therefore, despite security measures implemented in Cypress hardware or software products, Cypress shall have no liability arising out of any security breach, such as unauthorized access to or use of a Cypress product. CYPRESS DOES NOT REPRESENT, WARRANT, OR GUARANTEE THAT CYPRESS PRODUCTS, OR SYSTEMS CREATED USING CYPRESS PRODUCTS, WILL BE FREE FROM CORRUPTION, ATTACK, VIRUSES, INTERFERENCE, HACKING, DATA LOSS OR THEFT, OR OTHER SECURITY INTRUSION (collectively, "Security Breach").  Cypress disclaims any liability relating to any Security Breach, and you shall and hereby do release Cypress from any claim, damage, or other liability arising from any Security Breach.  In addition, the products described in these materials may contain design defects or errors known as errata which may cause the product to deviate from published specifications. To the extent permitted by applicable law, Cypress reserves the right to make changes to this document without further notice. Cypress does not assume any liability arising out of the application or use of any product or circuit described in this document. Any information provided in this document, including any sample design information or programming code, is provided only for reference purposes.  It is the responsibility of the user of this document to properly design, program, and test the functionality and safety of any application made of this information and any resulting product.  "High-Risk Device" means any device or system whose failure could cause personal injury, death, or property damage.  Examples of High-Risk Devices are weapons, nuclear installations, surgical implants, and other medical devices.  "Critical Component" means any component of a High-Risk Device whose failure to perform can be reasonably expected to cause, directly or indirectly, the failure of the High-Risk Device, or to affect its safety or effectiveness.  Cypress is not liable, in whole or in part, and you shall and hereby do release Cypress from any claim, damage, or other liability arising from any use of a Cypress product as a Critical Component in a High-Risk Device. You shall indemnify and hold Cypress, including its affiliates, and its directors, officers, employees, agents, distributors, and assigns harmless from and against all claims, costs, damages, and expenses, arising out of any claim, including claims for product liability, personal injury or death, or property damage arising from any use of a Cypress product as a Critical Component in a High-Risk Device. Cypress products are not intended or authorized for use as a Critical Component in any High-Risk Device except to the limited extent that (i) Cypress's published data sheet for the product explicitly states Cypress has qualified the product for use in a specific High-Risk Device, or (ii) Cypress has given you advance written authorization to use the product as a Critical Component in the specific High-Risk Device and you have signed a separate indemnification agreement.
<br>
Cypress, the Cypress logo, and combinations thereof, ModusToolbox, PSoC, CAPSENSE, EZ-USB, F-RAM, and TRAVEO are trademarks or registered trademarks of Cypress or a subsidiary of Cypress in the United States or in other countries. For a more complete list of Cypress trademarks, visit www.infineon.com. Other names and brands may be claimed as property of their respective owners.
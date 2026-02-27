[Click here](../README.md) to view the README.

## Design and implementation

The code example demonstrates how to download a user application to SRAM using the Extended Boot's built-in ASF that supports the DFU protocol. Once the image is downloaded, Extended Boot verifies and launches it. It demonstrates the integration of Device Firmware Update (DFU) middleware to the CM33 RAM Application to program user application to the external flash memory. This code example uses SPI as the default serial interface.

This CM33 RAM APP is launched by CM33 Extended Boot from a predefined address 0x34008000 (See [AN237849](https://www.infineon.com/AN237849) –  PSOC&trade; Edge E84 MCU on Security user guide).

The CM33 RAM APPs can be used to program external Flash, run a special manufacturing test, or any other code the OEM wants to execute but does not want or need that code programmed into non-volatile memory. This CE acts as a reference for such use cases.

**Figure 1** shows the boot flow of CM33 RAM APP.

**Figure 1. CM33 RAM APP boot flow**

![](images/bootflow.png)


### Alternate serial interfaces

The default Extended Boot supports I2C, UART, and SPI serial interfaces. <br> See **Table 1** for the default configuration details. User must ensure that the configuration of the DFU host tool matches as defined below.

**Table 1. Serial transport configurations**
    
   DFU transport: I2C| Default |Description
   :---------------- | :------ | :-----
   Address           | 53      | 7-bit slave device address
   Data rate         | 400 kbps| DFU supports standard data rates from 50 kbps to 1 Mbps

   <br>

   DFU transport: UART| Default  | Description
   :----------------- | :------- | :-----
   Baud rate (bps)     | 115200   | Supports standard baud rates from 19200 to 115200
   Data width         | 8 bits   | Standard frame
   Parity             | None     | Standard frame
   Stop bits          | 1 bit    | Standard frame
   Bit order          | LSB first| Standard frame

   <br>

   DFU transport: SPI | Default  | Description
   :------------------| :------  | :-----
   Shift direction    | MSB first| Default direction set as MSB first  
   Clock speed        | 1 MHz    | DFU supports 1 MHz SPI Clock speed
   Mode               | Mode 00  | Default mode set as Mode 00

   <br>


### DFU Host Tool

The DFU Host Tool is a stand-alone program included with the ModusToolbox&trade; software. This tool is used to communicate with the device programmed with an application that includes the DFU capability. The DFU Host Tool requires *.mtbdfu* file (JSON format) as an input file to communicate with the device. It should include a set of commands with the respective data to be sent to the device through the DFU Host Tool, using the DFU Command-Response protocol. This code example utilizes the following DFU commands sequence listed in **Table 2** to download and launch the CM33 RAM APP.

> **Note :** Refer to [**AN235935**](https://www.infineon.com/AN235935) and [**DFU Host tool UG**](https://www.infineon.com/ModusToolboxDFUHostTool) for more details on *.mtbdfu* file and DFU Commands.

**Table 2. DFU commands**

   DFU Command | Description
   :---------- | :----------
   0x37        | Send Data, used to send 16 bytes of data with each command repeated 32 times
   0x49        | Program Data, used to send address, checksum of data for programming a memory row. Repeated till the EOF
   0x50        | Schedules execution of CM33 RAM APP by Extended Boot

<br>


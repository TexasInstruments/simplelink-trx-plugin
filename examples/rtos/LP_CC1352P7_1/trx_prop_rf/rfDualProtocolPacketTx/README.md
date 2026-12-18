# rfDualProtocolPacketTx

---

Project Setup using the System Configuration Tool (SysConfig)
-------------------------
The purpose of SysConfig is to provide an easy to use interface for configuring
drivers, RF stacks, and more. The .syscfg file provided with each example
project has been configured and tested for that project. Changes to the .syscfg
file may alter the behavior of the example away from default. Some parameters
configured in SysConfig may require the use of specific APIs or additional
modifications in the application source code. More information can be found in
SysConfig by hovering over a configurable and clicking the question mark (?)
next to it's name.

Example Summary
---------------
The Dual Protocol Packet TX example illustrates how to transmit packets using two
different protocols alternately on a dual protocol PHY with the TRX Host RF driver.
The tranmsitter transmits packets alternating between FSK and OQPSK modulations
on two different frequencies. This example is meant to be used with another device
programmed with the Dual Protocol Packet RX example. For every OQPSK packet
transmitted, the green LED is toggled. For every FSK packet transmitted, the red
LED is toggled.

Peripherals Exercised
---------------------
* `CONFIG_PIN_GLED` - Toggled when OQPSK packets are transmitted over the RF interface
* `CONFIG_PIN_RLED` - Toggled when FSK packets are transmitted over the RF interface
* `TRX_HOST_SPI_CONTROLLER` - SPI interface between Host device and TRX. Controlled by the TRX Host RF Driver's hardware abstraction (HAL) layer
* `CONFIG_GPTIMER_0` - Timer used in TRX RF Host driver operation. Controlled by the TRX Host RF Driver's hardware abstraction (HAL) layer
* `TRX_HOST_SPI_INT` - IO from TRX to Host indicating SPI message from TRX --> Host. Controlled by the TRX Host RF Driver's hardware abstraction (HAL) layer
* `TRX_HOST_SPI_CS` - SPI Chip Select IO. Controlled by the TRX Host RF Driver's hardware abstraction (HAL) layer
* `TRX_RESET` - IO used to reset the TRX from the Host. Controlled by the TRX Host RF Driver's hardware abstraction (HAL) layer

Resources & Jumper Settings
---------------------------
> If you're using an IDE (such as CCS or IAR), please refer to Board.html in your project
directory for resources used and board-specific jumper settings. Otherwise, you can find
Board.html in the directory &lt;SDK_INSTALL_DIR&gt;/source/ti/boards/&lt;BOARD&gt;.

Board Specific Settings
-----------------------
The TRX Host RF Driver uses a HAL layer called the "platform". All IO, SPI, and Timer settings must be adjusted/implemented according to the host device setup being used. By default, this example will have a correct HAL configuration out-of-box for all supported TI launchpads.

Note: If you are using the BP-CC140xP-8-FE as the evaluation board for the CC140x device, the frequency range to use in the examples must be 862-870 MHz.
If you are using the BP-CC140xP-9-FE as the evaluation board for the CC140x device, the frequency range to use in the examples must be 902-928 MHz.
These limitations are due to the presence of a SAW filter which limit the frequency range on RX.

Supported TRX Devices and Boards
--------------------------------
The example is built for the host LaunchPad. The build cannot detect which TRX device or
BoosterPack is attached, so check that your combination is supported before running it.

| TRX device | Supported |
|------------|-----------|
| CC1407P | Yes |
| CC1404P | Yes |
| CC1402P | No, CC1402P does not support SUN O-QPSK |

PHY used: Dual protocol SUN O-QPSK / 2-GFSK, 100 kcps / 38.4 kbps (`rcl_settings_dualrx_sun_oqpsk_2gfsk38p4kbps`).

The project contains RF settings for two BoosterPacks:

| Folder | Exported for | Built by default |
|--------|--------------|------------------|
| `rfconfig/BP_CC140XP_X_FE` | CC1407P on BP-CC140XP-X-FE | Yes |
| `rfconfig/BP_CC140XP_89_DF` | CC1404P on BP-CC140XP-89-DF | No (excluded from build) |

BP-CC140XP-89-DF does not support CC1407P. For any other device and board combination, export the
same PHY for your device and board with SmartRF Studio 8 and replace the files.

Settings includes for each BoosterPack:

| BP_CC140XP_X_FE (default) | BP_CC140XP_89_DF |
|---------------------------|------------------|
| `rcl_settings_dualrx_sun_oqpsk_2gfsk38p4kbps_hash.h` | `rcl_settings_dualrx_sun_oqpsk_2gfsk38p4kbps_hash.h` |

To run the example on BP-CC140XP-89-DF:

1. Change the settings include in the example source to the BP_CC140XP_89_DF file (see the table above).
2. Exclude the `rfconfig/BP_CC140XP_X_FE/*.c` files from the build and add the
   `rfconfig/BP_CC140XP_89_DF/*.c` files. Both folders define the same symbols, so only one
   folder can be built. In CCS, right-click the file and select "Exclude from Build". With the
   makefile, edit the `OBJECTS` list and the matching build rule.
3. Lower the TX power to 16 dBm or less. The examples set 21.5 dBm, which needs the high PA on
   BP-CC140XP-X-FE. The BP-CC140XP-89-DF power table stops at 16 dBm.
4. The DIO setup in `TRX_DeviceConfigData` (`DIO2_HIGH_PA`, `DIO3_LOW_PA_AND_LNA`) matches the
   BP-CC140XP-X-FE front end. Check it against the BP-CC140XP-89-DF documentation.

Example Usage
-------------
Run the example. On another board, run the Dual Protocol Packet RX example,
which will receive packets from both protocols. This TX example will alternately
transmit packets using OQPSK and FSK modulation every 2 seconds. CONFIG_PIN_GLED
is toggled when OQPSK packets are transmitted. CONFIG_PIN_RLED is toggled when
FSK packets are transmitted. This allows you to visually confirm transmission
from both protocols.

Application Design Details
--------------------------
This example consists of a single task. When the task is executed it:

1. Initializes and gets access to the radio via the TRX Host RF Driver's TRX_Host_open API
2. Stores the device configuration (DIOs, clock, power mode and RF mode set to Proprietary FSK) using TRX_Host_storeDeviceConfig API
3. Erases non-volatile storage on the TRX to ensure a clean configuration state
4. Stores the dual-protocol PHY configuration (supporting both FSK and OQPSK) to the TRX
5. Persists the configuration to non-volatile memory for faster subsequent startups
6. Explicitly configures and stores an OQPSK TX command (slot 0) including:
    * Frequency (868 MHz)
    * Modem type (OQPSK)
    * PHY configuration ID
7. Explicitly configures and stores a FSK TX command (slot 1) including:
    * Frequency (869 MHz)
    * Modem type (FSK)
    * Same PHY configuration ID as OQPSK
8. Enters an infinite transmission loop that:
    * Alternates between OQPSK and FSK
    * Updates the PHY header based on the selected modulation
    * Stores the packet data stream to the TRX using TRX_Host_storeStream API
    * Submits the appropriate TX command (OQPSK or FSK) using TRX_Host_submitCmd API
    * Toggles CONFIG_PIN_GLED for OQPSK or CONFIG_PIN_RLED for FSK transmissions
    * Sleeps for 2 seconds before the next transmission


Transmitted packets include:
* Header (PHY-specific format: 4 bytes for SUN OQPSK, 1 byte for proprietary FSK)
* Payload (20 bytes filled with 0xAA for both modulations)

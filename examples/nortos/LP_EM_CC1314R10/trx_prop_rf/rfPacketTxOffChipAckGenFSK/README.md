# rfPacketTxOffChipAck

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
The Packet TX Off-chip ACK example illustrates how to transmit a packet and
listen for an acknowledgment (ACK) using the TRX Host RF Driver. The ACK
receive command is chained to the transmit command on the TRX and starts as soon
as the transmission ends, so no host interaction is needed between the two.

This example is meant to be used with the Packet RX Off-chip ACK example. For
every packet transmitted, the green LED is toggled. For every ACK received, the
red LED is toggled.

Two variants are provided:

| Example | PHY | Frequency | Packet header |
|---------|-----|-----------|---------------|
| rfPacketTxOffChipAck | SUN FSK mode 2b (Wi-SUN) | 920.6 MHz | 4 bytes (TRX_PayloadHeader_SunFSK) |
| rfPacketTxOffChipAckGenFSK | GenFSK 50 kbps | 868 MHz | 1 byte (length) |

Peripherals Exercised
---------------------
* `CONFIG_GPIO_GLED` - Toggled when a packet is transmitted over the RF interface
* `CONFIG_GPIO_RLED` - Toggled when an ACK is received over the RF interface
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
| CC1402P | Yes |

PHY used: SUN FSK mode 2b, Wi-SUN (`rcl_settings_wisun`). The GenFSK variant uses 2-GFSK 50 kbps (`rcl_settings_2gfsk50kbps`).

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
| `rcl_settings_wisun_hash.h` | `rcl_settings_sun_fsk_hash.h` |
| `rcl_settings_2gfsk50kbps_hash.h` | `rcl_settings_2gfsk50kbps_hash.h` |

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
Run the example. On another board, run the matching Packet RX Off-chip ACK
example (rfPacketRxOffChipAck with rfPacketTxOffChipAck, or
rfPacketRxOffChipAckGenFSK with rfPacketTxOffChipAckGenFSK).

CONFIG_GPIO_GLED is toggled for every packet transmitted. CONFIG_GPIO_RLED is
toggled for every ACK received. With the RX board running, both LEDs toggle
together. If the RX board is not running, only the green LED toggles.

The payload length of each transmission is held in the global variable
txPayloadLength (default 20 bytes). It is re-read before every transmission, so
it can be changed at runtime, for example from a debugger. Values above
TX_MAX_PAYLOAD_LENGTH are clamped to it: 2043 bytes for the SUN FSK variant, 
and 255 bytes for the GenFSK variant, the largest value its 1 byte length header can hold.

Application Design Details
--------------------------
This example consists of a single task. When the task is executed it:

1. Resets the TRX, opens the TRX Host RF Driver with TRX_Host_open and stores
   the device configuration (RF mode, DIO and clock settings)
2. Erases the TRX NV memory and stores the front end and PHY configurations
3. Configures two commands on the TRX using TRX_Host_storeCmds:
    * A TX command in slot 0 that starts immediately and, on a successful
      transmission, branches to the ACK RX command (enable_on_true/slot_on_true)
    * An ACK RX command in slot 1 with trigger set to
      Command_Trigger_Time_Relative_Previous_End and trigger_param 0, so it
      starts as soon as the TX command ends. It searches for a sync word for up
      to ACK_RX_SYNC_TIMEOUT_US (4 ms)
4. Registers the ACK RX buffer with TRX_Host_registerRxStream
5. Repeats the following loop:
    1. Builds the packet: PHY header, a 2 byte incrementing sequence number,
       then random payload bytes
    2. Stores the packet on the TRX with TRX_Host_storeStream. Only the header
       plus txPayloadLength bytes are stored, not the whole buffer
    3. Submits the TX command with TRX_Host_submitCmd, waits for the stream
       store to complete, and toggles the green LED
    4. Waits for the TX/ACK RX chain to complete. The red LED is toggled from
       the callback if an ACK was received
    5. Sleeps for 500 ms before the next transmission

The TX command is submitted before waiting for the stream store to complete.
The packet is stored with Stream_Retention_Flush_Streaming, so a packet longer
than two SPI blocks (236 bytes) is only partly stored up front. The TRX requests
the rest of the packet from the host once the TX is running, so waiting for
TRX_EventStreamStoreComplete before submitting would never return.

ACK Timeout
-----------
If no ACK sync word is detected within ACK_RX_SYNC_TIMEOUT_US, the ACK RX
command ends with TRX_CommandStatus_GracefulStopTimeout. The example treats
this as a normal "no ACK" outcome: the global ackReceived stays false and the
next packet is transmitted after the sleep. A typical application would use
ackReceived to decide whether to retransmit.

The listen window must cover the RX example's ACK turnaround time (the time
from the end of this transmission to the ACK arriving), which is set by the RX
example's chain_trig_param.

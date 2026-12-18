# rfPacketRxOffChipAck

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
The Packet RX Off-chip ACK example illustrates how to acknowledge received
packets with an acknowledgment (ACK) built by the host application, using the
TRX Host RF Driver. The ACK transmit command is chained to the receive command
on the TRX and starts at a fixed time after the reception ends. The host builds
the ACK payload from the received packet and stores it on the TRX in the time
between the end of the reception and the start of the ACK transmission.

This example is meant to be used with the Packet TX Off-chip ACK example. For
every packet received, the red LED is toggled.

Two variants are provided:

| Example | PHY | Frequency | ACK starts after RX end |
|---------|-----|-----------|-------------------------|
| rfPacketRxOffChipAck | SUN FSK mode 2b (Wi-SUN) | 920.6 MHz | 850 us |
| rfPacketRxOffChipAckGenFSK | GenFSK 50 kbps | 868 MHz | 550 us |

Peripherals Exercised
---------------------
* `CONFIG_GPIO_RLED` - Toggled when a packet is received over the RF interface
* `CONFIG_GPIO_SFD` - Configured as an output on boosterpack pin 25. Not driven by the example code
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
Run the example. On another board, run the matching Packet TX Off-chip ACK
example (rfPacketTxOffChipAck with rfPacketRxOffChipAck, or
rfPacketTxOffChipAckGenFSK with rfPacketRxOffChipAckGenFSK).

CONFIG_GPIO_RLED is toggled on this board for every packet received. The TX
board toggles its red LED for every ACK it receives.

Application Design Details
--------------------------
This example consists of a single task. When the task is executed it:

1. Resets the TRX, opens the TRX Host RF Driver with TRX_Host_open and stores
   the device configuration (RF mode, DIO and clock settings)
2. Erases the TRX NV memory and stores the front end and PHY configurations
3. Configures two commands on the TRX using TRX_Host_storeCmds:
    * An RX command in slot 0 that starts immediately and, on a successful
      reception, branches to the ACK TX command (enable_on_true/slot_on_true)
    * An ACK TX command in slot 1 with chain_trigger set to
      Command_Trigger_Time_Relative_Previous_End, so it starts a fixed time
      after the RX command ends (chain_trig_param)
4. Registers the RX buffer with TRX_Host_registerRxStream
5. Repeats the following loop:
    1. Submits the RX command with TRX_Host_submitCmd
    2. Waits for a packet to be received
    3. Builds the ACK packet in buildAckPacket(). The ACK echoes the first 20
       payload bytes of the received packet. A busy wait of
       ACK_PROCESSING_DELAY_US (200 us) at the start of buildAckPacket()
       emulates the time a real application needs to process the packet
    4. Stores the ACK packet on the TRX with TRX_Host_storeStream
    5. Waits for the RX/ACK TX chain to complete
    6. If the ACK was stored too late (see [Timing](#timing)), flushes the ACK
       stream with TRX_Host_flushStream

Timing
------
The ACK transmission starts chain_trig_param microseconds after the RX command
ends, regardless of what the host is doing. Everything the host does between
the end of the reception and the start of the ACK must fit in that window:

* The received packet being delivered from the TRX to the host over SPI
* The application processing (ACK_PROCESSING_DELAY_US)
* The ACK stream store being delivered from the host to the TRX over SPI

If the ACK stream is not on the TRX in time, the ACK TX command ends with
TRX_CommandStatus_Error_MissingTxBuffer and no ACK is sent for that packet. The
example does not halt: rxCallback flags the missed ACK, the main loop flushes
the late ACK stream with TRX_Host_flushStream so it is not sent as the reply to
the next packet, and then submits the next RX command. The transmitter sees a
missing ACK and can retransmit. When increasing
ACK_PROCESSING_DELAY_US or the ACK length, increase chain_trig_param
accordingly. The TX example's ACK listen window (ACK_RX_SYNC_TIMEOUT_US) must
cover the resulting turnaround time.

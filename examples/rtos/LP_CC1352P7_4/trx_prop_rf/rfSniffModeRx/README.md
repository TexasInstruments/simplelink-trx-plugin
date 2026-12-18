# rfSniffModeRx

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
The Sniff Mode RX example illustrates how to implement a
"sniffing" receiver using the TRX Host RF Driver. Instead of remaining in RX
continuously, the receiver listens for a short window using an RX search
strategy (energy + preamble before sync), and re-arms itself after a fixed
delay whether or not anything was heard. This forms a periodic wake/sleep duty
cycle that saves power while still catching over-the-air packets. This example
is meant to be used with the Sniff Mode TX example. For every packet sniffed,
the red LED is toggled.

Note: The RSSI treshold for determining if a channel is busy is PHY dependent. For the default
example, the treshold is -95dBm.

GenFSK Variant
--------------
The GenFSK variant of this example (rfSniffModeRxGenFSK.c) behaves the same way
but uses the 2-GFSK 50 kbps PHY (rcl_settings_2gfsk50kbps) with RF mode
TRX_RfMode_PropFSK, receiving at 868 MHz with a 1 byte length header. Use it
with the Sniff Mode TX GenFSK example.

Extended Radio Commands
-----------------------
The GenFSK variant can sniff using either the regular Receive command or the
extended Receive command (TRX_RadioCommand_ExtReceive). Set
`USE_EXTENDED_COMMANDS` to 1 at the top of rfSniffModeRxGenFSK.c to select the
extended command. When using the extended commands:
* Frequency is specified in Hz (the regular command uses kHz). The example
  receives on the same RF frequency in both modes.
* fixed_length and rssi_threshold fields are available.
* On PHYs supporting only variable length, fixed_length is used as the maximum
  length filter on RX. The example sets it to `RX_PAYLOAD_LENGTH`.
* rssi_threshold sets the energy level that wakes the receiver when using an
  energy-based search strategy. Set `SNIFF_RSSI_THRESHOLD` to a dBm value to
  override the PHY default (`TRX_ExtReceiveRssiThreshold_UsePHY`).

Peripherals Exercised
---------------------
* `CONFIG_PIN_RLED` - Toggled when data is sniffed over the RF interface
* `TRX_HOST_SPI_CONTROLLER` - SPI interface between Host device and TRX. Controlled by the TRX Host RF Driver's hardware abstraction (HAL) layer
* `CONFIG_GPTIMER_0` - Timer used in TRX RF Host driver operation. Controlled by the TRX Host RF Driver's hardware abstraction (HAL) layer
* `TRX_HOST_SPI_INT` - IO from TRX to Host indicating SPI message from TRX --> Host. Controlled by the TRX Host RF Driver's hardware abstraction (HAL) layer
* `TRX_HOST_SPI_CS` - SPI Chip Select IO. Controlled by the TRX Host RF Driver's hardware abstraction (HAL) layer
* `TRX_RESET` - IO used to reset the TRX from the Host. Controlled by the TRX Host RF Driver's hardware abstraction (HAL) layer

Resources & Jumper Settings
---------------------------
> If you're using an IDE (such as CCS or IAR), please refer to Board.html in your project
directory for resources used and board-specific jumper settings. Otherwise, you can find
Board.html in the directory <SDK_INSTALL_DIR>/source/ti/boards/<BOARD>.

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
3. The DIO setup in `TRX_DeviceConfigData` (`DIO2_HIGH_PA`, `DIO3_LOW_PA_AND_LNA`) matches the
   BP-CC140XP-X-FE front end. Check it against the BP-CC140XP-89-DF documentation.

Example Usage
-------------
Run the example. On another board, run the Sniff Mode TX example.
CONFIG_PIN_RLED is toggled when a packet with CRC OK is sniffed.

The sniff duty cycle is controlled by three defines in `rfSniffModeRx.c`:
* `MAX_SNIFF_LISTEN_US` - the maximum duration of the listen window before timing out. In the example, if the receivers receives rssi above its treshold, it looks for the preamble and if it receives preamble, then it looks for sync.    
* `SNIFF_REARM_US` - the sleep delay after each attempt before re-arming. A bigger sniff rearm period, longer the TRX stays in standby.
* `SNIFF_SEARCH_STRATEGY` - the RX search strategy used to wake the receiver
  (energy + preamble + sync by default; see `TRX_RxSearchStrategy` for others)

Application Design Details
--------------------------
This examples consists of a single task. When the task is executed it:

1. Initializes and gets access to the radio via the TRX Host RF Driver's TRX_Host_open API
2. Explicitly configures an RX ("sniff") command that chains to its own slot, including
    * Frequency
    * PHY and Modem
    * Trigger Type and self-chaining (slot_on_true / slot_on_false pointing at its own slot)
    * Re-arm timing (Command_Trigger_Time_Relative_Previous_End)
    * Search strategy and discardStatusOnTimeout
    * Payload Buffer
3. Sends the sniff command to the TRX using the TRX_Host_storeCmds API and submits it to start sniffing
4. Receives a callback from the TRX RF Host driver when a packet is sniffed and toggles CONFIG_PIN_RLED
5. The command chains to itself indefinitely; sniffing can be stopped gracefully with
   TRX_Host_stopCmd(handle, SNIFF_CMD_SLOT, TRX_Command_StopType_Graceful)

The main parameter to tweak when trading off for power consumption and latency is the SNIFF_REARM_US. 
Set this period on this example, to achieve the average power consumption needed. A bigger value, allows the TRX to be
in standby for longer and thus reduces the power consumption. 
Please note, if you are using the rfSniffModeTx example to evaluate this example, then you need to increase the PREAMBLE_PERIOD_US
accordingly to match the SNIFF_REARM_US period. The PREAMBLE_PERIOD_US is set to be 4ms more than the SNIFF_REARM_US period.

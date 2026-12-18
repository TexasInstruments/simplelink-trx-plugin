/******************************************************************************
 Group: CMCU LPRF
 Target Device: cc13xx_cc26xx

 ******************************************************************************
 
 Copyright (c) 2024-2026, Texas Instruments Incorporated
 All rights reserved.

 Redistribution and use in source and binary forms, with or without
 modification, are permitted provided that the following conditions
 are met:

 *  Redistributions of source code must retain the above copyright
    notice, this list of conditions and the following disclaimer.

 *  Redistributions in binary form must reproduce the above copyright
    notice, this list of conditions and the following disclaimer in the
    documentation and/or other materials provided with the distribution.

 *  Neither the name of Texas Instruments Incorporated nor the names of
    its contributors may be used to endorse or promote products derived
    from this software without specific prior written permission.

 THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

 ******************************************************************************
 
 
 *****************************************************************************/

/***** Includes *****/
/* Standard C Libraries */
#include <stdint.h>
#include <stddef.h>
#include <string.h>
/* TI Drivers */
#include <ti/drivers/GPIO.h>
#include <ti/drivers/dpl/SemaphoreP.h>
#include <ti/drivers/Power.h>
#include <ti/drivers/power/PowerCC26XX.h>

/* Board Header files */
#include "ti_drivers_config.h"

/* TRX RF Header files */
#include <ti/trx/TRX.h>
#include <ti/trx/host/trx_host.h>
#include <ti/trx/host/hal/platform.h>

// LRF register configurations
#include "rfconfig/BP_CC140XP_X_FE/rcl_settings_2gfsk50kbps_hash.h"

/***** Defines *****/

/* Set to 1 to use the extended radio command (TRX_RadioCommand_ExtReceive)
 * instead of the regular TRX_RadioCommand_Receive. The extended command takes
 * frequency in Hz (vs kHz) and adds fixed_length and rssi_threshold fields. 
 */
#define USE_EXTENDED_COMMANDS (0)

/* The data received will contain both timestamp (4B) and RSSI (1B) information. */
#define RSSI_SIZE_BYTES         (1U)
#define TIMESTAMP_SIZE_BYTES    (4U)

/* Maximum payload in a receive operation */
#if USE_EXTENDED_COMMANDS
#define RX_PAYLOAD_LENGTH   (100U)
#else
/* Standard RX command does not filter on length, so we need to have enough size for any 
 * packet the packet format allows to avoid buffer overflow */
#define RX_PAYLOAD_LENGTH   (255U)
#endif

/* For Out of Box GenFSK PHY, 1 byte header is used to hold length information */
#define RX_PACKET_HEADER_LENGTH (1U)

/* Total size of data that can be received including HEADER + PAYLOAD + RSSI + TIMESTAMP */
#define RX_PACKET_LENGTH    (RX_PACKET_HEADER_LENGTH + RX_PAYLOAD_LENGTH + RSSI_SIZE_BYTES + TIMESTAMP_SIZE_BYTES)

/* Receive frequency. Regular commands use kHz; extended commands use Hz. */
#define RF_FREQUENCY_KHZ (868000U)
#define RF_FREQUENCY_HZ  (RF_FREQUENCY_KHZ * 1000U)

/* Slot for the RX cmd. Can be anything in the range 0, TRX_MAX_NUM_COMMANDS excluding TRX_MAX_NUM_COMMANDS */
#define RX_CMD_SLOT      (0U)

/* ID of the packet data payload on the TRX. Can be anything in the range 0, TRX_MAX_STREAMS inclusive */
#define RX_STREAM_ID     (0U)

/* ID of the PHY configuration on the TRX. Can be anything in the range 1, TRX_MAX_CONFIGURATIONS inclusive */
#define RF_CONFIG_ID     (1U)

/* Size of the PHY configuration structure (found in rcl_settings_2gfsk50kbps.h) */
#define RF_CONFIG_SIZE (LRF_mainRegConfig_2gfsk50kbps_byteCount)

/* Pointer to the PHY configuration structure (found in rcl_settings_2gfsk50kbps.h) */
#define RF_CONFIG_PTR  ((uint8_t *)LRF_mainRegConfig_2gfsk50kbps)

/* Size of the Frontend Configuration structure (found in rcl_settings_2gfsk50kbps.h) */
#define FE_CONFIG_SIZE (LRF_frontendRegConfig_2gfsk50kbps_byteCount)

/* Pointer to Frontend Configuration structure (found in rcl_settings_2gfsk50kbps.h) */
#define FE_CONFIG_PTR  ((uint8_t *)LRF_frontendRegConfig_2gfsk50kbps)
/***** Prototypes *****/

static void generalCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                            TRX_Request *request, uint64_t events, uintptr_t arg);

static void configCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                           TRX_Request *request, uint64_t events, uintptr_t arg);

static void rxCallback(TRX_Host_Handle handle, uintptr_t pCmdStoreOrData,
                             TRX_Request *request, uint64_t events, uintptr_t arg);

static void storeDeviceConfigCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                           TRX_Request *request, uint64_t events, uintptr_t arg);

/***** Variable declarations *****/

/* Semaphore signaling configurations were submitted to the TRX */
SemaphoreP_Handle configSem;

/* Semaphore signaling device configuration store was completed on the TRX */
SemaphoreP_Handle deviceConfigStoreCompleteSem;

/* Semaphore signaling a completed command store on the TRX */
SemaphoreP_Handle cmdStoreCompleteSem;

/* Semaphore signaling the RX command ended with an RX error (e.g. CRC error) and must be resubmitted */
SemaphoreP_Handle rxRestartSem;


/* Handle to the RF driver object */
TRX_Host_Handle trxHostHandle;

/* Global Receive command */
TRX_Request_CommandStore cmdRx;

/* Receive buffer */
uint8_t rxBuffer[RX_PACKET_LENGTH] = {0};

/* RX packet counter */
uint32_t cntRxPackets = 0;

/******* Callbacks *******/

/**
 * @brief General callback for handling asynchronous TRX events
 *
 * This callback is registered during TRX_Host_open() and is invoked for general/error
 * events that don't map to a specific user-initiated command.
 *
 * @note The infinite loops below are placeholders for error recovery logic.
 *       The error handling recommendations are provided in the comments.
 */
static void generalCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                            TRX_Request *request, uint64_t events, uintptr_t arg)
{
    /*
     * Non-volatile memory on the TRX is corrupted.
     * Recovery: Erase NV (TRX_Host_eraseNv()) and reconfigure the TRX from scratch.
     */
    if(events & TRX_EventNvCorrupt)
    {
        while(1);
    }

    /*
     * This is a critical error indicating the SPI link is broken.
     * Recovery: Close the driver (TRX_Host_close), reset the TRX hardware (by toggling its reset pin),
     * then re-open the driver (TRX_Host_open) and reconfigure the TRX from scratch.
     */
    if(events & TRX_EventTransportError)
    {
        while(1);
    }
}

/**
 * @brief Callback for handling all TRX configuration steps before reception
 *
 * This callback is registered when submitting configuration commands to the TRX.
 * It is re-used for NV erase (TRX_Host_eraseNv), configuration store (TRX_Host_storeConfig)
 * and configuration persist (TRX_Host_persistConfig)
 *
 * @note The infinite loops below are placeholders for error recovery logic.
 *       The error handling recommendations are provided in the comments.
 */
static void configCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                           TRX_Request *request, uint64_t events, uintptr_t arg)
{
    /* Handle status error event - occurs when configuration operation fails */
    if(TRX_EventLastStatusError & events)
    {
        /* An error occurred during configuration store/erase/persist operation.
         * This should not happen in normal operation. Some possible causes are listed below.
         */
        TRX_Request_LastStatus *pLastStatus = (TRX_Request_LastStatus *)request;

        if (pLastStatus->status == TRX_STATUS_INVALID_PARAM)
        {
            /* Recovery:
             * For store, check that the configuration data is valid.
             * For persist, make sure the configuration is stored before persisting.
             */
            while(1);
        }
        else if (pLastStatus->status == TRX_STATUS_INVALID_STATE)
        {
            /* There was no available slot to store/persist the configuration.
             * Recovery:
             * For store, you can persist existing configurations to free up space.
             * For persist, you can erase NV to free up space.
             */
            while(1);
        }
    }

    if(TRX_EventNvEraseComplete & events)
    {
        /* From calling TRX_Host_eraseNv */
        SemaphoreP_post(configSem);
    }

    if(TRX_EventConfigStoreComplete & events)
    {
        /* From calling TRX_Host_storeConfig */
        SemaphoreP_post(configSem);
    }

    if(TRX_EventConfigPersistComplete & events)
    {
        /* From calling TRX_Host_persistConfig */
        SemaphoreP_post(configSem);
    }
}

/**
 * @brief Callback for handling various events generated due to the RX command
 *
 * This callback is registered when storing the command (TRX_Host_storeCmds) or when registering the RX stream.
 *
 * @note The infinite loops below are placeholders for error recovery logic.
 *       The error handling recommendations are provided in the comments.
 */
static void rxCallback(TRX_Host_Handle handle, uintptr_t pCmdStoreOrData,
                             TRX_Request *request, uint64_t events, uintptr_t arg)
{
    /* Handle status error event - occurs when an operation fails */
    if(TRX_EventLastStatusError & events)
    {
        /* An error occurred during command or stream operation. */
        TRX_Request_LastStatus *pLastStatus = (TRX_Request_LastStatus *)request;

        if (pLastStatus->status == TRX_STATUS_INVALID_PARAM)
        {
           /* Causes for the error:
            *   Invalid slot provided. The slot might be out of range.
            *   Invalid RX parameters.
            * Recovery: Check the slot and command parameters being used are valid.
            */
            while(1);
        }
        else if (pLastStatus->status == TRX_STATUS_INVALID_STATE)
        {
            /* Causes for the error:
             * Another command is running in the slot.
             * Recovery: Stop the running command or use another slot.
             */
            while(1);
        }
    }

    /* Handle command status event - occurs when RX command finishes */
    if(TRX_EventCmdStatus & events)
    {
        TRX_Request_CommandStatus *pCmdStatusRequest = (TRX_Request_CommandStatus *)request;
        TRX_CommandStatus cmdStatus = pCmdStatusRequest->status;

        /* RxErr means the received packet failed e.g. the CRC check. This is expected
         * (bit errors, collisions, stray packets from other systems) and must not halt RX.
         * If no further command is chained, the RX command has ended: wake up the main
         * thread so it can submit RX again. */
        if(TRX_CommandStatus_RxErr == cmdStatus)
        {
            if(TRX_EventFinalCmdStatus & events)
            {
                SemaphoreP_post(rxRestartSem);
            }
        }
        else if(TRX_CommandStatus_Finished != cmdStatus)
        {
            /* RX command exited unexpectedly. Possible reasons:
             * - TRX_CommandStatus_GracefulStopTimeout: RX timeout occurred
             * - TRX_CommandStatus_GracefulStopApi: Stopped via API call
             * - TRX_CommandStatus_HardStopApi: Hard stopped via API
             * - TRX_CommandStatus_Error_RxBufferCorruption: Buffer corruption
             * - TRX_CommandStatus_Error_RxFifo: FIFO error
             *
             * In a typical application, you would handle these errors appropriately,
             * such as restarting the RX operation or logging the error.
             */
            while(1);
        }
    }

    /* Handle command store complete event - occurs when command is stored on TRX (TRX_Host_storeCmds)*/
    if(TRX_EventCmdStoreComplete & events)
    {
        /* Signal that storing the command is complete */
        SemaphoreP_post(cmdStoreCompleteSem);
    }

    /* Handle buffer overflow event - occurs when received data exceeds buffer size */
    if(TRX_EventStreamStoreOverflow & events)
    {
        /* RX buffer wasn't big enough to hold the received packet.
         * This should not happen in normal operation.
         *
         * To fix: Increase RX_PACKET_LENGTH to accommodate larger packets.
         * In a typical application, you would log this error and potentially
         * discard the packet or resize the buffer dynamically.
         */
        while(1);
    }

    /* Handle data received event - occurs when a packet is successfully received */
    if(TRX_EventFinalStreamStoreReceived & events)
    {
        /* Packet data structure for GenFSK:
         * +----------+---------+----------+----------------+
         * | hdr (1B) | payload | rssi(1B) | timestamp (4B) |
         * +----------+---------+----------+----------------+
         */
        if((uintptr_t)NULL != pCmdStoreOrData)
        {
            /* Parse the received packet to extract header, payload, RSSI, and timestamp.
             * The packet data is located at pCmdStoreOrData:
             * - Header: First 1 byte (contains payload length)
             * - Payload: Next N bytes (length specified in header)
             * - RSSI: 1 byte after payload (signed int8_t value in dBm)
             * - Timestamp: 4 bytes after RSSI (uint32_t value)
             *
             * Example of how to access the data:
             *   uint8_t *header = (uint8_t *)pCmdStoreOrData;
             *   uint8_t payload_len = header[0];
             *   uint8_t *payload = header + 1;
             *   int8_t *rssi = (int8_t *)(payload + payload_len);
             *   uint32_t *timestamp = (uint32_t *)(rssi + RSSI_SIZE_BYTES);
             */

            /* Toggle LED to indicate packet received */
            GPIO_toggle(CONFIG_GPIO_RLED);
            cntRxPackets++;
        }
    }
}

/**
 * @brief Callback for handling device configuration (TRX_Host_storeDeviceConfig) completion on the TRX.
 *        For GenFSK, the RF mode is set to TRX_RfMode_PropFSK
 *
 * This callback is registered when submitting a TRX_Request_DeviceConfigStore request to the TRX using TRX_Host_storeDeviceConfig.
 *
 * @note The infinite loops below are placeholders for error recovery logic.
 *       The error handling recommendations are provided in the comments.
 */
static void storeDeviceConfigCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                           TRX_Request *request, uint64_t events, uintptr_t arg)
{
    /* Handle status error event - occurs when the device configuration store fails */
    if(TRX_EventLastStatusError & events)
    {
        /* An error occurred when storing the device configuration. */
        TRX_Request_LastStatus *pLastStatus = (TRX_Request_LastStatus *)request;

        if (pLastStatus->status == TRX_STATUS_INVALID_PARAM)
        {
            /* Invalid device configuration parameter was provided.
             * Recovery: Check the TRX_DeviceConfigData fields (DIO, clock, power mode, RF mode).
             */
            while(1);
        }
        else if (pLastStatus->status == TRX_STATUS_INVALID_STATE)
        {
            /* TRX is not ready for a configuration change - radio command is running.
             * Recovery: Stop the running command, then retry the device configuration store.
             */
            while(1);
        }
    }

    if(TRX_EventDeviceConfigStoreComplete & events)
    {
        SemaphoreP_post(deviceConfigStoreCompleteSem);
    }
    if(TRX_EventDeviceConfigPersistComplete & events)
    {
        SemaphoreP_post(deviceConfigStoreCompleteSem);
    }
}

/***** Function definitions *****/

void *mainThread(void *arg0)
{
    /* Configure the LED pin and turn it off */
    GPIO_setConfig(CONFIG_GPIO_RLED, GPIO_CFG_OUT_STD | GPIO_CFG_OUT_LOW);
    GPIO_write(CONFIG_GPIO_RLED, CONFIG_GPIO_LED_OFF);

    /* Initialize the configuration semaphore */
    SemaphoreP_Params semParamsConfig;
    SemaphoreP_Params_init(&semParamsConfig);
    configSem = SemaphoreP_create(0, &semParamsConfig);

    /* Initialize the command store complete semaphore */
    SemaphoreP_Params semParamsCmdStoreComplete;
    SemaphoreP_Params_init(&semParamsCmdStoreComplete);
    cmdStoreCompleteSem = SemaphoreP_create(0, &semParamsCmdStoreComplete);

    /* Initialize the RX restart semaphore */
    SemaphoreP_Params semParamsRxRestart;
    SemaphoreP_Params_init(&semParamsRxRestart);
    rxRestartSem = SemaphoreP_create(0, &semParamsRxRestart);

    /* Initialize the device configuration store complete semaphore */
    SemaphoreP_Params semParamsDeviceConfigStoreComplete;
    SemaphoreP_Params_init(&semParamsDeviceConfigStoreComplete);
    deviceConfigStoreCompleteSem = SemaphoreP_create(0, &semParamsDeviceConfigStoreComplete);

    /* Init the RF driver */
    TRX_Host_Params params = {
        .bitRate = PLATFORM_DEFAULT_SPI_BITRATE,
        .generalCb = generalCallback,
        .arg = (uintptr_t)NULL
    };

    trxHostHandle = TRX_Host_open(&params);

    TRX_Host_Status status;

    TRX_DeviceConfigData deviceConfig = {
        .dioConfig = {
            .dio0 = DIO0_UNCHANGED,
            .dio2 = DIO2_HIGH_PA,        // Must not be changed when using the BP_CC140XP_X_FE boosterpack
            .dio3 = DIO3_LOW_PA_AND_LNA, // Must not be changed when using the BP_CC140XP_X_FE boosterpack
            .dio4 = DIO4_UNCHANGED,
            .dio5 = DIO5_UNCHANGED,
            .dio6 = DIO6_UNCHANGED,
            .dio7 = DIO7_UNCHANGED,
        },
        .clockConfig = TRX_ClockConfig_XOSC,
        .voltageConfig = TRX_VoltageConfig_DCDC,
        .reserved = 0U,
        .powerMode = {
            .dwellTimeUs = 0U,
            .powerPolicy = TRX_PowerPolicy_StandbyDisallow,
            .flashPolicy = TRX_FlashPolicy_DisableInIdle,
            .reserved = 0U,
        },
        .rfMode = TRX_RfMode_PropFSK,
        .clockSettings = {
            .q1Cap = 0x23U,
            .q2Cap = 0x23U,
            .xtalIref = 5U,
            .tcxoType = TRX_TcxoType_ClippedSine,
            .tcxoWaitDelay = 125U,     // Units of 16 us
            .reserved = 0U,
        },
    };
    /* Calculate a hash over the device config and use in combination with the frontend config hash to see if the 
       either of those configs has changed. An alternative is to read the device config stored in the TRX, but the method of a 
       hash is presumably faster since it does not include SPI communication. */
    uint16_t deviceConfigHash = TRX_Host_computeCRC16((uint8_t *)&deviceConfig, sizeof(deviceConfig));

    /* Check if the config is present */
    uint32_t refFrontend;
    uint32_t refConfig;
    bool loadConfig = true;
    if (TRX_Host_getConfigReference(trxHostHandle, TRX_CONFIG_ID_FRONTEND, &refFrontend) == TRX_Host_Success &&
        TRX_Host_getConfigReference(trxHostHandle, RF_CONFIG_ID, &refConfig) == TRX_Host_Success)
    {
        if (refFrontend == (LRF_frontendRegConfig_2gfsk50kbps_HASH ^ deviceConfigHash) &&
            refConfig == LRF_mainRegConfig_2gfsk50kbps_HASH)
        {
            /* Correct config is already present in the right slots - no need to update NV memory */
            loadConfig = false;
        }
    }
    /* Load the config only if not present. This ensures minimal startup time and avoids doing unnecessary erase cycles on the NV memory */
    if (loadConfig)
    {
        status = TRX_Host_eraseNv(trxHostHandle, configCallback);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);

        /* Load the device configuration into the TRX */
        status = TRX_Host_storeDeviceConfig(trxHostHandle, &deviceConfig, storeDeviceConfigCallback);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(deviceConfigStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

        /* Persist the device config */
        status = TRX_Host_persistDeviceConfig(trxHostHandle, false, storeDeviceConfigCallback);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(deviceConfigStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

        /* Load the front end configuration */
        status = TRX_Host_storeConfig(trxHostHandle, 
                                      TRX_CONFIG_ID_FRONTEND, 
                                      FE_CONFIG_PTR, 
                                      FE_CONFIG_SIZE,
                                      (LRF_frontendRegConfig_2gfsk50kbps_HASH ^ deviceConfigHash), 
                                      true, 
                                      configCallback, 
                                      TRX_EventConfigStoreComplete | TRX_EventConfigPersistComplete);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);
        status = TRX_Host_persistConfig(trxHostHandle, TRX_CONFIG_ID_FRONTEND);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);

        /* Load the PHY configuration */
        status = TRX_Host_storeConfig(trxHostHandle,
                                      RF_CONFIG_ID,
                                      RF_CONFIG_PTR,
                                      RF_CONFIG_SIZE,
                                      LRF_mainRegConfig_2gfsk50kbps_HASH,
                                      false,
                                      configCallback,
                                      TRX_EventConfigStoreComplete|TRX_EventConfigPersistComplete);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);

        status = TRX_Host_persistConfig(trxHostHandle, RF_CONFIG_ID);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);
    }

#if USE_EXTENDED_COMMANDS
    /* Create an extended RX command
     * Extended Receive: frequency is in Hz and a fixed/max packet length is set. 
     */
    cmdRx.slot = RX_CMD_SLOT;
    cmdRx.enable_on_true = false;
    cmdRx.enable_on_false = false;
    cmdRx.enable_on_compare = false;
    cmdRx.trigger = Command_Trigger_Immediate;
    cmdRx.conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
    cmdRx.allow_delay = false;
    cmdRx.cmd_id = TRX_RadioCommand_ExtReceive;
    cmdRx.params.extRx.phy0.config_id = RF_CONFIG_ID;
    cmdRx.params.extRx.phy0.option_mask = TRX_PHY_FEATURE_WHITENING_DISABLED_2GFSK50KBPS;
    cmdRx.params.extRx.stream_id = RX_STREAM_ID;
    cmdRx.params.extRx.frequency = RF_FREQUENCY_HZ;
    cmdRx.params.extRx.modem = TRX_RadioCommand_Modem_FSK;
    cmdRx.params.extRx.enable_mdr = false;
    cmdRx.params.extRx.stream_early = true;
    cmdRx.params.extRx.timeout = 0U;
    cmdRx.params.extRx.repeat = true;
    cmdRx.params.extRx.search_strategy = TRX_Rx_SearchStrategy_Sync;
    cmdRx.params.extRx.fixed_length = RX_PAYLOAD_LENGTH; // max payload len (bytes, excl header/CRC)
    cmdRx.params.extRx.rssi_threshold = TRX_ExtReceiveRssiThreshold_UsePHY;
#else
    cmdRx.slot = RX_CMD_SLOT;
    cmdRx.cmd_id = TRX_RadioCommand_Receive;
    cmdRx.enable_on_true = false;
    cmdRx.enable_on_false = false;
    cmdRx.enable_on_compare = false;
    cmdRx.trigger = Command_Trigger_Immediate;
    cmdRx.conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
    cmdRx.allow_delay = false;
    cmdRx.params.rx.phy0.config_id = RF_CONFIG_ID;
    cmdRx.params.rx.phy0.option_mask = TRX_PHY_FEATURE_WHITENING_DISABLED_2GFSK50KBPS;
    cmdRx.params.rx.stream_id = RX_STREAM_ID;
    cmdRx.params.rx.frequency = RF_FREQUENCY_KHZ;
    cmdRx.params.rx.modem = TRX_RadioCommand_Modem_FSK;
    cmdRx.params.rx.enable_mdr = false;
    cmdRx.params.rx.stream_early = true;
    cmdRx.params.rx.timeout = 0U;
    cmdRx.params.rx.repeat = true;
    cmdRx.params.rx.search_strategy = TRX_Rx_SearchStrategy_Sync;
#endif

    /* Register the RX buffer for received data */
    status = TRX_Host_registerRxStream(trxHostHandle,
                                       RX_STREAM_ID,
                                       rxBuffer,
                                       sizeof(rxBuffer),
                                       rxCallback,
                                       TRX_EventFinalStreamStoreReceived);
    while(TRX_Host_Success != status);

    /* Store the RX command to the TRX */
    status = TRX_Host_storeCmds(trxHostHandle,
                                &cmdRx,
                                1U,
                                &cmdRx,
                                rxCallback,
                                TRX_EventCmdStatus|TRX_EventFinalCmdStatus|TRX_EventCmdStoreComplete|TRX_EventCmdSubmitComplete);
    while(TRX_Host_Success != status);
    SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

    /* RX will repeat forever */
    while (1)
    {
        /* Resubmit RX if it ended because of an RX error (e.g. CRC error) */
        SemaphoreP_pend(rxRestartSem, SemaphoreP_WAIT_FOREVER);
        status = TRX_Host_submitCmd(trxHostHandle, RX_CMD_SLOT);
        while(TRX_Host_Success != status);
    }
}
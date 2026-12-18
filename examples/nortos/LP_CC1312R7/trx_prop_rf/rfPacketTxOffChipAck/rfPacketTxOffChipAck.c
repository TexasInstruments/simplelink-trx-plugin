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

/*
 * OFF-CHIP ACK (TX side), SUN FSK mode 2b PHY
 */

/***** Includes *****/
/* Standard C Libraries */
#include <unistd.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

/* TI Drivers */
#include <ti/drivers/GPIO.h>
#include <ti/drivers/dpl/SemaphoreP.h>
#include <ti/drivers/Power.h>
#include <ti/drivers/power/PowerCC26XX.h>

/* Board Header files */
#include "ti_drivers_config.h"

/* TRX Host Header files */
#include <ti/trx/TRX.h>
#include <ti/trx/host/trx_host.h>
#include <ti/trx/host/hal/platform.h>

// LRF register configurations
#include "rfconfig/BP_CC140XP_X_FE/rcl_settings_wisun_hash.h"

/***** Defines *****/

/* Default payload length used when the host does not override it at runtime. */
#define TX_DEFAULT_PAYLOAD_LENGTH (20U)

/* Maximum payload length the transmit buffer can hold. The runtime payload
 * length (txPayloadLength) is clamped to this.
 * Must be <= the RX example's RX_PAYLOAD_LENGTH so the receiver can hold the
 * largest packet we transmit. */
#define TX_MAX_PAYLOAD_LENGTH (2043U)

/* SUN FSK uses a 4 byte header (TRX_PayloadHeader_SunFSK) to carry the length
 * and PHY header fields */
#define PACKET_HEADER_LENGTH (sizeof(TRX_PayloadHeader))

/* Total transmit buffer size : header followed by up to TX_MAX_PAYLOAD_LENGTH payload bytes. */
#define TX_PACKET_BUFFER_LENGTH (PACKET_HEADER_LENGTH + TX_MAX_PAYLOAD_LENGTH)

/* The ack data received will contain both timestamp (4B) and RSSI (1B) information. */
#define RSSI_SIZE_BYTES         (1U)
#define TIMESTAMP_SIZE_BYTES    (4U)

/* Maximum ack payload in a receive operation */
#define ACK_PAYLOAD_LENGTH   (100U)

/* For SUN FSK, the 4 byte TRX_PayloadHeader holds the length information */
#define ACK_PACKET_HEADER_LENGTH (PACKET_HEADER_LENGTH)

/* Total size of ack data that can be received including HEADER + PAYLOAD + RSSI + TIMESTAMP */
#define ACK_PACKET_LENGTH    (ACK_PACKET_HEADER_LENGTH + ACK_PAYLOAD_LENGTH + RSSI_SIZE_BYTES + TIMESTAMP_SIZE_BYTES)

/* Transmit and ACK receive frequency in kHz */
#define RF_FREQUENCY_KHZ (920600U)

/* Time to sleep between transmissions, in microseconds (500 ms). */
#define TX_INTERVAL_US      (500000U)

/* Sync-search window for the chained ack RX, in microseconds (~4 ms).
 * If no sync is detected within this window, the RX ends with
 * TRX_CommandStatus_GracefulStopTimeout ("no ack"). */
#define ACK_RX_SYNC_TIMEOUT_US  (4000U)

/* Slot for the TX cmd. Can be anything in the range 0, TRX_MAX_NUM_COMMANDS excluding TRX_MAX_NUM_COMMANDS */
#define TX_CMD_SLOT      (0U)

/* OFF-CHIP ACK: slot reserved for the chained ack RX command. Must differ from TX_CMD_SLOT. */
#define ACK_RX_CMD_SLOT  (1U)

/* ID of the transmit packet data payload on the TRX. Can be anything in the range 0, TRX_MAX_STREAMS inclusive */
#define TX_STREAM_ID     (0U)

/* ID of the received ack data payload on the TRX. Can be anything in the range 0, TRX_MAX_STREAMS inclusive */
#define ACK_RX_STREAM_ID (1U)

/* ID of the PHY configuration on the TRX. Can be anything in the range 1, TRX_MAX_CONFIGURATIONS inclusive */
#define RF_CONFIG_ID     (1U)

/* Size of the PHY configuration structure (found in rcl_settings_wisun.h) */
#define RF_CONFIG_SIZE (LRF_mainRegConfig_byteCount)

/* Pointer to the PHY configuration structure (found in rcl_settings_wisun.h) */
#define RF_CONFIG_PTR  ((uint8_t *)LRF_mainRegConfig)

/* Size of Frontend Configuration structure (found in rcl_settings_wisun.h) */
#define FE_CONFIG_SIZE (LRF_frontendRegConfig_byteCount)

/* Pointer to Frontend Configuration structure (found in rcl_settings_wisun.h) */
#define FE_CONFIG_PTR  ((uint8_t *)LRF_frontendRegConfig)

/***** Prototypes *****/
static void generalCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                            TRX_Request *request, uint64_t events, uintptr_t arg);

static void configCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                           TRX_Request *request, uint64_t events, uintptr_t arg);

static void txRxCallback(TRX_Host_Handle handle, uintptr_t pCmdStoreOrData,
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

/* Semaphore signaling a completed stream store on the TRX */
SemaphoreP_Handle streamStoreCompleteSem;

/* Semaphore signaling the TX->RX command chain has finished on the TRX */
SemaphoreP_Handle cmdChainCompleteSem;

/* Handle to the RF driver object */
TRX_Host_Handle trxHostHandle;

/* Global Transmit command */
TRX_Request_CommandStore cmdTx;

/* Global Receive (ack) command */
TRX_Request_CommandStore cmdRx;

/* Transmit packet buffer: SUN FSK uses a 4 byte header, aligned for the header struct.
 * Sized to the maximum payload; each transmission sends only the currently
 * selected length (txPayloadLength). */
uint8_t txPacket[TX_PACKET_BUFFER_LENGTH] __attribute__((aligned(4)));

/* Payload length used for each transmission. Defaults to TX_DEFAULT_PAYLOAD_LENGTH
 * but can be overwritten at runtime (e.g. a host test writing this symbol over the
 * debug probe) to transmit packets of different lengths. Read fresh each loop
 * iteration so an update takes effect on the next packet. */
volatile uint16_t txPayloadLength = TX_DEFAULT_PAYLOAD_LENGTH;

/* Receive buffer for the ack, aligned for the header struct */
uint8_t ackBuffer[ACK_PACKET_LENGTH] __attribute__((aligned(4))) = {0};

/* TX sequence number */
static uint16_t seqNumber;

/* Counter of transmitted packets */
uint32_t cntTxPackets = 0;

/* Counter of received acks */
uint32_t cntAckPackets = 0;

/* Set true in the callback when an ack is received; cleared before each TX */
volatile bool ackReceived = false;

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
 * @brief Callback for handling all TRX configuration steps before transmission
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
 * @brief Callback for handling device configuration (TRX_Host_storeDeviceConfig) completion on the TRX.
 *        For SUN FSK, the RF mode is set to TRX_RfMode_SUN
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

/**
 * @brief Callback for handling events generated by the chained TX and ack RX commands
 *
 * This callback is registered when storing the commands (TRX_Host_storeCmds), when
 * registering the ack RX stream, and when storing the TX stream.
 *
 * @note The infinite loops below are placeholders for error recovery logic.
 *       The error handling recommendations are provided in the comments.
 */
static void txRxCallback(TRX_Host_Handle handle, uintptr_t pCmdStoreOrData,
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
            *   Invalid TX/RX parameters (e.g. invalid Tx power setting).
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

    /* Handle command status event - occurs when the TX or the ack RX command finishes */
    if(TRX_EventCmdStatus & events)
    {
        TRX_Request_CommandStatus *pCmdStatusRequest = (TRX_Request_CommandStatus *)request;
        TRX_CommandStatus cmdStatus = pCmdStatusRequest->status;

        /* A graceful timeout on the ack RX simply means no ack arrived within the
         * ACK_RX_SYNC_TIMEOUT_US window, or an RxErr means there was a CRC error. 
         * These are normal outcomes, not an error. */
        if((TRX_CommandStatus_Finished != cmdStatus) &&
           (TRX_CommandStatus_GracefulStopTimeout != cmdStatus) &&
           (TRX_CommandStatus_RxErr != cmdStatus))
        {
            /* TX or ack RX command exited unexpectedly. Possible reasons:
             * - TRX_CommandStatus_GracefulStopApi: Stopped via API call
             * - TRX_CommandStatus_HardStopApi: Hard stopped via API
             * - TRX_CommandStatus_Error_RxFifo: FIFO error
             *
             * In a typical application, you would handle these errors appropriately,
             * such as retrying or logging the error.
             */
            while(1);
        }
    }

    /* Handle command store complete event - occurs when a command is stored on TRX (TRX_Host_storeCmds)*/
    if(TRX_EventCmdStoreComplete & events)
    {
        /* Signal that storing the command is complete */
        SemaphoreP_post(cmdStoreCompleteSem);
    }

    /* Handle buffer overflow event - occurs when received ack data exceeds buffer size */
    if(TRX_EventStreamStoreOverflow & events)
    {
        /* ack buffer wasn't big enough to hold the received packet.
         * This should not happen in normal operation.
         * To fix: Increase ACK_PACKET_LENGTH to accommodate larger packets, or reduce fixed_length
         * to reject packets that are too long.
         */
        while(1);
    }

    /* Handle stream store complete event - occurs when the TX packet data is stored on TRX (TRX_Host_storeStream) */
    if(TRX_EventStreamStoreComplete & events)
    {
        /* Signal that the stream (packet data) store is complete */
        SemaphoreP_post(streamStoreCompleteSem);
    }

    /* Handle ack received event - occurs when an ack packet is successfully received */
    if(TRX_EventFinalStreamStoreReceived & events)
    {
        /* Ack packet data structure for SUN FSK:
         * +----------+---------+----------+----------------+
         * | hdr (4B) | payload | rssi(1B) | timestamp (4B) |
         * +----------+---------+----------+----------------+
         */
        if((uintptr_t)NULL != pCmdStoreOrData)
        {
            /* Toggle LED to indicate ack received */
            GPIO_toggle(CONFIG_GPIO_RLED);
            cntAckPackets++;
            ackReceived = true;
        }
    }

    /* Handle end-of-chain event - occurs when the TX->RX chain finishes on the TRX */
    if(TRX_EventFinalCmdStatus & events)
    {
        SemaphoreP_post(cmdChainCompleteSem);
    }
}

/***** Function definitions *****/

void *mainThread(void *arg0)
{
    /* Configure the LED pins and turn them off.
     * GLED indicates a completed transmission, RLED indicates a received ack. */
    GPIO_setConfig(CONFIG_GPIO_GLED, GPIO_CFG_OUT_STD | GPIO_CFG_OUT_LOW);
    GPIO_write(CONFIG_GPIO_GLED, CONFIG_GPIO_LED_OFF);
    GPIO_setConfig(CONFIG_GPIO_RLED, GPIO_CFG_OUT_STD | GPIO_CFG_OUT_LOW);
    GPIO_write(CONFIG_GPIO_RLED, CONFIG_GPIO_LED_OFF);

    /* Initialize the configuration semaphore */
    SemaphoreP_Params semParamsConfig;
    SemaphoreP_Params_init(&semParamsConfig);
    configSem = SemaphoreP_create(0, &semParamsConfig);

    /* Initialize the device configuration store complete semaphore */
    SemaphoreP_Params semParamsDeviceConfigStoreComplete;
    SemaphoreP_Params_init(&semParamsDeviceConfigStoreComplete);
    deviceConfigStoreCompleteSem = SemaphoreP_create(0, &semParamsDeviceConfigStoreComplete);

    /* Initialize the command store complete semaphore */
    SemaphoreP_Params semParamsCmdStoreComplete;
    SemaphoreP_Params_init(&semParamsCmdStoreComplete);
    cmdStoreCompleteSem = SemaphoreP_create(0, &semParamsCmdStoreComplete);

    /* Initialize the stream store complete semaphore */
    SemaphoreP_Params semParamsStreamStoreComplete;
    SemaphoreP_Params_init(&semParamsStreamStoreComplete);
    streamStoreCompleteSem = SemaphoreP_create(0, &semParamsStreamStoreComplete);

    /* Initialize the command chain complete semaphore */
    SemaphoreP_Params semParamsCmdChainComplete;
    SemaphoreP_Params_init(&semParamsCmdChainComplete);
    cmdChainCompleteSem = SemaphoreP_create(0, &semParamsCmdChainComplete);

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
        .rfMode = TRX_RfMode_SUN,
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
        if (refFrontend == (LRF_frontendRegConfig_HASH ^ deviceConfigHash) &&
            refConfig == LRF_mainRegConfig_HASH)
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
                                      (LRF_frontendRegConfig_HASH ^ deviceConfigHash),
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
                                      LRF_mainRegConfig_HASH,
                                      false,
                                      configCallback,
                                      TRX_EventConfigStoreComplete | TRX_EventConfigPersistComplete);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);

        status = TRX_Host_persistConfig(trxHostHandle, RF_CONFIG_ID);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);
    }

    /* Build the TX command.
     * enable_on_true + slot_on_true chain the ack RX command right after the TX completes. */
    cmdTx.slot = TX_CMD_SLOT;
    cmdTx.cmd_id = TRX_RadioCommand_Transmit;
    cmdTx.enable_on_true = true;             // On successful TX, branch to the ack RX slot
    cmdTx.slot_on_true = ACK_RX_CMD_SLOT;
    cmdTx.enable_on_false = false;
    cmdTx.enable_on_compare = false;
    cmdTx.trigger = Command_Trigger_Immediate;
    cmdTx.conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
    cmdTx.allow_delay = false;
    cmdTx.params.tx.phy0.config_id = RF_CONFIG_ID;
    cmdTx.params.tx.phy0.option_mask = TRX_PHY_FEATURE_FSK_MODE_2B;
    cmdTx.params.tx.pa = TRX_TxPa_High; //see also TRX_TxPa in TRX.h
    cmdTx.params.tx.stream_id = TX_STREAM_ID;
    cmdTx.params.tx.frequency = RF_FREQUENCY_KHZ;
    cmdTx.params.tx.modem = TRX_RadioCommand_Modem_FSK;
    // cmdTx.params.tx.power.rawValue = TRX_MAX_POWER;
    cmdTx.params.tx.power.dBm = 21; // 21 dBm
    cmdTx.params.tx.power.fraction = 1; // +0.5 dBm. Total power = 21.5dBm

    /* Build the chained ack RX command.
     * trigger = Command_Trigger_Time_Relative_Previous_End with trigger_param = 0
     * starts the RX immediately after the TX command ends. The RX listens for a sync
     * word for up to ACK_RX_SYNC_TIMEOUT_US, then stops (TRX_CommandStatus_GracefulStopTimeout). */
    cmdRx.slot = ACK_RX_CMD_SLOT;
    cmdRx.cmd_id = TRX_RadioCommand_ExtReceive;
    cmdRx.enable_on_true = false;
    cmdRx.enable_on_false = false;
    cmdRx.enable_on_compare = false;
    cmdRx.trigger = Command_Trigger_Time_Relative_Previous_End;
    cmdRx.trigger_param = 0U;                // Start right at the end of the TX command
    cmdRx.conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
    cmdRx.allow_delay = false;
    cmdRx.params.extRx.phy0.config_id = RF_CONFIG_ID;
    cmdRx.params.extRx.phy0.option_mask = TRX_PHY_FEATURE_FSK_MODE_2B;
    cmdRx.params.extRx.stream_id = ACK_RX_STREAM_ID;
    cmdRx.params.extRx.frequency = RF_FREQUENCY_KHZ * 1000U; /* Frequency in Hz */
    cmdRx.params.extRx.modem = TRX_RadioCommand_Modem_FSK;
    cmdRx.params.extRx.enable_mdr = false;
    cmdRx.params.extRx.stream_early = true;
    cmdRx.params.extRx.test_nosync = false;
    cmdRx.params.extRx.test_discard_packets = false;
    cmdRx.params.extRx.discard_status_on_timeout = false;
    cmdRx.params.extRx.timeout = ACK_RX_SYNC_TIMEOUT_US; // ~1 ms sync-search window
    cmdRx.params.extRx.repeat = false;
    cmdRx.params.extRx.search_strategy = TRX_Rx_SearchStrategy_Sync;
    cmdRx.params.extRx.fixed_length = ACK_PAYLOAD_LENGTH; /* Do not allow longer packets than the buffer can fit */
    cmdRx.params.extRx.rssi_threshold = TRX_ExtReceiveRssiThreshold_UsePHY;

    /* Register the ack RX buffer for received data */
    status = TRX_Host_registerRxStream(trxHostHandle,
                                       ACK_RX_STREAM_ID,
                                       ackBuffer,
                                       sizeof(ackBuffer),
                                       txRxCallback,
                                       TRX_EventFinalStreamStoreReceived);
    while(TRX_Host_Success != status);

    /* Store the TX command on the TRX */
    status = TRX_Host_storeCmds(trxHostHandle,
                                &cmdTx,
                                1U,
                                NULL,
                                txRxCallback,
                                TRX_EventCmdStatus|TRX_EventCmdStoreComplete|TRX_EventCmdSubmitComplete);
    while(TRX_Host_Success != status);
    SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

    /* Store the ack RX command on the TRX */
    status = TRX_Host_storeCmds(trxHostHandle,
                                &cmdRx,
                                1U,
                                NULL,
                                txRxCallback,
                                TRX_EventCmdStatus|TRX_EventCmdStoreComplete|TRX_EventCmdSubmitComplete);
    while(TRX_Host_Success != status);
    SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

    /* Transmit a packet, listen for an ack via the chained RX, sleep, repeat. */
    while (1)
    {
        /* Clamp the runtime payload length to what the transmit buffer can hold */
        uint16_t payloadLength = txPayloadLength;
        if(payloadLength > TX_MAX_PAYLOAD_LENGTH)
        {
            payloadLength = TX_MAX_PAYLOAD_LENGTH;
        }
        uint16_t packetLength = PACKET_HEADER_LENGTH + payloadLength;

        /* Update the SUN FSK PHY header */
        TRX_PayloadHeader_SunFSK *pHeader = (TRX_PayloadHeader_SunFSK *)txPacket;
        memset(pHeader, 0, sizeof(TRX_PayloadHeader));
        pHeader->length = payloadLength; // This length excludes the header
        pHeader->modulation = TRX_PayloadHeader_Modulation_FSK;
        pHeader->mode_switch = 0U; // 0U = No mode switch
        pHeader->fcs_mode = 0U; // 0U = CRC32; 1U = CRC16
        pHeader->whitening = 1U; // 1U = Whitening enabled

        /* Create packet with incrementing sequence number and random payload.
         * Payload starts after 4 bytes of header. */
        txPacket[PACKET_HEADER_LENGTH] = (uint8_t)(seqNumber >> 8);
        txPacket[PACKET_HEADER_LENGTH + 1] = (uint8_t)(seqNumber++);
        uint16_t i;
        for (i = PACKET_HEADER_LENGTH + 2; i < packetLength; i++)
        {
            txPacket[i] = rand();
        }

        /* Load the stream of data to transmit. Send only packetLength bytes; the
         * buffer is sized to the maximum payload, not the current one. */
        status = TRX_Host_storeStream(trxHostHandle,
                                      TX_STREAM_ID,
                                      txPacket,
                                      packetLength,
                                      Stream_Retention_Flush_Streaming,
                                      txRxCallback,
                                      TRX_EventStreamStoreComplete);
        while(TRX_Host_Success != status);

        /* Clear the ack flag before starting the TX->RX chain */
        ackReceived = false;

        /* Submit only the TX command */
        status = TRX_Host_submitCmd(trxHostHandle, TX_CMD_SLOT);
        while(TRX_Host_Success != status);

        /* Wait until the whole packet has been delivered to the TRX */
        SemaphoreP_pend(streamStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

        /* Indicate a transmission was issued */
        GPIO_toggle(CONFIG_GPIO_GLED);
        cntTxPackets++;

        /* Wait for the TX->RX chain to complete */
        SemaphoreP_pend(cmdChainCompleteSem, SemaphoreP_WAIT_FOREVER);

        /* ackReceived is now true if an ack arrived within the listen window.
         * A typical application would branch on this (e.g. retransmit if no ack). */

        /* Sleep before transmitting again */
        usleep(TX_INTERVAL_US);
    }
}

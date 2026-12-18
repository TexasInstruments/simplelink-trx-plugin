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
 * OFF-CHIP ACK (RX side), SUN FSK mode 2b PHY:
 */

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
#include <ti/trx/host/hal/platform_util.h>

// LRF register configurations
#include "rfconfig/BP_CC140XP_X_FE/rcl_settings_wisun_hash.h"

/***** Defines *****/

/* The data received will contain both timestamp (4B) and RSSI (1B) information. */
#define RSSI_SIZE_BYTES         (1U)
#define TIMESTAMP_SIZE_BYTES    (4U)

/* Maximum payload in a receive operation. Must be >= the TX example's
 * TX_MAX_PAYLOAD_LENGTH so this receiver can hold the largest transmitted packet.
 * 2043 is the largest SUN FSK payload with a CRC32 FCS. */
#define RX_PAYLOAD_LENGTH   (2043U)

/* For SUN FSK, the 4 byte TRX_PayloadHeader holds the length information */
#define RX_PACKET_HEADER_LENGTH (sizeof(TRX_PayloadHeader))

/* Total size of data that can be received including HEADER + PAYLOAD + RSSI + TIMESTAMP */
#define RX_PACKET_LENGTH    (RX_PACKET_HEADER_LENGTH + RX_PAYLOAD_LENGTH + RSSI_SIZE_BYTES + TIMESTAMP_SIZE_BYTES)

/* Receive and ACK transmit frequency in kHz */
#define RF_FREQUENCY_KHZ (920600U)

/* Length of the payload to transmit */
#define PAYLOAD_LENGTH (20U)

/* Total length of the HEADER + PAYLOAD to transmit */
#define PACKET_LENGTH (sizeof(TRX_PayloadHeader) + PAYLOAD_LENGTH)

/* OFF-CHIP ACK: emulated application processing time between the packet being
 * available on the host and the ACK stream store being sent to the TRX */
#define ACK_PROCESSING_DELAY_US (200U)

/* Slot for the RX cmd. Can be anything in the range 0, TRX_MAX_NUM_COMMANDS excluding TRX_MAX_NUM_COMMANDS */
#define RX_CMD_SLOT      (0U)

/* OFF-CHIP ACK: slot reserved for the acknowledgment TX command. Must differ from RX_CMD_SLOT. */
#define ACK_CMD_SLOT     (1U)

/* ID of the packet data payload on the TRX. Can be anything in the range 0, TRX_MAX_STREAMS inclusive */
#define RX_STREAM_ID     (0U)

/* ID of the packet data payload on the TRX. Can be anything in the range 0, TRX_MAX_STREAMS inclusive */
#define ACK_STREAM_ID     (1U)

/* ID of the PHY configuration on the TRX. Can be anything in the range 1, TRX_MAX_CONFIGURATIONS inclusive */
#define RF_CONFIG_ID     (1U)

/* Size of the PHY configuration structure (found in rcl_settings_wisun.h) */
#define RF_CONFIG_SIZE (LRF_mainRegConfig_byteCount)

/* Pointer to the PHY configuration structure (found in rcl_settings_wisun.h) */
#define RF_CONFIG_PTR  ((uint8_t *)LRF_mainRegConfig)

/* Size of the Frontend Configuration structure (found in rcl_settings_wisun.h) */
#define FE_CONFIG_SIZE (LRF_frontendRegConfig_byteCount)

/* Pointer to Frontend Configuration structure (found in rcl_settings_wisun.h) */
#define FE_CONFIG_PTR  ((uint8_t *)LRF_frontendRegConfig)
/***** Prototypes *****/

static void generalCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                            TRX_Request *request, uint64_t events, uintptr_t arg);

static void configCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                           TRX_Request *request, uint64_t events, uintptr_t arg);

static void rxCallback(TRX_Host_Handle handle, uintptr_t pCmdStoreOrData,
                             TRX_Request *request, uint64_t events, uintptr_t arg);

static void ackFlushCallback(TRX_Host_Handle handle, uintptr_t pStreamData,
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

/* Semaphore signaling a completed command chain on the TRX */
SemaphoreP_Handle cmdChainCompleteSem;

/* Semaphore signaling a completed packet reception on the TRX */
SemaphoreP_Handle packetReceivedSem;

/* Set when the RX command ended with an RX error (e.g. CRC error). No ack is sent in this case. */
volatile bool rxError = false;

/* Semaphore signaling a completed stream store on the TRX */
SemaphoreP_Handle streamStoreCompleteSem;

/* Semaphore signaling a stream flush request was handled by the TRX */
SemaphoreP_Handle ackFlushCompleteSem;

/* Set when the ack TX ended because the ack was not stored on the TRX in time
 * (TRX_CommandStatus_Error_MissingTxBuffer) */
volatile bool ackTxMissingBuffer = false;

/* Handle to the RF driver object */
TRX_Host_Handle trxHostHandle;

/* Global Receive command */
TRX_Request_CommandStore cmdRx;

/* Global Transmit command */
TRX_Request_CommandStore cmdTx;

/* Receive buffer, aligned for the header struct */
uint8_t rxBuffer[RX_PACKET_LENGTH] __attribute__((aligned(4))) = {0};

/* RX packet counter */
uint32_t cntRxPackets = 0;

/* Ack packet buffer, aligned for the header struct */
uint8_t ackPacket[PACKET_LENGTH] __attribute__((aligned(4)));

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
         * The chained ack TX is not run, so the chain ends here. Wake up the main thread
         * so it can submit RX again. */
        if(TRX_CommandStatus_RxErr == cmdStatus)
        {
            rxError = true;
            SemaphoreP_post(packetReceivedSem);
        }
        /* MissingTxBuffer on the ack TX means the ack was not stored on the TRX before the
         * chained ack TX started (the host was too slow to build and store it within the
         * turnaround time). No ack is sent. This must not halt RX: the main thread flushes
         * the late ack so it is not sent as the reply to the next packet, then listens again.
         * The transmitter sees a missing ack and can retransmit. */
        else if((ACK_CMD_SLOT == pCmdStatusRequest->slot) &&
                (TRX_CommandStatus_Error_MissingTxBuffer == cmdStatus))
        {
            ackTxMissingBuffer = true;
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
         * To fix: Increase RX_PACKET_LENGTH to accommodate larger packets, or set a maximum 
         * length using the ExtReceive command. 
         * The error can safely be ignored if it happens due to bit errors or stray packets from 
         * other systems. 
         * In a typical application, you would log this error and potentially
         * discard the packet or resize the buffer dynamically.
         */
        while(1);
    }

    /* Handle stream store complete event - occurs when packet data is stored on TRX (TRX_Host_storeStream) */
    if(TRX_EventStreamStoreComplete & events)
    {
        /* Signal that the stream (packet data) store is complete */
        SemaphoreP_post(streamStoreCompleteSem);
    }

    /* Handle data received event - occurs when a packet is successfully received */
    if(TRX_EventFinalStreamStoreReceived & events)
    {
        /* Packet data structure for SUN FSK:
         * +----------+---------+----------+----------------+
         * | hdr (4B) | payload | rssi(1B) | timestamp (4B) |
         * +----------+---------+----------+----------------+
         */
        if((uintptr_t)NULL != pCmdStoreOrData)
        {

            /* Toggle LED to indicate packet received */
            GPIO_toggle(CONFIG_GPIO_RLED);
            /* With stream_early the packet data can arrive before the CRC is checked.
             * Ignore data that arrives after an RX error, the RX command has already ended. */
            if(!rxError)
            {
                cntRxPackets++;
                SemaphoreP_post(packetReceivedSem);
            }
        }
    }
    if(TRX_EventFinalCmdStatus & events)
    {
        SemaphoreP_post(cmdChainCompleteSem);
    }
}

/**
 * @brief Callback for handling the flush (TRX_Host_flushStream) of an ack that was stored too late.
 *
 * TRX_EventLastStatusError is not treated as fatal: it only means there was nothing left to
 * flush on the TRX. In both cases the ack stream is no longer pending on the TRX.
 */
static void ackFlushCallback(TRX_Host_Handle handle, uintptr_t pStreamData,
                             TRX_Request *request, uint64_t events, uintptr_t arg)
{
    if((TRX_EventStreamFlushComplete | TRX_EventLastStatusError) & events)
    {
        SemaphoreP_post(ackFlushCompleteSem);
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

/***** Function definitions *****/
void buildAckPacket(uint8_t *rxBuffer)
{
    /* Emulate application processing of the packet */
    Plat_Util_blockCPU(ACK_PROCESSING_DELAY_US);

    // Build the ACK packet based on the received packet
    ((TRX_PayloadHeader_SunFSK *)ackPacket)->length = PAYLOAD_LENGTH; // This length excludes the header
    ((TRX_PayloadHeader_SunFSK *)ackPacket)->modulation = TRX_PayloadHeader_Modulation_FSK;
    ((TRX_PayloadHeader_SunFSK *)ackPacket)->mode_switch = 0U; // 0U = No mode switch
    ((TRX_PayloadHeader_SunFSK *)ackPacket)->fcs_mode = 0U; // 0U = CRC32; 1U = CRC16
    ((TRX_PayloadHeader_SunFSK *)ackPacket)->whitening = 1U; // 1U = Whitening enabled

    // build ack payload from received packet's payload
    uint8_t *payload = &rxBuffer[RX_PACKET_HEADER_LENGTH];
    for (uint8_t i = 0; i < PAYLOAD_LENGTH; i++)
    {
        ackPacket[RX_PACKET_HEADER_LENGTH + i] = payload[i];
    }
}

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

    /* Initialize the device configuration store complete semaphore */
    SemaphoreP_Params semParamsDeviceConfigStoreComplete;
    SemaphoreP_Params_init(&semParamsDeviceConfigStoreComplete);
    deviceConfigStoreCompleteSem = SemaphoreP_create(0, &semParamsDeviceConfigStoreComplete);

    /* Initialize the packet received semaphore */
    SemaphoreP_Params semParamsPacketReceived;
    SemaphoreP_Params_init(&semParamsPacketReceived);
    packetReceivedSem = SemaphoreP_create(0, &semParamsPacketReceived);

    SemaphoreP_Params semParamsCmdChainComplete;
    SemaphoreP_Params_init(&semParamsCmdChainComplete);
    cmdChainCompleteSem = SemaphoreP_create(0, &semParamsCmdChainComplete);

    SemaphoreP_Params semParamsStreamStoreComplete;
    SemaphoreP_Params_init(&semParamsStreamStoreComplete);
    streamStoreCompleteSem = SemaphoreP_create(0, &semParamsStreamStoreComplete);

    SemaphoreP_Params semParamsAckFlushComplete;
    SemaphoreP_Params_init(&semParamsAckFlushComplete);
    ackFlushCompleteSem = SemaphoreP_create(0, &semParamsAckFlushComplete);
    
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
                                      TRX_EventConfigStoreComplete|TRX_EventConfigPersistComplete);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);

        status = TRX_Host_persistConfig(trxHostHandle, RF_CONFIG_ID);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);
    }


    cmdRx.slot = RX_CMD_SLOT;
    cmdRx.cmd_id = TRX_RadioCommand_Receive;
    cmdRx.enable_on_true = true;
    cmdRx.slot_on_true = ACK_CMD_SLOT;
    cmdRx.enable_on_false = false;
    cmdRx.enable_on_compare = false;
    cmdRx.trigger = Command_Trigger_Immediate;
    cmdRx.conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
    cmdRx.allow_delay = false;
    cmdRx.params.rx.phy0.config_id = RF_CONFIG_ID;
    cmdRx.params.rx.phy0.option_mask = TRX_PHY_FEATURE_FSK_MODE_2B;
    cmdRx.params.rx.stream_id = RX_STREAM_ID;
    cmdRx.params.rx.frequency = RF_FREQUENCY_KHZ;
    cmdRx.params.rx.modem = TRX_RadioCommand_Modem_FSK;
    cmdRx.params.rx.enable_mdr = false;
    cmdRx.params.rx.stream_early = true;
    cmdRx.params.rx.timeout = 0U;
    cmdRx.params.rx.repeat = false;
    cmdRx.params.rx.search_strategy = TRX_Rx_SearchStrategy_Sync;

    cmdTx.slot = ACK_CMD_SLOT;
    cmdTx.cmd_id = TRX_RadioCommand_Transmit;
    cmdTx.enable_on_true = false;
    cmdTx.enable_on_false = false;
    cmdTx.enable_on_compare = false;
    cmdTx.chain_trigger = Command_Trigger_Time_Relative_Previous_End;
    cmdTx.chain_trig_param = 850;   // 850us after RX command ends( On the air 980us turnaround time)
    cmdTx.conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
    cmdTx.allow_delay = false;
    cmdTx.params.tx.phy0.config_id = RF_CONFIG_ID;
    cmdTx.params.tx.phy0.option_mask = TRX_PHY_FEATURE_FSK_MODE_2B;
    cmdTx.params.tx.pa = TRX_TxPa_High; //see also TRX_TxPa in TRX.h
    cmdTx.params.tx.stream_id = ACK_STREAM_ID;
    cmdTx.params.tx.frequency = RF_FREQUENCY_KHZ;
    cmdTx.params.tx.modem = TRX_RadioCommand_Modem_FSK;
    // cmdTx.params.tx.power.rawValue = TRX_MAX_POWER;
    cmdTx.params.tx.power.dBm = 21; // 21 dBm
    cmdTx.params.tx.power.fraction = 1; // +0.5 dBm. Total power = 21.5dBm

    /* Register the RX buffer for received data */
    status = TRX_Host_registerRxStream(trxHostHandle,
                                       RX_STREAM_ID,
                                       rxBuffer,
                                       sizeof(rxBuffer),
                                       rxCallback,
                                       TRX_EventFinalStreamStoreReceived);
    while(TRX_Host_Success != status);

    /* Store the RX command on the TRX */
    status = TRX_Host_storeCmds(trxHostHandle,
                                &cmdRx,
                                1U,
                                NULL,
                                rxCallback,
                                TRX_EventCmdStatus|TRX_EventCmdStoreComplete|TRX_EventCmdSubmitComplete);
    while(TRX_Host_Success != status);
    SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

    /* Store the TX command on the TRX */
    status = TRX_Host_storeCmds(trxHostHandle,
                                &cmdTx,
                                1U,
                                NULL,
                                rxCallback,
                                TRX_EventCmdStatus|TRX_EventCmdStoreComplete|TRX_EventCmdSubmitComplete);
    while(TRX_Host_Success != status);
    SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);


    /* Submit RX, Build ack packet, Transmit the ack, repeat
     */
    while (1) {

        /* Discard posted semaphores from the previous reception
         * and make sure the semaphores are cleared when starting a new RX command
         */
        while(SemaphoreP_OK == SemaphoreP_pend(packetReceivedSem, SemaphoreP_NO_WAIT));
        while(SemaphoreP_OK == SemaphoreP_pend(cmdChainCompleteSem, SemaphoreP_NO_WAIT));
        rxError = false;
        ackTxMissingBuffer = false;

        status = TRX_Host_submitCmd(trxHostHandle, RX_CMD_SLOT);
        while(TRX_Host_Success != status);

        /* Wait for a received packet, or for the RX to end with an RX error */
        SemaphoreP_pend(packetReceivedSem, SemaphoreP_WAIT_FOREVER);
        if(rxError)
        {
            /* RX error (e.g. CRC error): no ack is sent. Wait for the chain to end and
             * listen again. The transmitter sees a missing ack and can retransmit. */
            SemaphoreP_pend(cmdChainCompleteSem, SemaphoreP_WAIT_FOREVER);
            continue;
        }

        buildAckPacket(rxBuffer);
        /** Load the stream of data to transmit */
        status = TRX_Host_storeStream(trxHostHandle, 
                                      ACK_STREAM_ID,
                                      ackPacket,
                                      sizeof(ackPacket),
                                      Stream_Retention_Flush_Streaming, 
                                      rxCallback,
                                      TRX_EventStreamStoreComplete);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(streamStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

        // Wait for transmitting ACK packet
        SemaphoreP_pend(cmdChainCompleteSem, SemaphoreP_WAIT_FOREVER);

        if(ackTxMissingBuffer)
        {
            /* The ack TX started before the ack was stored, so no ack was sent and the
             * late ack is still pending on the TRX. Flush it so it is not sent as the
             * reply to the next packet. */
            status = TRX_Host_flushStream(trxHostHandle, ACK_STREAM_ID, ackFlushCallback);
            while(TRX_Host_Success != status);
            SemaphoreP_pend(ackFlushCompleteSem, SemaphoreP_WAIT_FOREVER);
        }
    }
}

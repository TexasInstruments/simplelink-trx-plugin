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
#include <stdbool.h>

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

/***** Region selection *****/

/*
 * Select the Wi-SUN region. This is the only change needed to run the example in another region.
 * The MDR RX and MDR TX examples must use the same region.
 */
#define WISUN_REGION_JP             (0U)    // Japan
#define WISUN_REGION_EU1            (1U)    // Europe 1
#define WISUN_REGION_NA             (2U)    // North America
#define WISUN_REGION_BZ             (3U)    // Brazil

/* Can also be set from the build, e.g. -DWISUN_REGION=WISUN_REGION_EU1 */
#ifndef WISUN_REGION
#define WISUN_REGION                WISUN_REGION_JP
#endif

/*
 * The region selects:
 *  - The RF configuration (rcl_settings_wisun*.c) and its MDR mapping table
 *  - The delta tables (wisun_delta_tables_<region>.c) and the *_<region>() channel plan helper functions
 *  - Default MDR header PHY and channel that are valid in that region. They must match the MDR TX example.
 *    To use another PHY or channel, change the defaults of the selected region below. The option masks
 *    must be in the MDR mapping table of the region, i.e. one of the options listed for the region.
 *
 * The register configurations and the delta table are only written to the TRX NV memory when their hash
 * does not match what is already stored, so the TRX does not need to be erased when changing the region.
 */
#if WISUN_REGION == WISUN_REGION_JP
/*
 * Japan, rcl_settings_wisun.h
 *
 * MDR header (FSK)                   ChannelPlanID   Frequency [MHz]  MDR_HEADER_CHANNEL x
 *  - TRX_PHY_FEATURE_FSK_MODE_1B     21              920.6 + 0.2*x    <9, 37>
 *  - TRX_PHY_FEATURE_FSK_MODE_2B     22              920.9 + 0.4*x    <4, 17>
 *  - TRX_PHY_FEATURE_FSK_MODE_3      22              920.9 + 0.4*x    <4, 17>
 *  - TRX_PHY_FEATURE_FSK_MODE_4B     23              920.8 + 0.6*x    <3, 11>
 *  - TRX_PHY_FEATURE_FSK_MODE_5      23              920.8 + 0.6*x    <3, 11>
 *
 * MDR packet PHYs that can be received: any FSK PHY above, or OFDM (CC1407P only)
 *  - TRX_PHY_FEATURE_OFDM_OPTION_2         ChannelPlanID 24
 *  - TRX_PHY_FEATURE_OFDM_OPTION_3MCS16    ChannelPlanID 22
 *  - TRX_PHY_FEATURE_OFDM_OPTION_4MCS26    ChannelPlanID 21
 */
#include "wisun/wisun_delta_tables_JP_hash.h"
#include "rfconfig/BP_CC140XP_X_FE/rcl_settings_wisun_hash.h"
#define WISUN_REGION_FN(fn)             fn##_JP
#define RF_CONFIG_PTR                   ((uint8_t *)LRF_mainRegConfig)
#define RF_CONFIG_SIZE                  (LRF_mainRegConfig_byteCount)
#define RF_CONFIG_HASH                  (LRF_mainRegConfig_HASH)
#define FE_CONFIG_PTR                   ((uint8_t *)LRF_frontendRegConfig)
#define FE_CONFIG_SIZE                  (LRF_frontendRegConfig_byteCount)
#define FE_CONFIG_HASH                  (LRF_frontendRegConfig_HASH)
#define MDR_MAPPING_TABLE               (&TRX_wisunMdrMappingTable)
#define MDR_HEADER_OPTION_MASK          TRX_PHY_FEATURE_FSK_MODE_2B
#define MDR_HEADER_CHANNEL              (10U)

#elif WISUN_REGION == WISUN_REGION_EU1
/*
 * Europe 1, rcl_settings_wisun_eu.h
 *
 * MDR header (FSK)                       ChannelPlanID   Frequency [MHz]  MDR_HEADER_CHANNEL x
 *  - TRX_PHY_FEATURE_FSK_MODE_1A_WISUN_EU    32              863.1 + 0.1*x    <0, 54>, <57, 60>, <64>, <67, 68>
 *
 * MDR packet PHYs that can be received: the FSK PHY above, or OFDM (CC1407P only)
 *  - TRX_PHY_FEATURE_OFDM_OPTION_4MCS26_WISUN_EU   ChannelPlanID 33
 */
#include "wisun/wisun_delta_tables_EU1_hash.h"
#include "rfconfig/BP_CC140XP_X_FE/rcl_settings_wisun_eu_hash.h"
#define WISUN_REGION_FN(fn)             fn##_EU1
#define RF_CONFIG_PTR                   ((uint8_t *)LRF_mainRegConfig_wisunEu)
#define RF_CONFIG_SIZE                  (LRF_mainRegConfig_wisunEu_byteCount)
#define RF_CONFIG_HASH                  (LRF_mainRegConfig_wisunEu_HASH)
#define FE_CONFIG_PTR                   ((uint8_t *)LRF_frontendRegConfig_wisunEu)
#define FE_CONFIG_SIZE                  (LRF_frontendRegConfig_wisunEu_byteCount)
#define FE_CONFIG_HASH                  (LRF_frontendRegConfig_wisunEu_HASH)
#define MDR_MAPPING_TABLE               (&TRX_wisunMdrMappingTable_wisunEu)
#define MDR_HEADER_OPTION_MASK          TRX_PHY_FEATURE_FSK_MODE_1A_WISUN_EU
#define MDR_HEADER_CHANNEL              (10U)

#elif WISUN_REGION == WISUN_REGION_NA
/*
 * North America, rcl_settings_wisun_na.h
 *
 * MDR header (FSK)                       ChannelPlanID   Frequency [MHz]  MDR_HEADER_CHANNEL x
 *  - TRX_PHY_FEATURE_FSK_MODE_1B_WISUN_NA    1               902.2 + 0.2*x    <0, 128>
 *  - TRX_PHY_FEATURE_FSK_MODE_3_WISUN_NA     2               902.4 + 0.4*x    <0, 63>
 *
 * MDR packet PHYs that can be received: any FSK PHY above, or OFDM (CC1407P only)
 *  - TRX_PHY_FEATURE_OFDM_OPTION_1_WISUN_NA        ChannelPlanID 5
 *  - TRX_PHY_FEATURE_OFDM_OPTION_2_WISUN_NA        ChannelPlanID 4
 *  - TRX_PHY_FEATURE_OFDM_OPTION_3MCS16_WISUN_NA   ChannelPlanID 2
 *  - TRX_PHY_FEATURE_OFDM_OPTION_4MCS26_WISUN_NA   ChannelPlanID 1
 */
#include "wisun/wisun_delta_tables_NA_hash.h"
#include "rfconfig/BP_CC140XP_X_FE/rcl_settings_wisun_na_hash.h"
#define WISUN_REGION_FN(fn)             fn##_NA
#define RF_CONFIG_PTR                   ((uint8_t *)LRF_mainRegConfig_wisunNa)
#define RF_CONFIG_SIZE                  (LRF_mainRegConfig_wisunNa_byteCount)
#define RF_CONFIG_HASH                  (LRF_mainRegConfig_wisunNa_HASH)
#define FE_CONFIG_PTR                   ((uint8_t *)LRF_frontendRegConfig_wisunNa)
#define FE_CONFIG_SIZE                  (LRF_frontendRegConfig_wisunNa_byteCount)
#define FE_CONFIG_HASH                  (LRF_frontendRegConfig_wisunNa_HASH)
#define MDR_MAPPING_TABLE               (&TRX_wisunMdrMappingTable_wisunNa)
#define MDR_HEADER_OPTION_MASK          TRX_PHY_FEATURE_FSK_MODE_1B_WISUN_NA
#define MDR_HEADER_CHANNEL              (10U)

#elif WISUN_REGION == WISUN_REGION_BZ
/*
 * Brazil, rcl_settings_wisun_bz.h
 *
 * MDR header (FSK)                       ChannelPlanID   Frequency [MHz]  MDR_HEADER_CHANNEL x
 *  - TRX_PHY_FEATURE_FSK_MODE_1B_WISUN_BZ    1               902.2 + 0.2*x    <0, 25>, <65, 128>
 *  - TRX_PHY_FEATURE_FSK_MODE_3_WISUN_BZ     2               902.4 + 0.4*x    <0, 11>, <33, 63>
 *
 * MDR packet PHYs that can be received: any FSK PHY above, or OFDM (CC1407P only)
 *  - TRX_PHY_FEATURE_OFDM_OPTION_1_WISUN_BZ        ChannelPlanID 5
 *  - TRX_PHY_FEATURE_OFDM_OPTION_2_WISUN_BZ        ChannelPlanID 4
 *  - TRX_PHY_FEATURE_OFDM_OPTION_3MCS16_WISUN_BZ   ChannelPlanID 2
 *  - TRX_PHY_FEATURE_OFDM_OPTION_4MCS26_WISUN_BZ   ChannelPlanID 1
 */
#include "wisun/wisun_delta_tables_BZ_hash.h"
#include "rfconfig/BP_CC140XP_X_FE/rcl_settings_wisun_bz_hash.h"
#define WISUN_REGION_FN(fn)             fn##_BZ
#define RF_CONFIG_PTR                   ((uint8_t *)LRF_mainRegConfig_wisunBz)
#define RF_CONFIG_SIZE                  (LRF_mainRegConfig_wisunBz_byteCount)
#define RF_CONFIG_HASH                  (LRF_mainRegConfig_wisunBz_HASH)
#define FE_CONFIG_PTR                   ((uint8_t *)LRF_frontendRegConfig_wisunBz)
#define FE_CONFIG_SIZE                  (LRF_frontendRegConfig_wisunBz_byteCount)
#define FE_CONFIG_HASH                  (LRF_frontendRegConfig_wisunBz_HASH)
#define MDR_MAPPING_TABLE               (&TRX_wisunMdrMappingTable_wisunBz)
#define MDR_HEADER_OPTION_MASK          TRX_PHY_FEATURE_FSK_MODE_1B_WISUN_BZ
#define MDR_HEADER_CHANNEL              (10U)

#else
#error "Unsupported WISUN_REGION"
#endif

/***** Defines *****/

/* Modem for the MDR Header is always TRX_RadioCommand_Modem_FSK */
#define MDR_HEADER_MODEM            TRX_RadioCommand_Modem_FSK

/* Application specific defines */
#define RX_PAYLOAD_LENGTH           (10U)   // Maximum payload in a receive operation

/*
 * Derived defines (not to be changed)
 * The data received will contain both timestamp (4B) and RSSI (1B) information
 */
#define RSSI_SIZE_BYTES             (1U)
#define TIMESTAMP_SIZE_BYTES        (4U)
#define RX_PACKET_LENGTH            (sizeof(TRX_PayloadHeader) + RX_PAYLOAD_LENGTH + RSSI_SIZE_BYTES + TIMESTAMP_SIZE_BYTES)

/* ID of the PHY configuration on the TRX. Can be anything in the range 1, TRX_MAX_CONFIGURATIONS inclusive */
#define RF_CONFIG_ID                (1U)
#define DELTA_TABLE_CONFIG_ID       (2U)

/* ID of the MDR packet data payload on the TRX. Can be anything in the range 0, TRX_MAX_STREAMS inclusive */
#define MDR_PACKET_STREAM_ID        (0U)

/* Slot for the MDR RX command on the TRX. Can be anything in the range 0, TRX_MAX_NUM_COMMANDS excluding TRX_MAX_NUM_COMMANDS */
#define CMD_RX_MDR_PACKET_SLOT      (0U)

/* Reference of the Front End (FE) configuration on the TRX. Can be any 32-bit value */
#define FE_CONFIG_REFERENCE         (0xFEFEFEFE)

// Reference of the frequency delta configuration on the TRX. Can be any 32-bit value
#define DELTA_CONFIG_REFERENCE (0xDE1ADE1A)

/* Receive buffer */
uint8_t rxBuffer[RX_PACKET_LENGTH] = {0};

/* Buffers for the different parts of the packet */
uint8_t rxHeader[sizeof(TRX_PayloadHeader)];
uint8_t rxPayload[RX_PAYLOAD_LENGTH];
uint8_t rxRssi[RSSI_SIZE_BYTES];
uint8_t rxTimestamp[TIMESTAMP_SIZE_BYTES];

/* RX packet counter */
uint32_t cntRxPackets = 0U;

/* Number of sync words detected (SFD on DIO6) */
uint32_t cntSyncFrameDetected = 0U;

/* PHY of the last received packet, decoded from the PHY header and the MDR mapping table */
uint8_t mdrByte;
TRX_RadioCommand_Modem modem;
uint8_t rate = 0U;
uint16_t optionMask;

/* Semaphore signaling configurations were submitted to the TRX */
SemaphoreP_Handle configSem;

/* Semaphore signaling device configuration store was completed on the TRX */
SemaphoreP_Handle deviceConfigStoreCompleteSem;

/* Semaphore signaling a completed command store on the TRX */
SemaphoreP_Handle cmdStoreCompleteSem;

/* Semaphore signaling the RX command ended with an RX error (e.g. CRC error) and must be resubmitted */
SemaphoreP_Handle rxRestartSem;

/***** Prototypes *****/

static uint8_t getMdrHeaderIdx(const TRX_WisunMdrMappingTable *map);
static int16_t getMdrHeaderChannelPlanId(const TRX_WisunMdrMappingTable *map, uint8_t mdrHeaderIdx);

static void setupCmdMdrRxHdr(TRX_Request_CommandStore *pCmdMdrRxHeader, int32_t mdrHeaderRxFrequency, int16_t baseIdx);

static int16_t getCurrentMdrHeaderChannelPlanId(void);

static void setupMdrRx(TRX_Host_Handle handle, TRX_Request_CommandStore *pCmdMdrRxHeader);

static void generalCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                            TRX_Request *request, uint64_t events, uintptr_t arg);
static void configCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                           TRX_Request *request, uint64_t events, uintptr_t arg);
static void storeDeviceConfigCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                                      TRX_Request *request, uint64_t events, uintptr_t arg);
static void rxCallback(TRX_Host_Handle handle, uintptr_t pCmdOrData,
                       TRX_Request *request, uint64_t events, uintptr_t arg);
static void sfdCallback(uint_least8_t index);

/***** Function Definitions *****/

static uint8_t getMdrHeaderIdx(const TRX_WisunMdrMappingTable *map)
{
    /* Find the PHY index in the mapping table */
    uint8_t mdrHeaderIdx;
    for(mdrHeaderIdx = 0U; mdrHeaderIdx < map->numEntries; mdrHeaderIdx++)
    {
        const TRX_WisunMdrMapping_Entry *entry = (const TRX_WisunMdrMapping_Entry *)&map->mappingTable[mdrHeaderIdx];
        if(entry->modem == MDR_HEADER_MODEM)
        {
            if(entry->optionMask == MDR_HEADER_OPTION_MASK)
            {
                break;
            }
        }
    }

    /* MDR_HEADER_OPTION_MASK is not in the mapping table of the selected RF configuration */
    while(mdrHeaderIdx == map->numEntries);

    return(mdrHeaderIdx);
}

static int16_t getMdrHeaderChannelPlanId(const TRX_WisunMdrMappingTable *map, uint8_t mdrHeaderIdx)
{
    const TRX_WisunMdrMapping_Entry *entry = (const TRX_WisunMdrMapping_Entry *)&map->mappingTable[mdrHeaderIdx];
    uint8_t mdrHeaderChannelPlanIdIdx = entry->channelPlanIdIdx;
    int16_t mdrHeaderChannelPlanId = WISUN_REGION_FN(get_wisun_channelPlanId_from_channelPlanIdIdx)(mdrHeaderChannelPlanIdIdx);
    return(mdrHeaderChannelPlanId);
}

static void setupCmdMdrRxHdr(TRX_Request_CommandStore *pCmdMdrRxHeader, int32_t mdrHeaderRxFrequency, int16_t baseIdx)
{
    /* Set it all to zeros */
    memset(pCmdMdrRxHeader, 0, sizeof(TRX_Request_CommandStore));

    /* Create the RX command */
    pCmdMdrRxHeader->slot = CMD_RX_MDR_PACKET_SLOT;
    pCmdMdrRxHeader->cmd_id = TRX_RadioCommand_Receive;
    pCmdMdrRxHeader->enable_on_true = false;
    pCmdMdrRxHeader->enable_on_false = false;
    pCmdMdrRxHeader->enable_on_compare = false;
    pCmdMdrRxHeader->trigger = Command_Trigger_Immediate;
    pCmdMdrRxHeader->conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
    pCmdMdrRxHeader->allow_delay = false;
    pCmdMdrRxHeader->params.rx.phy0.config_id = RF_CONFIG_ID;
    pCmdMdrRxHeader->params.rx.phy0.option_mask = MDR_HEADER_OPTION_MASK;
    pCmdMdrRxHeader->params.rx.phy1.config_id = DELTA_TABLE_CONFIG_ID;
    pCmdMdrRxHeader->params.rx.phy1.option_mask = (uint16_t)baseIdx;
    pCmdMdrRxHeader->params.rx.phy2.config_id = 0U;
    pCmdMdrRxHeader->params.rx.phy2.option_mask = 0U;
    pCmdMdrRxHeader->params.rx.stream_id = MDR_PACKET_STREAM_ID;
    pCmdMdrRxHeader->params.rx.frequency = mdrHeaderRxFrequency;
    pCmdMdrRxHeader->params.rx.modem = MDR_HEADER_MODEM;
    pCmdMdrRxHeader->params.rx.enable_mdr = true;
    pCmdMdrRxHeader->params.rx.stream_early = true; // When this is enabled, RX packets will start
                                                    // being streamed over SPI during the reception
                                                    // of the data rather than after the packet has
                                                    // been fully received.
    pCmdMdrRxHeader->params.rx.timeout = 0U;
    pCmdMdrRxHeader->params.rx.repeat = true;
    pCmdMdrRxHeader->params.rx.search_strategy = TRX_Rx_SearchStrategy_Sync;
}

static int16_t getCurrentMdrHeaderChannelPlanId(void)
{
    // MDR mapping table of the selected region (see the region selection above)
    const TRX_WisunMdrMappingTable *map = MDR_MAPPING_TABLE;

    /* Config for the MDR header */
    uint8_t mdrHeaderIdx = getMdrHeaderIdx(map);
    int16_t mdrHeaderChannelPlanId = getMdrHeaderChannelPlanId(map, mdrHeaderIdx);
    return mdrHeaderChannelPlanId;
}

static void setupMdrRx(TRX_Host_Handle handle, TRX_Request_CommandStore *pCmdMdrRxHeader)
{
    TRX_Host_Status status;

    int16_t mdrHeaderChannelPlanId = getCurrentMdrHeaderChannelPlanId();
    int32_t mdrHeaderRxFrequency = WISUN_REGION_FN(get_wisun_frequency_from_channel)(mdrHeaderChannelPlanId, MDR_HEADER_CHANNEL);

    /* Set up the RX command */
    int16_t baseIdx = WISUN_REGION_FN(get_wisun_delta_table_baseindex)(mdrHeaderChannelPlanId, MDR_HEADER_CHANNEL);
    setupCmdMdrRxHdr(pCmdMdrRxHeader, mdrHeaderRxFrequency, baseIdx);

    /* Register the RX buffer for received data */
    status = TRX_Host_registerRxStream(handle,
                                       MDR_PACKET_STREAM_ID,
                                       rxBuffer,
                                       sizeof(rxBuffer),
                                       rxCallback,
                                       TRX_EventFinalStreamStoreReceived);
    while(TRX_Host_Success != status);

    /* Store the RX command on the TRX and issue it to the radio */
    status = TRX_Host_storeCmds(handle,
                                pCmdMdrRxHeader,
                                1U,
                                pCmdMdrRxHeader,
                                rxCallback,
                                TRX_EventCmdStatus | TRX_EventFinalCmdStatus | TRX_EventCmdStoreComplete | TRX_EventCmdSubmitComplete);
    while(TRX_Host_Success != status);
    SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);
}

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
 * @brief Callback for handling device configuration (TRX_Host_storeDeviceConfig) completion on the TRX.
 *        For MDR, the RF mode is set to TRX_RfMode_SUN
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
 * @brief Callback for handling various events generated due to the MDR RX command
 *
 * This callback is registered when storing the command (TRX_Host_storeCmds) or when registering the RX stream.
 *
 * @note The infinite loops below are placeholders for error recovery logic.
 *       The error handling recommendations are provided in the comments.
 */
static void rxCallback(TRX_Host_Handle handle, uintptr_t pCmdOrData,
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

        /* Check if the command finished successfully or with an error */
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

    /* Handle command store complete event - occurs when command is stored on TRX (TRX_Host_storeCmds) */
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
         * To fix: Increase RX_PAYLOAD_LENGTH to accommodate larger packets.
         * In a typical application, you would log this error and potentially
         * discard the packet or resize the buffer dynamically.
         */
        while(1);
    }

    /* Handle data received event - occurs when a packet is successfully received */
    if((TRX_EventFinalStreamStoreReceived & events) && ((uintptr_t)NULL != pCmdOrData))
    {
        /*
         * +----------+---------+----------+----------------+
         * | hdr (4B) | payload | rssi(1B) | timestamp (4B) |
         * +----------+---------+----------+----------------+
         *
         * Read the packet, obtaining the header information, the payload,
         * the RSSI and the timestamp and copying them into buffers for
         * easy access and reading.
         */
        TRX_PayloadHeader *header = (TRX_PayloadHeader *)pCmdOrData;
        uint8_t *startOfPayload   = (uint8_t *)header + sizeof(TRX_PayloadHeader);
        uint8_t *endOfPayload     = (uint8_t *)header + header->length + sizeof(TRX_PayloadHeader);
        int8_t *rssi              = (int8_t *)endOfPayload;
        uint32_t *timestamp       = (uint32_t *)(endOfPayload + sizeof(int8_t));

        memcpy(rxHeader,    header,         sizeof(TRX_PayloadHeader));
        memcpy(rxPayload,   startOfPayload, header->length);
        memcpy(rxRssi,      rssi,           RSSI_SIZE_BYTES);
        memcpy(rxTimestamp, timestamp,      TIMESTAMP_SIZE_BYTES);

        cntRxPackets++;
        GPIO_toggle(CONFIG_GPIO_GLED);

        /* Decode the PHY of the received packet from the PHY header */
        rate = 0U;
        if(((TRX_PayloadHeader_Common *)header)->modulation == TRX_PayloadHeader_Modulation_FSK)
        {
            mdrByte = (uint8_t)(((TRX_PayloadHeader_SunFSK *)header)->newPhyId);
            modem = TRX_RadioCommand_Modem_FSK;
        }
        else if(((TRX_PayloadHeader_Common *)header)->modulation == TRX_PayloadHeader_Modulation_OFDM)
        {
            mdrByte = (uint8_t)(((TRX_PayloadHeader_SunOFDM *)header)->newPhyId);
            modem = TRX_RadioCommand_Modem_OFDM;
            rate = (uint8_t)(((TRX_PayloadHeader_SunOFDM *)header)->rate);

            /* Undo OR of rate into mdrByte */
            mdrByte = mdrByte ^ rate;
        }

        // MDR mapping table of the selected region (see the region selection above)
        const TRX_WisunMdrMappingTable *map = MDR_MAPPING_TABLE;

        /*
         * Look up the option mask of the received PHY in the mapping table.
         * The option masks of the selected region are listed in the region selection above.
         */
        if(mdrByte != 0U)
        {
            uint8_t i;
            for(i = 0U; i < map->numEntries; i++)
            {
                const TRX_WisunMdrMapping_Entry *entry = (const TRX_WisunMdrMapping_Entry *)&map->mappingTable[i];
                if((modem == entry->modem) && (mdrByte == entry->mdrByte))
                {
                    optionMask = entry->optionMask;
                    break;
                }
            }
        }
    }
}

/**
 * @brief Callback for the SFD (sync frame detected) interrupt on DIO6
 *
 * Toggles the red LED every time the TRX detects a sync word.
 */
static void sfdCallback(uint_least8_t index)
{
    cntSyncFrameDetected++;
    GPIO_toggle(CONFIG_GPIO_RLED);
}

void *mainThread(void *arg0)
{
    TRX_Host_Status status;

    /* Configure the LED pins and turn them off */
    GPIO_setConfig(CONFIG_GPIO_GLED, GPIO_CFG_OUT_STD | GPIO_CFG_OUT_LOW);
    GPIO_setConfig(CONFIG_GPIO_RLED, GPIO_CFG_OUT_STD | GPIO_CFG_OUT_LOW);
    GPIO_write(CONFIG_GPIO_GLED, CONFIG_GPIO_LED_OFF);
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

    /* Initialize the RX restart semaphore */
    SemaphoreP_Params semParamsRxRestart;
    SemaphoreP_Params_init(&semParamsRxRestart);
    rxRestartSem = SemaphoreP_create(0, &semParamsRxRestart);

    /* Init the RF driver */
    TRX_Host_Params params = {
        .bitRate = PLATFORM_DEFAULT_SPI_BITRATE,
        .generalCb = generalCallback,
        .arg = (uintptr_t)NULL
    };

    // Disable the SFD interrupt so DIO6 activity during reset is not reported
    GPIO_disableInt(CONFIG_GPIO_SFD);

    TRX_Host_Handle trxHostHandle = TRX_Host_open(&params);

    // Set up the device configuration (DIOs, clock, power mode, RF mode)
    TRX_DeviceConfigData deviceConfig = {
        .dioConfig = {
            .dio0 = DIO0_UNCHANGED,
            .dio2 = DIO2_HIGH_PA,
            .dio3 = DIO3_LOW_PA_AND_LNA,
            .dio4 = DIO4_UNCHANGED,
            .dio5 = DIO5_UNCHANGED,
            .dio6 = DIO6_SFD,
            .dio7 = DIO7_UNCHANGED,
        },
        .clockConfig = TRX_ClockConfig_XOSC,
        .voltageConfig = TRX_VoltageConfig_DCDC,
        .reserved = 0U,
        .powerMode = {
            .dwellTimeUs = 0U,
            .powerPolicy = TRX_PowerPolicy_StandbyDisallow,
            .flashPolicy = TRX_FlashPolicy_KeepEnabledInIdle, /* Use this to get lower turnaround time */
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
    uint32_t refDelta;
    bool loadConfig = true;

    /* Find the delta table for the MDR header channel plan */
    int16_t mdrHeaderChannelPlanId = getCurrentMdrHeaderChannelPlanId();
    const uint32_t *newDeltaConfig = WISUN_REGION_FN(get_wisun_delta_table)(mdrHeaderChannelPlanId);
    uint32_t deltaConfigHash = WISUN_REGION_FN(get_wisun_delta_table_hash)(mdrHeaderChannelPlanId);
    
    if (TRX_Host_getConfigReference(trxHostHandle, TRX_CONFIG_ID_FRONTEND, &refFrontend) == TRX_Host_Success &&
        TRX_Host_getConfigReference(trxHostHandle, RF_CONFIG_ID, &refConfig) == TRX_Host_Success &&
        TRX_Host_getConfigReference(trxHostHandle, DELTA_TABLE_CONFIG_ID, &refDelta) == TRX_Host_Success)
    {
        if (refFrontend == (FE_CONFIG_HASH ^ deviceConfigHash) &&
            refConfig == RF_CONFIG_HASH &&
            refDelta == deltaConfigHash)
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

        // Load the configuration
        status = TRX_Host_storeConfig(trxHostHandle, RF_CONFIG_ID, RF_CONFIG_PTR, RF_CONFIG_SIZE,
                                      RF_CONFIG_HASH, true, configCallback, TRX_EventConfigStoreComplete | TRX_EventConfigPersistComplete);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);

        status = TRX_Host_persistConfig(trxHostHandle, RF_CONFIG_ID);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);

        // Load the PA table
        status = TRX_Host_storeConfig(trxHostHandle, TRX_CONFIG_ID_FRONTEND, FE_CONFIG_PTR, FE_CONFIG_SIZE,
                                      (FE_CONFIG_HASH ^ deviceConfigHash), true, configCallback, TRX_EventConfigStoreComplete | TRX_EventConfigPersistComplete);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);
        status = TRX_Host_persistConfig(trxHostHandle, TRX_CONFIG_ID_FRONTEND);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);

        /* Load the delta table for the MDR header channel plan */
        uint16_t deltaTableLength = (((uint16_t)(newDeltaConfig[0] & 0x0FFF)) * sizeof(uint32_t)) + sizeof(uint32_t);

        status = TRX_Host_storeConfig(trxHostHandle, DELTA_TABLE_CONFIG_ID, (uint8_t *)newDeltaConfig, deltaTableLength,
                                      deltaConfigHash, true, configCallback, TRX_EventConfigStoreComplete | TRX_EventConfigPersistComplete);

        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);

        status = TRX_Host_persistConfig(trxHostHandle, DELTA_TABLE_CONFIG_ID);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);
    }
    // SFD pin setup, done after the TRX reset and DIO6 = SFD device config
    GPIO_setConfig(CONFIG_GPIO_SFD, GPIO_CFG_IN_PU | GPIO_CFG_IN_INT_RISING);
    GPIO_setCallback(CONFIG_GPIO_SFD, sfdCallback);

    // Discard any edge latched during reset/configuration
    GPIO_clearInt(CONFIG_GPIO_SFD);
    GPIO_enableInt(CONFIG_GPIO_SFD);

    /* Register the RX buffer, then store and submit the RX command */
    TRX_Request_CommandStore cmdMdrRxHeader;
    setupMdrRx(trxHostHandle, &cmdMdrRxHeader);

    /* RX will repeat forever */
    while (1)
    {
        /* Resubmit RX if it ended because of an RX error (e.g. CRC error) */
        SemaphoreP_pend(rxRestartSem, SemaphoreP_WAIT_FOREVER);
        status = TRX_Host_submitCmd(trxHostHandle, CMD_RX_MDR_PACKET_SLOT);
        while(TRX_Host_Success != status);
    }
}

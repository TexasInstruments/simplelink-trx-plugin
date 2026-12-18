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
#include <unistd.h>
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
 * The MDR TX and MDR RX examples must use the same region.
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
 *  - Default PHYs and MDR header channel that are valid in that region. To use another PHY or channel,
 *    change the defaults of the selected region below. The option masks must be in the MDR mapping table
 *    of the region, i.e. one of the options listed for the region.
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
 * MDR packet: any FSK PHY above, or OFDM (CC1407P only)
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
#define MDR_PACKET_OPTION_MASK          TRX_PHY_FEATURE_OFDM_OPTION_2

#elif WISUN_REGION == WISUN_REGION_EU1
/*
 * Europe 1, rcl_settings_wisun_eu.h
 *
 * MDR header (FSK)                       ChannelPlanID   Frequency [MHz]  MDR_HEADER_CHANNEL x
 *  - TRX_PHY_FEATURE_FSK_MODE_1A_WISUN_EU    32              863.1 + 0.1*x    <0, 54>, <57, 60>, <64>, <67, 68>
 *
 * MDR packet: the FSK PHY above, or OFDM (CC1407P only)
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
#define MDR_PACKET_OPTION_MASK          TRX_PHY_FEATURE_OFDM_OPTION_4MCS26_WISUN_EU

#elif WISUN_REGION == WISUN_REGION_NA
/*
 * North America, rcl_settings_wisun_na.h
 *
 * MDR header (FSK)                       ChannelPlanID   Frequency [MHz]  MDR_HEADER_CHANNEL x
 *  - TRX_PHY_FEATURE_FSK_MODE_1B_WISUN_NA    1               902.2 + 0.2*x    <0, 128>
 *  - TRX_PHY_FEATURE_FSK_MODE_3_WISUN_NA     2               902.4 + 0.4*x    <0, 63>
 *
 * MDR packet: any FSK PHY above, or OFDM (CC1407P only)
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
#define MDR_PACKET_OPTION_MASK          TRX_PHY_FEATURE_OFDM_OPTION_2_WISUN_NA

#elif WISUN_REGION == WISUN_REGION_BZ
/*
 * Brazil, rcl_settings_wisun_bz.h
 *
 * MDR header (FSK)                       ChannelPlanID   Frequency [MHz]  MDR_HEADER_CHANNEL x
 *  - TRX_PHY_FEATURE_FSK_MODE_1B_WISUN_BZ    1               902.2 + 0.2*x    <0, 25>, <65, 128>
 *  - TRX_PHY_FEATURE_FSK_MODE_3_WISUN_BZ     2               902.4 + 0.4*x    <0, 11>, <33, 63>
 *
 * MDR packet: any FSK PHY above, or OFDM (CC1407P only)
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
#define MDR_PACKET_OPTION_MASK          TRX_PHY_FEATURE_OFDM_OPTION_2_WISUN_BZ

#else
#error "Unsupported WISUN_REGION"
#endif

/***** Defines *****/

/* Modem for the MDR Header is always TRX_RadioCommand_Modem_FSK */
#define MDR_HEADER_MODEM            TRX_RadioCommand_Modem_FSK

/* Select modem for the MDR Packet. Must match MDR_PACKET_OPTION_MASK (FSK or OFDM option) */
#define MDR_PACKET_MODEM            TRX_RadioCommand_Modem_OFDM

/* Highest channel number in the channel plans of the supported regions */
#define WISUN_MAX_CHANNEL           (128)

/*
 * Select the rate for the MDR Packet
 * If MDR_PACKET_MODEM = TRX_RadioCommand_Modem_FSK, then MDR_PACKET_RATE must be 0
 */
#define MDR_PACKET_RATE             TRX_PayloadHeader_SunOFDM_Rate_MCS5

/* Application specific defines */
#define TX_PAYLOAD_LENGTH           (10U)       // Number of payload bytes to be sent
#define PACKET_INTERVAL             (500000U)   // Delay between packets in us
#define RSSI_THRESHOLD              (-80)       // RSSI threshold used for CS. In this example, the same threshold is used for both the
                                                // MDR Header and the MDR Packet, regardless of PHY

/* Derived defines (not to be changed) */
#define TX_PACKET_LENGTH            (sizeof(TRX_PayloadHeader) + TX_PAYLOAD_LENGTH)

/* ID of the PHY configuration on the TRX. Can be anything in the range 1, TRX_MAX_CONFIGURATIONS inclusive */
#define RF_CONFIG_ID                (1U)
#define DELTA_TABLE_CONFIG_ID       (2U)

/* ID of the MDR header and packet data payload on the TRX. Can be anything in the range 0, TRX_MAX_STREAMS inclusive */
#define MDR_HEADER_STREAM_ID        (0U)
#define MDR_PACKET_STREAM_ID        (1U)

/* Slots for the MDR commands on the TRX. Can be anything in the range 0, TRX_MAX_NUM_COMMANDS excluding TRX_MAX_NUM_COMMANDS */
#define CMD_CS_MDR_HEADER_SLOT      (0U)
#define CMD_TX_MDR_HEADER_SLOT      (1U)
#define CMD_CS_MDR_PACKET_SLOT      (2U)
#define CMD_TX_MDR_PACKET_SLOT      (3U)

/***** Variable Declarations *****/

/* Radio commands */
typedef struct MDR_CCA_cmds_t
{
    TRX_Request_CommandStore cmdCsMdrHeader;
    TRX_Request_CommandStore cmdTxMdrHeader;
    TRX_Request_CommandStore cmdCsMdrPacket;
    TRX_Request_CommandStore cmdTxMdrPacket;
} MDR_CCA_cmds;

/*
 * The following chain is used in this example:
 * cmdCsMdrHeader -> cmdTxMdrHeader -> cmdCsMdrPacket -> cmdTxMdrPacket
 *
 * Each CS command only chains to the next TX command if the channel is idle.
 */

/* TX packets */
uint8_t txMdrHeader[sizeof(TRX_PayloadHeader)] = {0, 0, 0, 0};  // TRX_PayloadHeader
                                                                // Init the Header to 0
uint8_t txMdrPacket[TX_PACKET_LENGTH] = {0, 0, 0, 0};           // TRX_PayloadHeader + payload
                                                                // Init the Header to 0
uint16_t sequenceNumber = 0U;

/* Number of MDR packets sent and number of times the chain stopped because the channel was busy */
uint32_t cntTxPackets = 0U;
uint32_t cntChannelBusy = 0U;

/* Semaphore signaling configurations were submitted to the TRX */
SemaphoreP_Handle configSem;

/* Semaphore signaling device configuration store was completed on the TRX */
SemaphoreP_Handle deviceConfigStoreCompleteSem;

/* Semaphore signaling a completed command store on the TRX */
SemaphoreP_Handle cmdStoreCompleteSem;

/* Semaphore signaling a completed stream store on the TRX */
SemaphoreP_Handle streamStoreCompleteSem;

/* Semaphore signaling the last command in the chain is done on the TRX and the status is available to read */
SemaphoreP_Handle finalCmdStatusSem;

/***** Prototypes *****/

static uint8_t getMdrHeaderIdx(const TRX_WisunMdrMappingTable *map);
static int16_t getMdrHeaderChannelPlanId(const TRX_WisunMdrMappingTable *map, uint8_t mdrHeaderIdx);

static uint8_t getMdrPacketIdx(const TRX_WisunMdrMappingTable *map);
static int16_t getMdrPacketChannelPlanId(const TRX_WisunMdrMappingTable *map, uint8_t mdrPacketIdx);

static uint32_t getMdrPacketTxFrequency(int16_t mdrPacketChannelPlanId, int32_t mdrHeaderTxFrequency);

static void setupCmdMdrCsHdr(TRX_Request_CommandStore *pCmdMdrCsHeader, int32_t mdrHeaderTxFrequency);
static void setupCmdMdrTxHdr(TRX_Request_CommandStore *pCmdMdrTxHeader, uint16_t newPhyId);
static void setupCmdMdrCsPacket(TRX_Request_CommandStore *pCmdMdrCsPacket, int32_t mdrPacketTxFrequency);
static void setupCmdMdrTxPacket(TRX_Request_CommandStore *pCmdMdrTxPacket, int32_t mdrPacketTxFrequency);

static int16_t getCurrentMdrHeaderChannelPlanId(void);

static void setupMdrTxWithCca(TRX_Host_Handle handle, MDR_CCA_cmds *pCmds);

static void generalCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                            TRX_Request *request, uint64_t events, uintptr_t arg);
static void configCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                           TRX_Request *request, uint64_t events, uintptr_t arg);
static void storeDeviceConfigCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                                      TRX_Request *request, uint64_t events, uintptr_t arg);
static void csTxCallback(TRX_Host_Handle handle, uintptr_t pCmdOrData,
                         TRX_Request *request, uint64_t events, uintptr_t arg);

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

static uint8_t getMdrPacketIdx(const TRX_WisunMdrMappingTable *map)
{
    /* Find the PHY index in the mapping table */
    uint8_t mdrPacketIdx;
    for(mdrPacketIdx = 0U; mdrPacketIdx < map->numEntries; mdrPacketIdx++)
    {
        const TRX_WisunMdrMapping_Entry *entry = (const TRX_WisunMdrMapping_Entry *)&map->mappingTable[mdrPacketIdx];
        if(entry->modem == MDR_PACKET_MODEM)
        {
            if(entry->optionMask == MDR_PACKET_OPTION_MASK)
            {
                break;
            }
        }
    }

    /* MDR_PACKET_OPTION_MASK is not in the mapping table of the selected RF configuration */
    while(mdrPacketIdx == map->numEntries);

    return(mdrPacketIdx);
}

static int16_t getMdrPacketChannelPlanId(const TRX_WisunMdrMappingTable *map, uint8_t mdrPacketIdx)
{
    const TRX_WisunMdrMapping_Entry *entry = (const TRX_WisunMdrMapping_Entry *)&map->mappingTable[mdrPacketIdx];
    uint8_t mdrPacketChannelPlanIdIdx = entry->channelPlanIdIdx;
    int16_t mdrPacketChannelPlanId = WISUN_REGION_FN(get_wisun_channelPlanId_from_channelPlanIdIdx)(mdrPacketChannelPlanIdIdx);
    return(mdrPacketChannelPlanId);
}

/*
 * Find the MDR packet channel closest to the MDR header frequency, using the channel plan of the selected
 * region. Channel numbers that are not in the channel plan are skipped. On a tie, the upper channel is used.
 */
static uint32_t getMdrPacketTxFrequency(int16_t mdrPacketChannelPlanId, int32_t mdrHeaderTxFrequency)
{
    uint32_t prevFreq = WISUN_FREQ_INVALID;
    uint32_t newFreq = WISUN_FREQ_INVALID;

    for(int16_t i = 0; i <= WISUN_MAX_CHANNEL; i++)
    {
        uint32_t freq = WISUN_REGION_FN(get_wisun_frequency_from_channel)(mdrPacketChannelPlanId, i);
        if(WISUN_FREQ_INVALID == freq)
        {
            /* Channel not in the channel plan */
            continue;
        }

        if((uint32_t)mdrHeaderTxFrequency < freq)
        {
            newFreq = freq;
            if((WISUN_FREQ_INVALID != prevFreq) &&
               ((freq - mdrHeaderTxFrequency) > (mdrHeaderTxFrequency - prevFreq)))
            {
                newFreq = prevFreq;
            }
            break;
        }
        prevFreq = freq;
    }

    if(WISUN_FREQ_INVALID == newFreq)
    {
        /* All channels are below the MDR header frequency, use the highest one */
        newFreq = prevFreq;
    }

    /* mdrPacketChannelPlanId is not a channel plan of the selected region */
    while(WISUN_FREQ_INVALID == newFreq);

    return(newFreq);
}

static void setupCmdMdrCsHdr(TRX_Request_CommandStore *pCmdMdrCsHeader, int32_t mdrHeaderTxFrequency)
{
    /* Set it all to zeros */
    memset(pCmdMdrCsHeader, 0, sizeof(TRX_Request_CommandStore));

    /* Create the CS command for the MDR Header */
    pCmdMdrCsHeader->slot = CMD_CS_MDR_HEADER_SLOT;
    pCmdMdrCsHeader->cmd_id = TRX_RadioCommand_CarrierSense;
    pCmdMdrCsHeader->slot_on_false = CMD_TX_MDR_HEADER_SLOT; // Chain to the MDR Header TX on Channel Idle
    pCmdMdrCsHeader->enable_on_false = true;                 // Chain to the MDR Header TX on Channel Idle
    pCmdMdrCsHeader->enable_on_true = false;
    pCmdMdrCsHeader->enable_on_compare = false;
    pCmdMdrCsHeader->trigger = Command_Trigger_Immediate;
    pCmdMdrCsHeader->conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
    pCmdMdrCsHeader->allow_delay = false;
    pCmdMdrCsHeader->params.cs.modem = MDR_HEADER_MODEM;
    pCmdMdrCsHeader->params.cs.frequency = mdrHeaderTxFrequency;
    pCmdMdrCsHeader->params.cs.phy0.config_id = RF_CONFIG_ID;
    pCmdMdrCsHeader->params.cs.phy0.option_mask = MDR_HEADER_OPTION_MASK;
    pCmdMdrCsHeader->params.cs.phy1.config_id = 0U;
    pCmdMdrCsHeader->params.cs.phy1.option_mask = 0U;
    pCmdMdrCsHeader->params.cs.phy2.config_id = 0U;
    pCmdMdrCsHeader->params.cs.phy2.option_mask = 0U;
    pCmdMdrCsHeader->params.cs.mode = TRX_CarrierSense_Mode_Energy; // Channel busy if energy above threshold
    pCmdMdrCsHeader->params.cs.rssi_override = RSSI_THRESHOLD;
    pCmdMdrCsHeader->params.cs.rssi_window = 5U;
    pCmdMdrCsHeader->params.cs.rssi_count = 5U;
    pCmdMdrCsHeader->params.cs.corr_window = 0U;
    pCmdMdrCsHeader->params.cs.corr_count = 0U;
    pCmdMdrCsHeader->params.cs.exit_condition = TRX_CarrierSense_ExitCondition_Fast; // Finish as soon as busy/idle is decided
    pCmdMdrCsHeader->params.cs.timeout = 0U;                                         // Unused with the Fast exit condition
}

static void setupCmdMdrTxHdr(TRX_Request_CommandStore *pCmdMdrTxHeader, uint16_t newPhyId)
{
    /* Set it all to zeros */
    memset(pCmdMdrTxHeader, 0, sizeof(TRX_Request_CommandStore));

    /* Create the TX command for the MDR Header (only supported on an FSK PHY) */
    pCmdMdrTxHeader->slot = CMD_TX_MDR_HEADER_SLOT;
    pCmdMdrTxHeader->cmd_id = TRX_RadioCommand_Transmit;
    pCmdMdrTxHeader->enable_on_true = true; // Run the MDR packet CS command when the MDR header TX has finished
    pCmdMdrTxHeader->slot_on_true = CMD_CS_MDR_PACKET_SLOT;
    pCmdMdrTxHeader->enable_on_false = false;
    pCmdMdrTxHeader->enable_on_compare = false;
    pCmdMdrTxHeader->chain_trigger = Command_Trigger_Immediate;
    pCmdMdrTxHeader->chain_conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
    pCmdMdrTxHeader->allow_delay = false;
    pCmdMdrTxHeader->params.tx.stream_id = MDR_HEADER_STREAM_ID;
    pCmdMdrTxHeader->params.tx.phy0.config_id = RF_CONFIG_ID;
    pCmdMdrTxHeader->params.tx.phy0.option_mask = MDR_HEADER_OPTION_MASK;
    pCmdMdrTxHeader->params.tx.phy1.config_id = 0U;
    pCmdMdrTxHeader->params.tx.phy1.option_mask = 0U;
    pCmdMdrTxHeader->params.tx.phy2.config_id = 0U;
    pCmdMdrTxHeader->params.tx.phy2.option_mask = 0U;
    pCmdMdrTxHeader->params.tx.pa = TRX_TxPa_High;
    pCmdMdrTxHeader->params.tx.frequency = 0U; // Set this to 0 as this will make it equal to the mdrHeaderTxFrequency
                                               // but without having to calibrate
    pCmdMdrTxHeader->params.tx.modem = MDR_HEADER_MODEM;
    pCmdMdrTxHeader->params.tx.power.dBm = 10;
    pCmdMdrTxHeader->params.tx.power.fraction = 0;

    ((TRX_PayloadHeader_SunFSK *)txMdrHeader)->length = 0U;                                     // No Payload
    ((TRX_PayloadHeader_SunFSK *)txMdrHeader)->modulation = TRX_PayloadHeader_Modulation_FSK;
    ((TRX_PayloadHeader_SunFSK *)txMdrHeader)->mode_switch = 1U;                                // 1U = Mode switch enabled
    ((TRX_PayloadHeader_SunFSK *)txMdrHeader)->fcs_mode = 0U;                                   // 0U = CRC32; 1U = CRC16
    ((TRX_PayloadHeader_SunFSK *)txMdrHeader)->whitening = 1U;                                  // 1U = Whitening enabled
    ((TRX_PayloadHeader_SunFSK *)txMdrHeader)->newPhyId = (newPhyId | MDR_PACKET_RATE);
}

static void setupCmdMdrCsPacket(TRX_Request_CommandStore *pCmdMdrCsPacket, int32_t mdrPacketTxFrequency)
{
    /* Set it all to zeros */
    memset(pCmdMdrCsPacket, 0, sizeof(TRX_Request_CommandStore));

    /* Create the CS command for the MDR Packet */
    pCmdMdrCsPacket->slot = CMD_CS_MDR_PACKET_SLOT;
    pCmdMdrCsPacket->cmd_id = TRX_RadioCommand_CarrierSense;
    pCmdMdrCsPacket->slot_on_false = CMD_TX_MDR_PACKET_SLOT; // Chain to the MDR Packet TX on Channel Idle
    pCmdMdrCsPacket->enable_on_false = true;                 // Chain to the MDR Packet TX on Channel Idle
    pCmdMdrCsPacket->enable_on_true = false;
    pCmdMdrCsPacket->enable_on_compare = false;
    pCmdMdrCsPacket->chain_trigger = Command_Trigger_Immediate;
    pCmdMdrCsPacket->chain_conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
    pCmdMdrCsPacket->allow_delay = false;
    pCmdMdrCsPacket->params.cs.modem = MDR_PACKET_MODEM;
    pCmdMdrCsPacket->params.cs.frequency = mdrPacketTxFrequency;
    pCmdMdrCsPacket->params.cs.phy0.config_id = RF_CONFIG_ID;
    pCmdMdrCsPacket->params.cs.phy0.option_mask = MDR_PACKET_OPTION_MASK;
    pCmdMdrCsPacket->params.cs.phy1.config_id = 0U;
    pCmdMdrCsPacket->params.cs.phy1.option_mask = 0U;
    pCmdMdrCsPacket->params.cs.phy2.config_id = 0U;
    pCmdMdrCsPacket->params.cs.phy2.option_mask = 0U;
    pCmdMdrCsPacket->params.cs.mode = TRX_CarrierSense_Mode_Energy; // Channel busy if energy above threshold
    pCmdMdrCsPacket->params.cs.rssi_override = RSSI_THRESHOLD;
    pCmdMdrCsPacket->params.cs.corr_window = 0U;
    pCmdMdrCsPacket->params.cs.corr_count = 0U;
    pCmdMdrCsPacket->params.cs.exit_condition = TRX_CarrierSense_ExitCondition_Fast; // Finish as soon as busy/idle is decided
    pCmdMdrCsPacket->params.cs.timeout = 0U;                                         // Unused with the Fast exit condition

    /* RSSI window/count are the same as in rfDiagnostics */
    if(pCmdMdrCsPacket->params.cs.modem == TRX_RadioCommand_Modem_FSK)
    {
        pCmdMdrCsPacket->params.cs.rssi_window = 5U;
        pCmdMdrCsPacket->params.cs.rssi_count = 5U;
    }
    else // TRX_RadioCommand_Modem_OFDM
    {
        pCmdMdrCsPacket->params.cs.rssi_window = 3U;
        pCmdMdrCsPacket->params.cs.rssi_count = 3U;
    }
}

static void setupCmdMdrTxPacket(TRX_Request_CommandStore *pCmdMdrTxPacket, int32_t mdrPacketTxFrequency)
{
    /* Set it all to zeros */
    memset(pCmdMdrTxPacket, 0, sizeof(TRX_Request_CommandStore));

    /* Create the TX command for the MDR Packet */
    pCmdMdrTxPacket->slot = CMD_TX_MDR_PACKET_SLOT;
    pCmdMdrTxPacket->cmd_id = TRX_RadioCommand_Transmit;
    pCmdMdrTxPacket->enable_on_true = false;
    pCmdMdrTxPacket->enable_on_false = false;
    pCmdMdrTxPacket->enable_on_compare = false;
    pCmdMdrTxPacket->chain_trigger = Command_Trigger_Immediate;
    pCmdMdrTxPacket->chain_conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
    pCmdMdrTxPacket->allow_delay = false;
    pCmdMdrTxPacket->params.tx.stream_id = MDR_PACKET_STREAM_ID;
    pCmdMdrTxPacket->params.tx.phy0.config_id = RF_CONFIG_ID;
    pCmdMdrTxPacket->params.tx.phy0.option_mask = MDR_PACKET_OPTION_MASK;
    pCmdMdrTxPacket->params.tx.phy1.config_id = 0U;
    pCmdMdrTxPacket->params.tx.phy1.option_mask = 0U;
    pCmdMdrTxPacket->params.tx.phy2.config_id = 0U;
    pCmdMdrTxPacket->params.tx.phy2.option_mask = 0U;
    pCmdMdrTxPacket->params.tx.pa = TRX_TxPa_High;
    pCmdMdrTxPacket->params.tx.frequency = mdrPacketTxFrequency;
    pCmdMdrTxPacket->params.tx.modem = MDR_PACKET_MODEM;
    pCmdMdrTxPacket->params.tx.power.dBm = 10;
    pCmdMdrTxPacket->params.tx.power.fraction = 0;

    /* Update the PHY header of the MDR Packet */
    if(pCmdMdrTxPacket->params.tx.modem == TRX_RadioCommand_Modem_FSK)
    {
        ((TRX_PayloadHeader_SunFSK *)txMdrPacket)->length = TX_PAYLOAD_LENGTH; // This length excludes the header
        ((TRX_PayloadHeader_SunFSK *)txMdrPacket)->modulation = TRX_PayloadHeader_Modulation_FSK;
        ((TRX_PayloadHeader_SunFSK *)txMdrPacket)->mode_switch = 0U;           // 0U = Mode switch disabled
        ((TRX_PayloadHeader_SunFSK *)txMdrPacket)->fcs_mode = 0U;              // 0U = CRC32; 1U = CRC16
        ((TRX_PayloadHeader_SunFSK *)txMdrPacket)->whitening = 1U;             // 1U = Whitening enabled
        ((TRX_PayloadHeader_SunFSK *)txMdrPacket)->newPhyId = 0U;
    }
    else if(pCmdMdrTxPacket->params.tx.modem == TRX_RadioCommand_Modem_OFDM)
    {
        ((TRX_PayloadHeader_SunOFDM *)txMdrPacket)->length = TX_PAYLOAD_LENGTH; // This length excludes the header
        ((TRX_PayloadHeader_SunOFDM *)txMdrPacket)->modulation = TRX_PayloadHeader_Modulation_OFDM;
        ((TRX_PayloadHeader_SunOFDM *)txMdrPacket)->rate = MDR_PACKET_RATE;
        ((TRX_PayloadHeader_SunOFDM *)txMdrPacket)->scrambler = 0U;
        ((TRX_PayloadHeader_SunOFDM *)txMdrPacket)->newPhyId = 0U;
    }
    else
    {
        /* Unsupported modem */
        while(1);
    }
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

static void setupMdrTxWithCca(TRX_Host_Handle handle, MDR_CCA_cmds *pCmds)
{
    TRX_Host_Status status;

    // MDR mapping table of the selected region (see the region selection above)
    const TRX_WisunMdrMappingTable *map = MDR_MAPPING_TABLE;

    /* Config for the MDR header */
    int16_t mdrHeaderChannelPlanId = getCurrentMdrHeaderChannelPlanId();
    int32_t mdrHeaderTxFrequency = WISUN_REGION_FN(get_wisun_frequency_from_channel)(mdrHeaderChannelPlanId, MDR_HEADER_CHANNEL);

    /* Config for the MDR packet */
    uint8_t mdrPacketIdx = getMdrPacketIdx(map);
    int16_t mdrPacketChannelPlanId = getMdrPacketChannelPlanId(map, mdrPacketIdx);
    uint32_t mdrPacketTxFrequency = getMdrPacketTxFrequency(mdrPacketChannelPlanId, mdrHeaderTxFrequency);
    int32_t mdrPacketDeltaTxFrequency = (int32_t)(mdrPacketTxFrequency - mdrHeaderTxFrequency); // The frequency of the MDR packet is
                                                                                                // given as a delta from the mdrHeaderTxFrequency to avoid
                                                                                                // having to calibrate

    /* Set up the CS and TX commands */
    const TRX_WisunMdrMapping_Entry *entry = (const TRX_WisunMdrMapping_Entry *)&map->mappingTable[mdrPacketIdx];
    uint16_t newPhyId = entry->mdrByte;
    setupCmdMdrCsHdr(&(pCmds->cmdCsMdrHeader), mdrHeaderTxFrequency);
    setupCmdMdrTxHdr(&(pCmds->cmdTxMdrHeader), newPhyId);
    setupCmdMdrCsPacket(&(pCmds->cmdCsMdrPacket), mdrPacketDeltaTxFrequency);
    setupCmdMdrTxPacket(&(pCmds->cmdTxMdrPacket), mdrPacketDeltaTxFrequency);

    /* Store the commands on the TRX */
    status = TRX_Host_storeCmds(handle,
                                (TRX_Request_CommandStore *)pCmds,
                                4U,
                                NULL,
                                csTxCallback,
                                TRX_EventCmdStatus | TRX_EventFinalCmdStatus | TRX_EventCmdStoreComplete | TRX_EventCmdSubmitComplete);
    while(TRX_Host_Success != status);
    SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

    /*
     * Store the MDR header once. Stream_Retention_Flush_Never keeps it on the TRX
     * so it is sent again every time the command chain is submitted.
     */
    status = TRX_Host_storeStream(handle,
                                  MDR_HEADER_STREAM_ID,
                                  txMdrHeader,
                                  sizeof(txMdrHeader),
                                  Stream_Retention_Flush_Never,
                                  csTxCallback,
                                  TRX_EventStreamStoreComplete);
    while(TRX_Host_Success != status);
    SemaphoreP_pend(streamStoreCompleteSem, SemaphoreP_WAIT_FOREVER);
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
        /* From calling TRX_Host_storeDeviceConfig */
        SemaphoreP_post(deviceConfigStoreCompleteSem);
    }

    if(TRX_EventDeviceConfigPersistComplete & events)
    {
        /* From calling TRX_Host_persistDeviceConfig */
        SemaphoreP_post(deviceConfigStoreCompleteSem);
    }
}

/**
 * @brief Callback for handling various events generated due to the MDR CS and TX commands
 *
 * This callback is registered when storing the commands (TRX_Host_storeCmds) and the streams (TRX_Host_storeStream) on the TRX.
 *
 * @note The infinite loops below are placeholders for error recovery logic.
 *       The error handling recommendations are provided in the comments.
 */
static void csTxCallback(TRX_Host_Handle handle, uintptr_t pCmdOrData,
                         TRX_Request *request, uint64_t events, uintptr_t arg)
{
    /* Handle status error event - occurs when an operation fails */
    if(TRX_EventLastStatusError & events)
    {
        /* An error occurred during command or stream store operation. */
        TRX_Request_LastStatus *pLastStatus = (TRX_Request_LastStatus *)request;

        if (pLastStatus->status == TRX_STATUS_INVALID_PARAM)
        {
           /* Causes for the error:
            *   Invalid slot provided. The slot might be out of range.
            *   Using TRX_TxPa_Low for an OFDM phy.
            *   Invalid TX power or CS setting.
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

    /* Handle command status event - occurs when each command in the chain finishes */
    if(TRX_EventCmdStatus & events)
    {
        TRX_Request_CommandStatus *pCmdStatusRequest = (TRX_Request_CommandStatus *)request;
        TRX_CommandStatus cmdStatus = pCmdStatusRequest->status;

        if((CMD_CS_MDR_HEADER_SLOT == pCmdStatusRequest->slot) || (CMD_CS_MDR_PACKET_SLOT == pCmdStatusRequest->slot))
        {
            /* CS command. The chain continues on channel idle and stops on channel busy */
            if(TRX_CommandStatus_ChannelBusy == cmdStatus)
            {
                cntChannelBusy++;
            }
            else if(TRX_CommandStatus_ChannelIdle != cmdStatus)
            {
                /* CS command exited unexpectedly. Possible reasons:
                 * - TRX_CommandStatus_GracefulStopApi: Stopped via API call
                 * - TRX_CommandStatus_HardStopApi: Hard stopped via API
                 * - TRX_CommandStatus_Error_Param: Invalid CS parameters
                 */
                while(1);
            }
        }
        else
        {
            /* TX command */
            if(TRX_CommandStatus_Finished != cmdStatus)
            {
                /* TX command exited unexpectedly. Possible reasons:
                 * - TRX_CommandStatus_GracefulStopApi: Stopped via API call
                 * - TRX_CommandStatus_HardStopApi: Hard stopped via API
                 * - TRX_CommandStatus_Error_MissingTxBuffer: No stream stored for the command
                 *
                 * In a typical application, you would handle these errors appropriately,
                 * such as retrying the transmission or logging the error.
                 */
                while(1);
            }

            if(CMD_TX_MDR_PACKET_SLOT == pCmdStatusRequest->slot)
            {
                cntTxPackets++;
            }
        }
    }

    /*
     * Handle final command status event - occurs when the last command in the chain finishes.
     * This is the MDR packet TX, or a CS command if the channel was busy.
     */
    if(TRX_EventFinalCmdStatus & events)
    {
        SemaphoreP_post(finalCmdStatusSem);
    }

    /* Handle command store complete event - occurs when commands are stored on TRX (TRX_Host_storeCmds) */
    if(TRX_EventCmdStoreComplete & events)
    {
        SemaphoreP_post(cmdStoreCompleteSem);
    }

    /* Handle stream store complete event - occurs when packet data is stored on TRX (TRX_Host_storeStream) */
    if(TRX_EventStreamStoreComplete & events)
    {
        SemaphoreP_post(streamStoreCompleteSem);
    }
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

    /* Initialize the stream store complete semaphore */
    SemaphoreP_Params semParamsStreamStoreComplete;
    SemaphoreP_Params_init(&semParamsStreamStoreComplete);
    streamStoreCompleteSem = SemaphoreP_create(0, &semParamsStreamStoreComplete);

    /* Initialize the final command status semaphore */
    SemaphoreP_Params semParamsFinalCmdStatus;
    SemaphoreP_Params_init(&semParamsFinalCmdStatus);
    finalCmdStatusSem = SemaphoreP_create(0, &semParamsFinalCmdStatus);

    /* Init the RF driver */
    TRX_Host_Params params = {
        .bitRate = PLATFORM_DEFAULT_SPI_BITRATE,
        .generalCb = generalCallback,
        .arg = (uintptr_t)NULL
    };

    TRX_Host_Handle trxHostHandle = TRX_Host_open(&params);

    /* Store the device configuration (DIOs, clock, power mode, RF mode) */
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
    //--------------------------------------------------------------------------

    /* Store the CS and TX commands and the MDR header */
    MDR_CCA_cmds cmds;
    setupMdrTxWithCca(trxHostHandle, &cmds);

    /* Create the payload. Bytes 4 and 5 hold the sequence number */
    uint8_t i;
    for(i = 6U; i < TX_PACKET_LENGTH; i++)
    {
        txMdrPacket[i] = i - 5U;
    }

    /* Infinite loop transmitting one MDR packet every PACKET_INTERVAL */
    while(1)
    {
        /* Update the sequence number */
        txMdrPacket[4U] = (uint8_t)(sequenceNumber >> 8U);
        txMdrPacket[5U] = (uint8_t)(sequenceNumber++);

        /* Load the MDR packet. It is flushed from the TRX once loaded into the radio */
        status = TRX_Host_storeStream(trxHostHandle,
                                      MDR_PACKET_STREAM_ID,
                                      txMdrPacket,
                                      sizeof(txMdrPacket),
                                      Stream_Retention_Flush_Streaming,
                                      csTxCallback,
                                      TRX_EventStreamStoreComplete);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(streamStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

        /* Submit the command chain to the radio (MDR header CS is the first command) */
        uint32_t cntTxPacketsBefore = cntTxPackets;
        status = TRX_Host_submitCmd(trxHostHandle, CMD_CS_MDR_HEADER_SLOT);
        while(TRX_Host_Success != status);

        /* Wait for the chain to finish (MDR packet sent or channel busy) */
        SemaphoreP_pend(finalCmdStatusSem, SemaphoreP_WAIT_FOREVER);

        /* Toggle the LED only if the MDR packet was sent, not when CS found the channel busy */
        if(cntTxPackets != cntTxPacketsBefore)
        {
            GPIO_toggle(CONFIG_GPIO_GLED);
        }

        /* Wait for packet interval */
        usleep(PACKET_INTERVAL);
    }
}
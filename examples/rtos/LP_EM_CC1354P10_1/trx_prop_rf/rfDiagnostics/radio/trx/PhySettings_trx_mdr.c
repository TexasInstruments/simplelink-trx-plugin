/*
 * Copyright (c) 2015-2022, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
/* Includes Files */
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "PhySettings_trx_mdr.h"
#include <ti/trx/TRX.h>

#include "wisun/wisun_delta_tables_NA_hash.h"
#include "wisun/wisun_delta_tables_JP_hash.h"
#include "wisun/wisun_delta_tables_EU1_hash.h"

const uint8_t PhySettings_Trx_numSupportedMdrPhys = (sizeof(PhySettings_Trx_supportedMdrPhys) - sizeof(uint32_t))/sizeof(PhySettings_Trx_MdrRfEntry);

PhySettings_Trx_MdrRfSetting PhySettings_Trx_supportedMdrPhys = {
    .rfConfig = {
        .pointer                        = ((uint8_t *)LRF_mainRegConfig),
        .hash                           = LRF_mainRegConfig_HASH,
        .rfMode                         = TRX_RF_MODE,
        .rfConfigId                     = 1,
    },
    .mappingTable = &TRX_wisunMdrMappingTable,
    .phys = {
        {
            .phyIndex                   = PhySettings_Trx_MDRPHY_0,
            .modem                      = TRX_RadioCommand_Modem_FSK,
            .header.fsk.fcs_mode        = 0, // CRC32
            .header.fsk.whitening       = 1, // Enabled
            .phyName                    = {"PHY 0: WiSUN Mode #2b"},
            .optionMask                 = TRX_PHY_FEATURE_FSK_MODE_2B,
            .loadDeltaTable             = true,
            .minChannel                 = 4,
            .maxChannel                 = 17,
            .csRSSIOverridePerRegion    = {0,-87,-80,-83}, // Indexed by region
            .csWindowSamplesPerRegion   = {0,5,5,5}, // Indexed by region
            .csCountSamplesPerRegion    = {0,5,5,5}, // Indexed by region
        },
        {
            .phyIndex                   = PhySettings_Trx_MDRPHY_1,
            .modem                      = TRX_RadioCommand_Modem_FSK,
            .header.fsk.fcs_mode        = 0, // CRC32
            .header.fsk.whitening       = 1, // Enabled
            .phyName                    = {"PHY 1: WiSUN Mode #4b"},
            .optionMask                 = TRX_PHY_FEATURE_FSK_MODE_4B,
            .loadDeltaTable             = true,
            .minChannel                 = 3,
            .maxChannel                 = 11,
            .csRSSIOverridePerRegion    = {0,-83,-80,-83}, // Indexed by region
            .csWindowSamplesPerRegion   = {0,5,5,5}, // Indexed by region
            .csCountSamplesPerRegion    = {0,5,5,5}, // Indexed by region
        },
#ifndef RADIO_NO_OFDM
        {
            .phyIndex                   = PhySettings_Trx_MDRPHY_2,
            .modem                      = TRX_RadioCommand_Modem_OFDM,
            .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS3,
            .header.ofdm.scrambler      = 0U,
            .phyName                    = {"PHY 2: OFDM WiSUN Option 2 MCS 3"},
            .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_2,
            .loadDeltaTable             = false,
            .minChannel                 = 2,
            .maxChannel                 = 8,
            .csRSSIOverridePerRegion    = {0,
                                           TRX_CarrierSenseRSSI_UsePHY,
                                           -80,
                                           TRX_CarrierSenseRSSI_UsePHY}, // Indexed by region
            .csWindowSamplesPerRegion   = {0,3,3,3}, // Indexed by region
            .csCountSamplesPerRegion    = {0,3,3,3}, // Indexed by region
        },
        {
            .phyIndex                   = PhySettings_Trx_MDRPHY_3,
            .modem                      = TRX_RadioCommand_Modem_OFDM,
            .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS6,
            .header.ofdm.scrambler      = 0U,
            .phyName                    = {"PHY 3: OFDM WiSUN Option 2 MCS 6"},
            .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_2,
            .loadDeltaTable             = false,
            .minChannel                 = 2,
            .maxChannel                 = 8,
            .csRSSIOverridePerRegion    = {0,
                                           TRX_CarrierSenseRSSI_UsePHY,
                                           -80,
                                           TRX_CarrierSenseRSSI_UsePHY}, // Indexed by region
            .csWindowSamplesPerRegion   = {0,3,3,3}, // Indexed by region
            .csCountSamplesPerRegion    = {0,3,3,3}, // Indexed by region
        },
        {
            .phyIndex                   = PhySettings_Trx_MDRPHY_4,
            .modem                      = TRX_RadioCommand_Modem_OFDM,
            .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS4,
            .header.ofdm.scrambler      = 0U,
            .phyName                    = {"PHY 4: OFDM WiSUN Option 3 MCS 4"},
            .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_3MCS16,
            .loadDeltaTable             = false,
            .minChannel                 = 4,
            .maxChannel                 = 17,
            .csRSSIOverridePerRegion    = {0,
                                           TRX_CarrierSenseRSSI_UsePHY,
                                           -80,
                                           TRX_CarrierSenseRSSI_UsePHY}, // Indexed by region
            .csWindowSamplesPerRegion   = {0,3,3,3}, // Indexed by region
            .csCountSamplesPerRegion    = {0,3,3,3}, // Indexed by region
        },
        {
            .phyIndex                   = PhySettings_Trx_MDRPHY_5,
            .modem                      = TRX_RadioCommand_Modem_OFDM,
            .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS6,
            .header.ofdm.scrambler      = 0U,
            .phyName                    = {"PHY 5: OFDM WiSUN Option 3 MCS 6"},
            .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_3MCS16,
            .loadDeltaTable             = false,
            .minChannel                 = 4,
            .maxChannel                 = 17,
            .csRSSIOverridePerRegion    = {0,
                                           TRX_CarrierSenseRSSI_UsePHY,
                                           -80,
                                           TRX_CarrierSenseRSSI_UsePHY}, // Indexed by region
            .csWindowSamplesPerRegion   = {0,3,3,3}, // Indexed by region
            .csCountSamplesPerRegion    = {0,3,3,3}, // Indexed by region
        },
        {
            .phyIndex                   = PhySettings_Trx_MDRPHY_6,
            .modem                      = TRX_RadioCommand_Modem_OFDM,
            .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS4,
            .header.ofdm.scrambler      = 0U,
            .phyName                    = {"PHY 6: OFDM WiSUN Option 4 MCS 4"},
            .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_4MCS26,
            .loadDeltaTable             = false,
            .minChannel                 = 9,
            .maxChannel                 = 37,
            .csRSSIOverridePerRegion    = {0,
                                           TRX_CarrierSenseRSSI_UsePHY,
                                           -80,
                                           TRX_CarrierSenseRSSI_UsePHY}, // Indexed by region
            .csWindowSamplesPerRegion   = {0,3,3,3}, // Indexed by region
            .csCountSamplesPerRegion    = {0,3,3,3}, // Indexed by region
        },
        {
            .phyIndex                   = PhySettings_Trx_MDRPHY_7,
            .modem                      = TRX_RadioCommand_Modem_OFDM,
            .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS6,
            .header.ofdm.scrambler      = 0U,
            .phyName                    = {"PHY 7: OFDM WiSUN Option 4 MCS 6"},
            .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_4MCS26,
            .loadDeltaTable             = false,
            .minChannel                 = 9,
            .maxChannel                 = 37,
            .csRSSIOverridePerRegion    = {0,
                                           TRX_CarrierSenseRSSI_UsePHY,
                                           -80,
                                           TRX_CarrierSenseRSSI_UsePHY}, // Indexed by region
            .csWindowSamplesPerRegion   = {0,3,3,3}, // Indexed by region
            .csCountSamplesPerRegion    = {0,3,3,3}, // Indexed by region
        }
#endif
    }
};

PhySettings_Trx_MdrRegionSetting PhySettings_Trx_supportedMdrRegions[] =
{
    {
        // Region 0 is MDR Disabled. Leave these as NULL or 0!
        .getChannelPlanId = NULL,
        .getChannelFromFreq = NULL,
        .getDeltaTable = NULL,
        .getDeltaTableHash = NULL,
        .getBaseIndex = NULL,
        .getFreqFromChan = NULL,
    },
    {
        // Region 1 is MDR NA
        .getChannelPlanId = &(get_wisun_channelPlanId_from_channelPlanIdIdx_NA),
        .getChannelFromFreq = &(get_wisun_channel_from_frequency_NA),
        .getDeltaTable = &(get_wisun_delta_table_NA),
        .getDeltaTableHash = &(get_wisun_delta_table_hash_NA),
        .getBaseIndex = &(get_wisun_delta_table_baseindex_NA),
        .getFreqFromChan = &(get_wisun_frequency_from_channel_NA),
    },
    {
        // Region 2 is MDR JP
        .getChannelPlanId = &(get_wisun_channelPlanId_from_channelPlanIdIdx_JP),
        .getChannelFromFreq = &(get_wisun_channel_from_frequency_JP),
        .getDeltaTable = &(get_wisun_delta_table_JP),
        .getDeltaTableHash = &(get_wisun_delta_table_hash_JP),
        .getBaseIndex = &(get_wisun_delta_table_baseindex_JP),
        .getFreqFromChan = &(get_wisun_frequency_from_channel_JP),
    },
    {
        // Region 3 is MDR EU1
        .getChannelPlanId = &(get_wisun_channelPlanId_from_channelPlanIdIdx_EU1),
        .getChannelFromFreq = &(get_wisun_channel_from_frequency_EU1),
        .getDeltaTable = &(get_wisun_delta_table_EU1),
        .getDeltaTableHash = &(get_wisun_delta_table_hash_EU1),
        .getBaseIndex = &(get_wisun_delta_table_baseindex_EU1),
        .getFreqFromChan = &(get_wisun_frequency_from_channel_EU1),
    },
};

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
#include "PhySettings_trx.h"
#include <stdint.h>
#include <ti/trx/TRX.h>

#define RF_CONFIG_2GFSK50KBPS_ID           2
#define RF_CONFIG_2GFSK38P4KBPS_ID         3
#define RF_CONFIG_2GFSK9P6KBPS_ID          4
#define RF_CONFIG_GENERAL_PURPOSE_GFSK_ID  5
#define RF_CONFIG_2GFSK50KBPS_LP_ID        6
#define RF_CONFIG_SUNOQPSK_ID              7
#define RF_CONFIG_OFDMLR_8P33KSPS_ID       8
#define RF_CONFIG_OFDMLR_16P67KSPS_ID      9
#define RF_CONFIG_OFDMLR_66P67KSPS_ID      10
#define RF_CONFIG_XLR_20KSPS_ID            11
/* Add a RF_CONFIG_<NAME>_ID define here for each new rcl_settings header, e.g.:
 * #define RF_CONFIG_MYPHY_ID              12
 * The ID should be in the range 2-14, as 0, 1, and 15 are reserved. An ID may be reused if needed;
 * if so, the NV area will be erased when swapping between settings using the same ID.
 * To avoid frequent erasing, IDs should not be shared between settings typically used in the same run.
 * ID 14 may be in use if a MDR is used with a large frequency table. It can still be re-used for 
 * non-WISUN PHYs.
 */

PhySettings_Trx_RfSetting PhySettings_Trx_supportedPhys[] =
{
    /* FSK PHYS */
    {
        .phyIndex                   = PhySettings_Trx_PHY_0,
        .modem                      = TRX_RadioCommand_Modem_FSK,
        .header.fsk.fcs_mode        = 0, // CRC32
        .header.fsk.whitening       = 1, // Enabled
        .phyName                    = {"PHY 0: WiSUN Mode #2b"},
        .packetType                 = PhySettings_SunFSKPacket,
        .optionMask                 = TRX_PHY_FEATURE_FSK_MODE_2B,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_1,
        .modem                      = TRX_RadioCommand_Modem_FSK,
        .header.fsk.fcs_mode        = 0, // CRC32
        .header.fsk.whitening       = 1, // Enabled
        .phyName                    = {"PHY 1: WiSUN Mode #4b"},
        .packetType                 = PhySettings_SunFSKPacket,
        .optionMask                 = TRX_PHY_FEATURE_FSK_MODE_4B,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
    /* OFDM PHYS */
#ifndef RADIO_NO_OFDM
    {
        .phyIndex                   = PhySettings_Trx_PHY_2,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS6,
        .header.ofdm.scrambler      = 0U,
        .phyName                    = {"PHY 2: OFDM WiSUN Option 1 MCS 6 (CC1407 only)"},
        .packetType                 = PhySettings_SunOFDMPacket,
        .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_1,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_3,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS3,
        .header.ofdm.scrambler      = 0U,
        .phyName                    = {"PHY 3: OFDM WiSUN Option 2 MCS 3 (CC1407 only)"},
        .packetType                 = PhySettings_SunOFDMPacket,
        .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_2,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_4,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS4,
        .header.ofdm.scrambler      = 0U,
        .phyName                    = {"PHY 4: OFDM WiSUN Option 2 MCS 4 (CC1407 only)"},
        .packetType                 = PhySettings_SunOFDMPacket,
        .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_2,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_5,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS5,
        .header.ofdm.scrambler      = 0U,
        .phyName                    = {"PHY 5: OFDM WiSUN Option 2 MCS 5 (CC1407 only)"},
        .packetType                 = PhySettings_SunOFDMPacket,
        .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_2,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_6,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS6,
        .header.ofdm.scrambler      = 0U,
        .phyName                    = {"PHY 6: OFDM WiSUN Option 2 MCS 6 (CC1407 only)"},
        .packetType                 = PhySettings_SunOFDMPacket,
        .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_2,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_7,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS4,
        .header.ofdm.scrambler      = 0U,
        .phyName                    = {"PHY 7: OFDM WiSUN Option 3 MCS 4 (CC1407 only)"},
        .packetType                 = PhySettings_SunOFDMPacket,
        .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_3MCS16,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_8,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS5,
        .header.ofdm.scrambler      = 0U,
        .phyName                    = {"PHY 8: OFDM WiSUN Option 3 MCS 5 (CC1407 only)"},
        .packetType                 = PhySettings_SunOFDMPacket,
        .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_3MCS16,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_9,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS6,
        .header.ofdm.scrambler      = 0U,
        .phyName                    = {"PHY 9: OFDM WiSUN Option 3 MCS 6 (CC1407 only)"},
        .packetType                 = PhySettings_SunOFDMPacket,
        .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_3MCS16,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_10,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS4,
        .header.ofdm.scrambler      = 0U,
        .phyName                    = {"PHY 10: OFDM WiSUN Option 4 MCS 4 (CC1407 only)"},
        .packetType                 = PhySettings_SunOFDMPacket,
        .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_4MCS26,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_11,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS5,
        .header.ofdm.scrambler      = 0U,
        .phyName                    = {"PHY 11: OFDM WiSUN Option 4 MCS 5 (CC1407 only)"},
        .packetType                 = PhySettings_SunOFDMPacket,
        .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_4MCS26,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_12,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_SunOFDM_Rate_MCS6,
        .header.ofdm.scrambler      = 0U,
        .phyName                    = {"PHY 12: OFDM WiSUN Option 4 MCS 6 (CC1407 only)"},
        .packetType                 = PhySettings_SunOFDMPacket,
        .optionMask                 = TRX_PHY_FEATURE_OFDM_OPTION_4MCS26,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
#else
    /* Fill the removed places with zeros */
    {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0}, {0},
#endif
    /* GENFSK PHYs */
    {
        .phyIndex                   = PhySettings_Trx_PHY_13,
        .modem                      = TRX_RadioCommand_Modem_FSK,
        .header.fsk.fcs_mode        = 0, // not used
        .header.fsk.whitening       = 0, // not used
        .phyName                    = {"PHY 13: 50 kbps 25 kHz deviation 2-GFSK High performance"},
        .packetType                 = PhySettings_PropPacket,
        .optionMask                 = TRX_PHY_FEATURE_WHITENING_DISABLED_2GFSK50KBPS,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig_2gfsk50kbps),
            .hash                       = LRF_mainRegConfig_2gfsk50kbps_HASH,
            .rfMode                     = TRX_RF_MODE_2GFSK50KBPS,
            .rfConfigId                 = RF_CONFIG_2GFSK50KBPS_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_14,
        .modem                      = TRX_RadioCommand_Modem_FSK,
        .header.fsk.fcs_mode        = 0, // not used
        .header.fsk.whitening       = 0, // not used
        .phyName                    = {"PHY 14: 38.4 kbps 19.775 kHz deviation 2-GFSK"},
        .packetType                 = PhySettings_PropPacket,
        .optionMask                 = TRX_PHY_FEATURE_WHITENING_DISABLED_2GFSK38P4KBPS,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig_2gfsk38p4kbps),
            .hash                       = LRF_mainRegConfig_2gfsk38p4kbps_HASH,
            .rfMode                     = TRX_RF_MODE_2GFSK38P4KBPS,
            .rfConfigId                 = RF_CONFIG_2GFSK38P4KBPS_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_15,
        .modem                      = TRX_RadioCommand_Modem_FSK,
        .header.fsk.fcs_mode        = 0, // not used
        .header.fsk.whitening       = 0, // not used
        .phyName                    = {"PHY 15: 9.6 kbps 2.4 kHz deviation 2-GFSK (CC1407 and CC1404 only)"},
        .packetType                 = PhySettings_PropPacket,
        .optionMask                 = TRX_PHY_FEATURE_WHITENING_DISABLED_2GFSK9P6KBPS,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig_2gfsk9p6kbps),
            .hash                       = LRF_mainRegConfig_2gfsk9p6kbps_HASH,
            .rfMode                     = TRX_RF_MODE_2GFSK9P6KBPS,
            .rfConfigId                 = RF_CONFIG_2GFSK9P6KBPS_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_16,
        .modem                      = TRX_RadioCommand_Modem_FSK,
        .header.fsk.fcs_mode        = 0, // not used
        .header.fsk.whitening       = 0, // not used
        .phyName                    = {"PHY 16: General Purpose GFSK PHY"},
        .packetType                 = PhySettings_PropPacket,
        .optionMask                 = TRX_PHY_FEATURE_WHITENING_DISABLED_GENERAL_PURPOSE_GFSK,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig_generalPurposeGfsk),
            .hash                       = LRF_mainRegConfig_generalPurposeGfsk_HASH,
            .rfMode                     = TRX_RF_MODE_GENERAL_PURPOSE_GFSK,
            .rfConfigId                 = RF_CONFIG_GENERAL_PURPOSE_GFSK_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_17,
        .modem                      = TRX_RadioCommand_Modem_FSK,
        .header.fsk.fcs_mode        = 0, // not used
        .header.fsk.whitening       = 0, // not used
        .phyName                    = {"PHY 17: 50 kbps 25kHz deviation 2-GFSK Low Power "},
        .packetType                 = PhySettings_PropPacket,
        .optionMask                 = TRX_PHY_FEATURE_WHITENING_DISABLED_2GFSK50KBPS_LP,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig_2gfsk50kbpsLp),
            .hash                       = LRF_mainRegConfig_2gfsk50kbpsLp_HASH,
            .rfMode                     = TRX_RF_MODE_2GFSK50KBPS_LP,
            .rfConfigId                 = RF_CONFIG_2GFSK50KBPS_LP_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_18,
        .modem                      = TRX_RadioCommand_Modem_OQPSK,
        .header.fsk.fcs_mode        = 0, // not used
        .header.fsk.whitening       = 0, // not used
        .phyName                    = {"PHY 18: SUN OQPSK PHY RATE MODE 3 (50 kbps) (CC1407 and CC1404 only)"},
        .packetType                 = PhySettings_SunOQPSKPacket,
        .optionMask                 = 0,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig_sunoqpsk),
            .hash                       = LRF_mainRegConfig_sunoqpsk_HASH,
            .rfMode                     = TRX_RF_MODE_SUNOQPSK,
            .rfConfigId                 = RF_CONFIG_SUNOQPSK_ID,
        },
    },
#ifndef RADIO_NO_OFDM
    {
        .phyIndex                   = PhySettings_Trx_PHY_19,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_LrOFDM_Rate_DSSS6,
        .header.ofdm.scrambler      = 0U, // not used
        .phyName                    = {"PHY 19: OFDM-LR (8.33 ksps, DSSS=(6,1)) (CC1407 only)"},
        .packetType                 = PhySettings_OFDMLRPacket,
        .optionMask                 = 0,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig_ofdmlr8p33ksps),
            .hash                       = LRF_mainRegConfig_ofdmlr8p33ksps_HASH,
            .rfMode                     = TRX_RF_MODE_OFDMLR_8P33KSPS,
            .rfConfigId                 = RF_CONFIG_OFDMLR_8P33KSPS_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_20,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_LrOFDM_Rate_DSSS6,
        .header.ofdm.scrambler      = 0U, // not used
        .phyName                    = {"PHY 20: OFDM-LR (16.67 ksps, DSSS=(6,1)) (CC1407 only)"},
        .packetType                 = PhySettings_OFDMLRPacket,
        .optionMask                 = 0,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig_ofdmlr16p67ksps),
            .hash                       = LRF_mainRegConfig_ofdmlr16p67ksps_HASH,
            .rfMode                     = TRX_RF_MODE_OFDMLR_16P67KSPS,
            .rfConfigId                 = RF_CONFIG_OFDMLR_16P67KSPS_ID,
        },
    },
    {
        .phyIndex                   = PhySettings_Trx_PHY_21,
        .modem                      = TRX_RadioCommand_Modem_OFDM,
        .header.ofdm.rate           = TRX_PayloadHeader_LrOFDM_Rate_DSSS2,
        .header.ofdm.scrambler      = 0U, // not used
        .phyName                    = {"PHY 21: OFDM-LR (66.67 ksps, DSSS=(2,1)) (CC1407 only)"},
        .packetType                 = PhySettings_OFDMLRPacket,
        .optionMask                 = 0,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig_ofdmlr66p67ksps),
            .hash                       = LRF_mainRegConfig_ofdmlr66p67ksps_HASH,
            .rfMode                     = TRX_RF_MODE_OFDMLR_66P67KSPS,
            .rfConfigId                 = RF_CONFIG_OFDMLR_66P67KSPS_ID,
        },
    },
#else
    /* Fill the removed places with zeros */
    {0}, {0}, {0},
#endif
    /* XLR PHY */
    {
        .phyIndex                   = PhySettings_Trx_PHY_22,
        .modem                      = TRX_RadioCommand_Modem_FSK,
        .header.fsk.fcs_mode        = 0, // not used
        .header.fsk.whitening       = 0, // not used
        .phyName                    = {"PHY 22: XLR 20KSPS (DSSS 2)"},
        .packetType                 = PhySettings_PropPacket,
        .optionMask                 = TRX_PHY_FEATURE_DSSS_2_XLR_20KSPS,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig_xlr20ksps),
            .hash                       = LRF_mainRegConfig_xlr20ksps_HASH,
            .rfMode                     = TRX_RF_MODE_XLR_20KSPS,
            .rfConfigId                 = RF_CONFIG_XLR_20KSPS_ID,
        },
    },
    /* ------------------------------ EXAMPLE STRUCT ------------------------------
     * Copy this block, uncomment it, and edit the fields to add a new PHY. Each
     * field:
     *   .phyIndex             : the enum value added in PhySettings_trx.h. Must be
     *                           unique and must match this entry's position when
     *                           indexed as PhySettings_Trx_supportedPhys[index].
     *   .modem                : TRX_RadioCommand_Modem_FSK / _OQPSK / _OFDM .
     *                           If you introduce a modem not already handled,
     *                           extend composePayload() in radio_trx.c (and, if the
     *                           over-the-air header differs, the callbacks there).
     *   .header               : payload-header fields for this modem (fsk / ofdm
     *                           union member). Ignored for modems that don't
     *                           use it.
     *   .phyName              : string shown by the ATPPN? command / PHY list.
     *   .packetType           : packet type to assume for RX or TC
     *   .optionMask           : TRX_PHY_FEATURE_* option bits from the matching
     *                           rcl_settings header (0 if none).
     *   .rfConfig.pointer     : ((uint8_t *)LRF_mainRegConfig_<name>), pointer to the
     *                           rcl_settings blob this PHY loads onto the radio.
     *   .rfConfig.hash        : LRF_mainRegConfig_<name>_HASH; hash of the rcl_settings
     *                           blob, used to verify integrity
     *   .rfConfig.rfMode      : TRX_RF_MODE_<NAME>, RF mode this PHY uses
     *   .rfConfig.rfConfigId  : RF_CONFIG_<NAME>_ID; id used to identify this RF
     *                            configuration; set above
     * ----------------------------------------------------------------------------
     */
    /*
    {
        .phyIndex                   = PhySettings_Trx_PHY_23,
        .modem                      = TRX_RadioCommand_Modem_FSK,
        .header.fsk.fcs_mode        = 0, // CRC32
        .header.fsk.whitening       = 1, // Enabled
        .phyName                    = {"PHY 23: WiSUN Mode 5"},
        .packetType                 = PhySettings_SunFskPacket,
        .optionMask                 = TRX_PHY_FEATURE_FSK_MODE_5,
        .rfConfig                   = {
            .pointer                    = ((uint8_t *)LRF_mainRegConfig),
            .hash                       = LRF_mainRegConfig_HASH,
            .rfMode                     = TRX_RF_MODE,
            .rfConfigId                 = RF_CONFIG_WISUN_ID,
        },
    },
    */
};

const uint8_t PhySettings_Trx_numSupportedPhys = sizeof(PhySettings_Trx_supportedPhys)/sizeof(PhySettings_Trx_RfSetting);

// SETTINGS FOR PHY BASED ON RADIO CONTROL LAYER (SOURCE FILE)
//
//
// CODE EXPORT INFORMATION
// This file is generated
//
// Tool name                                 SmartRF Studio 8
// Tool version                              Use v1.5.0.XX to modify the settings
//
//
// WORKSPACE INFORMATION
//
// Workspace file                            tempws_BP_CC140XP_X_FE
// Device                                    CC1407P
//     Package                               QFN40 5x5 RKP
//     Revision(s)                           A (1.0)
// SDK                                       SimpleLink CC140X PHY Settings shipped with v1.5.0.XX
// Board                                     BP-CC140XP-X-FE
// PHY                                       779 - 930 MHz - Dual protocol SUN OFDM / 2-GFSK - Option 3 / 50 kbps, 25 kHz dev
//     State                                 Characterized
// PHY abbreviation                          dualrx_sun_ofdm_o3_2gfsk50kbps
//
//
// PHY PROPERTIES
//
// Dual protocol PHY overview:
//     PHY 0                                 SUN OFDM, Option 3 
//     PHY 1                                 2-GFSK, 50 kbps, 25 kHz dev 
// Common run-time properties:
//     SUN OFDM Frequency                    915.00000 MHz
//     GFSK Frequency                        915.00000 MHz
//     2-GFSK/Unmod. TX output power         22.0 dBm (high output PA)
//     SUN OFDM TX output power              16.0 dBm (high output PA)
// PHY 0: SUN OFDM\Run-time properties:
//     OFDM option                           3, MCS1-6
//     Modulation Coding Scheme in TX        MCS6
//         Data rate                         600 kbps
// PHY 1: 2-GFSK\Start of packet:
//     Transmit start of packet              Enabled
//     Preamble count                        4 bytes
//     Preamble bit pattern                  10101010...
//     Synchronization word length           32 bits
//     Synchronization word                  0x930B51DE 
// PHY 1: 2-GFSK\Start of packet detection: WaveMatch:
//     Preamble margin                       8 
//     Synchronization word margin           8 
// PHY 1: 2-GFSK\Packet format:
//     Header length                         1 bytes
//     Packet/payload length                 Variable, 8-bit length field
//     Length field position in header       Bit 0 (MSBit of first byte)
//     Maximum payload length in RX          0 bytes
//     Header byte bit order                 Most significant bit first
//     Payload byte bit order                Most significant bit first
// PHY 1: 2-GFSK\End of packet:
//     Cyclic redundancy check (CRC) type    16-bit, CC1101 compatible
//     CRC includes packet header            Enabled

#include "rcl_settings_dualrx_sun_ofdm_o3_2gfsk50kbps.h"


// Configuration: FRONTEND
const uint32_t LRF_frontendRegConfig_dualrxSunOfdmO32gfsk50kbps[] =
{
    0x00008087,    // 1 segment(s), total length = 135
    0x00000086,    // Segment length = 134
    0x00249024,    //     Data structure 32-bit no-copy region (pointer byte position = 36, count = 37)
    0x00000024,    //         TRX_paTable : numEntries
    0x001603C4,    //         TRX_paTable : powerTable
    0x101403D8,    //         TRX_paTable : -
    0x101603DA,    //         TRX_paTable : -
    0x101803DC,    //         TRX_paTable : -
    0x101B03DE,    //         TRX_paTable : -
    0x105503E0,    //         TRX_paTable : -
    0x105803E2,    //         TRX_paTable : -
    0x105A03E4,    //         TRX_paTable : -
    0x105D03E6,    //         TRX_paTable : -
    0x106003E8,    //         TRX_paTable : -
    0x106403EA,    //         TRX_paTable : -
    0x106803EC,    //         TRX_paTable : -
    0x12940BEE,    //         TRX_paTable : -
    0x12970BF0,    //         TRX_paTable : -
    0x142107F2,    //         TRX_paTable : -
    0x142507F4,    //         TRX_paTable : -
    0x142B07F6,    //         TRX_paTable : -
    0x143107F8,    //         TRX_paTable : -
    0x143707FA,    //         TRX_paTable : -
    0x16220BFC,    //         TRX_paTable : -
    0x16260FFE,    //         TRX_paTable : -
    0x162B0F00,    //         TRX_paTable : -
    0x16310F02,    //         TRX_paTable : -
    0x165F1304,    //         TRX_paTable : -
    0x16641706,    //         TRX_paTable : -
    0x16691708,    //         TRX_paTable : -
    0x169A1F0A,    //         TRX_paTable : -
    0x169E1F0C,    //         TRX_paTable : -
    0x16A4230E,    //         TRX_paTable : -
    0x16AA2710,    //         TRX_paTable : -
    0x16DC2712,    //         TRX_paTable : -
    0x16E32F14,    //         TRX_paTable : -
    0x17162716,    //         TRX_paTable : -
    0x17503318,    //         TRX_paTable : -
    0x17D1421A,    //         TRX_paTable : -
    0x1FFF001C,    //         TRX_paTable : -
    0x0028905E,    //     Data structure 32-bit no-copy region (pointer byte position = 40, count = 95)
    0x0000002F,    //         TRX_paTableHigh : numEntries
    0x0000C6D8,    //         TRX_paTableHigh : powerTable
    0x1038017A,    //         TRX_paTableHigh : -
    0x0000C8DA,    //         TRX_paTableHigh : -
    0x10381180,    //         TRX_paTableHigh : -
    0x0000CADC,    //         TRX_paTableHigh : -
    0x10301180,    //         TRX_paTableHigh : -
    0x0000CCDE,    //         TRX_paTableHigh : -
    0x10281180,    //         TRX_paTableHigh : -
    0x0000CEE0,    //         TRX_paTableHigh : -
    0x10201180,    //         TRX_paTableHigh : -
    0x0000D0E2,    //         TRX_paTableHigh : -
    0x10220180,    //         TRX_paTableHigh : -
    0x0000D2E4,    //         TRX_paTableHigh : -
    0x10182180,    //         TRX_paTableHigh : -
    0x0000D4E6,    //         TRX_paTableHigh : -
    0x101C2180,    //         TRX_paTableHigh : -
    0x0000D6E8,    //         TRX_paTableHigh : -
    0x101A3180,    //         TRX_paTableHigh : -
    0x0000D8EA,    //         TRX_paTableHigh : -
    0x10321280,    //         TRX_paTableHigh : -
    0x0000DAEC,    //         TRX_paTableHigh : -
    0x10362280,    //         TRX_paTableHigh : -
    0x0000DCEE,    //         TRX_paTableHigh : -
    0x10301380,    //         TRX_paTableHigh : -
    0x0000DEF0,    //         TRX_paTableHigh : -
    0x10303380,    //         TRX_paTableHigh : -
    0x0000E0F2,    //         TRX_paTableHigh : -
    0x10300480,    //         TRX_paTableHigh : -
    0x0000E2F4,    //         TRX_paTableHigh : -
    0x10302480,    //         TRX_paTableHigh : -
    0x0000E4F6,    //         TRX_paTableHigh : -
    0x10300580,    //         TRX_paTableHigh : -
    0x0000E6F8,    //         TRX_paTableHigh : -
    0x10280580,    //         TRX_paTableHigh : -
    0x0000E8FA,    //         TRX_paTableHigh : -
    0x10282580,    //         TRX_paTableHigh : -
    0x0000EAFC,    //         TRX_paTableHigh : -
    0x10240580,    //         TRX_paTableHigh : -
    0x0000ECFE,    //         TRX_paTableHigh : -
    0x10180580,    //         TRX_paTableHigh : -
    0x0000EE00,    //         TRX_paTableHigh : -
    0x10100576,    //         TRX_paTableHigh : -
    0x0000F002,    //         TRX_paTableHigh : -
    0x10140580,    //         TRX_paTableHigh : -
    0x0000F204,    //         TRX_paTableHigh : -
    0x10120580,    //         TRX_paTableHigh : -
    0x0000F406,    //         TRX_paTableHigh : -
    0x10161580,    //         TRX_paTableHigh : -
    0x0000F608,    //         TRX_paTableHigh : -
    0x10163580,    //         TRX_paTableHigh : -
    0x0000F80A,    //         TRX_paTableHigh : -
    0x10165580,    //         TRX_paTableHigh : -
    0x0000FA0C,    //         TRX_paTableHigh : -
    0x10164680,    //         TRX_paTableHigh : -
    0x0000FC0E,    //         TRX_paTableHigh : -
    0x10115680,    //         TRX_paTableHigh : -
    0x0000FE10,    //         TRX_paTableHigh : -
    0x10155680,    //         TRX_paTableHigh : -
    0x00000012,    //         TRX_paTableHigh : -
    0x10155780,    //         TRX_paTableHigh : -
    0x00000214,    //         TRX_paTableHigh : -
    0x10154880,    //         TRX_paTableHigh : -
    0x00000416,    //         TRX_paTableHigh : -
    0x100E5880,    //         TRX_paTableHigh : -
    0x00000618,    //         TRX_paTableHigh : -
    0x100E5A76,    //         TRX_paTableHigh : -
    0x0000081A,    //         TRX_paTableHigh : -
    0x100D7970,    //         TRX_paTableHigh : -
    0x00000A1C,    //         TRX_paTableHigh : -
    0x100D7A70,    //         TRX_paTableHigh : -
    0x00000C1E,    //         TRX_paTableHigh : -
    0x110F7970,    //         TRX_paTableHigh : -
    0x00000E20,    //         TRX_paTableHigh : -
    0x120F7A76,    //         TRX_paTableHigh : -
    0x00001022,    //         TRX_paTableHigh : -
    0x130FF970,    //         TRX_paTableHigh : -
    0x00001223,    //         TRX_paTableHigh : -
    0x140FF976,    //         TRX_paTableHigh : -
    0x00001424,    //         TRX_paTableHigh : -
    0x150FF980,    //         TRX_paTableHigh : -
    0x00001625,    //         TRX_paTableHigh : -
    0x160FFA80,    //         TRX_paTableHigh : -
    0x00001826,    //         TRX_paTableHigh : -
    0x1707F880,    //         TRX_paTableHigh : -
    0x00001A27,    //         TRX_paTableHigh : -
    0x1807F980,    //         TRX_paTableHigh : -
    0x00001C28,    //         TRX_paTableHigh : -
    0x1907FA80,    //         TRX_paTableHigh : -
    0x00001E29,    //         TRX_paTableHigh : -
    0x1A07FC80,    //         TRX_paTableHigh : -
    0x0000202A,    //         TRX_paTableHigh : -
    0x1B07FE80,    //         TRX_paTableHigh : -
    0x00007F2C,    //         TRX_paTableHigh : -
    0x1C466F80     //         TRX_paTableHigh : -
};

// Configuration length: FRONTEND
const uint32_t LRF_frontendRegConfig_dualrxSunOfdmO32gfsk50kbps_byteCount = sizeof(LRF_frontendRegConfig_dualrxSunOfdmO32gfsk50kbps);


// Configuration: MAIN
const uint32_t LRF_mainRegConfig_dualrxSunOfdmO32gfsk50kbps[] =
{
    0x000080B5,    // 1 segment(s), total length = 181
    0x000000B4,    // Segment length = 180
    0x003C9004,    //     Data structure 32-bit no-copy region (pointer byte position = 60, count = 5)
    0x005F0960,    //         LRF_highPaVoltageComp : entry
    0x00460AF0,    //         LRF_highPaVoltageComp : -
    0x00350C80,    //         LRF_highPaVoltageComp : -
    0x00240E10,    //         LRF_highPaVoltageComp : -
    0x0013FFFF,    //         LRF_highPaVoltageComp : -
    0x00349005,    //     Data structure 32-bit no-copy region (pointer byte position = 52, count = 6)
    0x0022FDE2,    //         LRF_shapeBaseGfsk067 : scale, numCoeff
    0x0A050201,    //         LRF_shapeBaseGfsk067 : coeff
    0x52372214,    //         LRF_shapeBaseGfsk067 : -
    0xCBB09171,    //         LRF_shapeBaseGfsk067 : -
    0xFDF8EEE0,    //         LRF_shapeBaseGfsk067 : -
    0x000000FF,    //         LRF_shapeBaseGfsk067 : -
    0x0000A007,    //     Data structure 32-bit region (start byte position = 0, count = 8)
    0x00086470,    //         TRX_swParam : rxIntFrequency0
    0x000493E0,    //         TRX_swParam : rxIntFrequency1
    0x00000000,    //         TRX_swParam : rxFrequencyOffset
    0x00000000,    //         TRX_swParam : txFrequencyOffset
    0x000061A8,    //         TRX_swParam : modFrequencyDeviation
    0x00000203,    //         TRX_swParam : radioRequirements.defaultModem, radioRequirements.supportedRfModes
    0x00000700,    //         TRX_swParam : dcDcSelection.dcDcTx.dtime, dcDcSelection.dcDcTx.ipeak, dcDcSelection.dcDcTx.disableDcDc, dcDcSelection.dcDcRx.dtime, dcDcSelection.dcDcRx.ipeak, dcDcSelection.dcDcRx.disableDcDc, svtClockAdjustment.phaseMeasureVal.mantissa, svtClockAdjustment.phaseMeasureVal.exponent
    0x00000000,    //         TRX_swParam : sniffmodeTimeout
    0x00003026,    //     HW sparse region (address/value pairs, count = 39)
    0x10600000,    //         PBE_FW.CMDPAR1
    0x10881F37,    //         PBE_FW.MCECMDPAR0
    0x10905555,    //         PBE_FW.MODPREAMBLESHD
    0x115C1328,    //         PBE_FW.PKTCFG
    0x12100007,    //         LRFDPBE.LFSR0N
    0x12200007,    //         LRFDPBE.LFSR1N
    0x20680000,    //         LRFDMCE.RFCHANNEL
    0x209C0000,    //         LRFDMCE.OCESEND
    0x20A40080,    //         LRFDMCE.CCESEND
    0x20B4001F,    //         LRFDMCE.MODSYMMAP1
    0x213C0001,    //         LRFDMCE.DEMCMIXFB2P
    0x21AC2206,    //         MCE_MAIN_FW.FWCFG0
    0x21B40000,    //         MCE_MAIN_FW.FWCFG2
    0x21BC0000,    //         MCE_SUNFSK_FW.WISUNPHYMODE
    0x23A00003,    //         LRFDMCE.FWPRECTRL
    0x3064000E,    //         LRFDRFE.TXENABLE
    0x30748000,    //         LRFDRFE.TXDPD1
    0x30880000,    //         LRFDRFE.RXADCDIG
    0x30A40E00,    //         LRFDRFE.RX0CODC0
    0x30B80000,    //         LRFDRFE.RX0BDEC
    0x30C00055,    //         LRFDRFE.RX0CICHF
    0x30E40088,    //         LRFDRFE.RX1BDEC
    0x30EC0015,    //         LRFDRFE.RX1CICHF
    0x3110C6A3,    //         RFE_FW.AGCCFG0
    0x317C0092,    //         LRFDRFE.IQIC
    0x31EC0000,    //         LRFDRFE.IFADC2
    0x32600000,    //         LRFDRFE.TXOFDMLDO
    0x3288D820,    //         LRFDRFE.MISC0
    0x32980C07,    //         LRFDRFE.PHEDISC
    0x33C80055,    //         RFE_FW.AGCCFG8
    0x33DC0006,    //         RFE_FW.AGCCFG9
    0x60BC0001,    //         LRFDOCE.MDM1
    0x60C4B826,    //         LRFDOCE.SUNFFT0
    0x60E80835,    //         LRFDOCE.SUNCORR0
    0x611043AF,    //         LRFDOCE.SUNCORR4
    0x61680100,    //         OCE_MAIN_FW.FWCFG4
    0x6178406D,    //         OCE_MAIN_FW.FWCFG2
    0x61AC0002,    //         OCE_MAIN_FW.FWCFG3
    0x62200000,    //         LRFDOCE.IFFTSAT
    0x11641002,    //     HW 16-bit region (start address = 0x1164, count = 3)
    0x02010083,    //         PBE_FW.OFDM0                 PBE_FW.FSKCFG
    0x0000A110,    //         -                            PBE_FW.CSCTL4
    0x11841002,    //     HW 16-bit region (start address = 0x1184, count = 3)
    0x3118A110,    //         PBE_FW.CSCTL3                PBE_FW.CSCTL2
    0x000001FF,    //         -                            PBE_FW.TXPN9SEED
    0x20BC1002,    //     HW 16-bit region (start address = 0x20BC, count = 3)
    0x00008000,    //         LRFDMCE.BAUD1                LRFDMCE.BAUD0
    0x0000000F,    //         -                            LRFDMCE.BAUDPRE
    0x20CC1003,    //     HW 16-bit region (start address = 0x20CC, count = 4)
    0x00010002,    //         LRFDMCE.BAUDCOMP             LRFDMCE.DEMMISC0
    0x000148C4,    //         LRFDMCE.DEMMISC2             LRFDMCE.DEMMISC1
    0x20E81008,    //     HW 16-bit region (start address = 0x20E8, count = 9)
    0x3F8D0009,    //         LRFDMCE.DEMENSHDW1           LRFDMCE.DEMENSHDW0
    0x01800000,    //         LRFDMCE.DEMDSXB0             < GAP >
    0x00050054,    //         LRFDMCE.DEMFIFE0             LRFDMCE.DEMD2XB0
    0x3E100200,    //         LRFDMCE.DEMMAFI1             LRFDMCE.DEMMAFI0
    0x00000061,    //         -                            LRFDMCE.DEMMAFI2
    0x21101009,    //     HW 16-bit region (start address = 0x2110, count = 10)
    0x7F270020,    //         LRFDMCE.DEMC1BE1             LRFDMCE.DEMC1BE0
    0x00C30100,    //         LRFDMCE.DEMC1BE10            LRFDMCE.DEMC1BE2
    0x7F007F0C,    //         LRFDMCE.DEMC1BE12            LRFDMCE.DEMC1BE11
    0x7B8AD0C9,    //         LRFDMCE.MDMSYNC1             LRFDMCE.MDMSYNC0
    0x705E0000,    //         LRFDMCE.MDMSYNC3             LRFDMCE.MDMSYNC2
    0x21681001,    //     HW 16-bit region (start address = 0x2168, count = 2)
    0xAAAAAAAA,    //         LRFDMCE.DEMC1BEREF5          LRFDMCE.DEMC1BEREF4
    0x21801004,    //     HW 16-bit region (start address = 0x2180, count = 5)
    0x00060044,    //         LRFDMCE.DEMWMPRE             LRFDMCE.DEMWMCFG
    0x00150008,    //         LRFDMCE.DEMWMSYNC            LRFDMCE.DEMWMPTHR
    0x00000008,    //         -                            LRFDMCE.DEMWMSTHR
    0x21C41001,    //     HW 16-bit region (start address = 0x21C4, count = 2)
    0x10000000,    //         LRFDMCE.MODCTRL              MCE_MAIN_FW.FSKMODE
    0x30C81002,    //     HW 16-bit region (start address = 0x30C8, count = 3)
    0x140F140F,    //         LRFDRFE.RX0MAGNCTRL1         LRFDRFE.RX0MAGNCTRL0
    0x000018FF,    //         -                            LRFDRFE.RX0MAGNCTRL2
    0x30F41002,    //     HW 16-bit region (start address = 0x30F4, count = 3)
    0x163F140F,    //         LRFDRFE.RX1MAGNCTRL1         LRFDRFE.RX1MAGNCTRL0
    0x0000140F,    //         -                            LRFDRFE.RX1MAGNCTRL2
    0x31181001,    //     HW 16-bit region (start address = 0x3118, count = 2)
    0x206A93C5,    //         RFE_FW.AGCCFG3               RFE_FW.AGCCFG2
    0x319C1001,    //     HW 16-bit region (start address = 0x319C, count = 2)
    0x00070012,    //         LRFDRFE.RFECTL1              LRFDRFE.RFECTL0
    0x31BC1001,    //     HW 16-bit region (start address = 0x31BC, count = 2)
    0x0036430A,    //         LRFDRFE.IFAMP                LRFDRFE.LNA
    0x31C81007,    //     HW 16-bit region (start address = 0x31C8, count = 8)
    0x02060084,    //         LRFDRFE.ULNA                 LRFDRFE.PA
    0x00000000,    //         LRFDRFE.IFADC0               LRFDRFE.RFLDO
    0x00000000,    //         LRFDRFE.IFADCLF              LRFDRFE.IFADC1
    0x00004000,    //         LRFDRFE.IFADCALDO            LRFDRFE.IFADCQUANT
    0x31F40002,    //     HW zero region (start address = 0x31F4, count = 3)
    0x32001016,    //     HW 16-bit region (start address = 0x3200, count = 23)
    0x01040800,    //         LRFDRFE.DIV                  LRFDRFE.DIVCTL
    0x00000000,    //         LRFDRFE.TDCLDO               LRFDRFE.DIVLDO
    0x00000002,    //         LRFDRFE.DCOLDO1              LRFDRFE.DCOLDO0
    0x00000003,    //         LRFDRFE.DIVPDET              LRFDRFE.DCO
    0x55504000,    //         LRFDRFE.TXOFDM1              LRFDRFE.TXOFDM0
    0x00100005,    //         LRFDRFE.TXOFDM3              LRFDRFE.TXOFDM2
    0x00000368,    //         LRFDRFE.TXOFDM5              LRFDRFE.TXOFDM4
    0x805448D8,    //         LRFDRFE.TXOFDM7              LRFDRFE.TXOFDM6
    0x00100002,    //         LRFDRFE.TXOFDM9              LRFDRFE.TXOFDM8
    0x0022A666,    //         LRFDRFE.TXOFDM11             LRFDRFE.TXOFDM10
    0x50420000,    //         LRFDRFE.TXOFDM13             LRFDRFE.TXOFDM12
    0x00000028,    //         -                            LRFDRFE.TXOFDM14
    0x32681005,    //     HW 16-bit region (start address = 0x3268, count = 6)
    0x00000807,    //         LRFDRFE.PRE1                 LRFDRFE.PRE0
    0x06030605,    //         LRFDRFE.PRE3                 LRFDRFE.PRE2
    0x7F004008,    //         LRFDRFE.CAL1                 LRFDRFE.CAL0
    0x32A01001,    //     HW 16-bit region (start address = 0x32A0, count = 2)
    0x0410DF7F,    //         LRFDRFE.PLLMON1              LRFDRFE.PLLMON0
    0x33701010,    //     HW 16-bit region (start address = 0x3370, count = 17)
    0x76543210,    //         LRFDRFE.DCOHFT1              LRFDRFE.DCOHFT0
    0xFEDCBA98,    //         LRFDRFE.DCOHFT3              LRFDRFE.DCOHFT2
    0x76543210,    //         LRFDRFE.DCOHFB1              LRFDRFE.DCOHFB0
    0xFEDCBA98,    //         LRFDRFE.DCOHFB3              LRFDRFE.DCOHFB2
    0x004C50B0,    //         RFE_FW.PHYRX0RSSI            LRFDRFE.SPARE0
    0x122C004D,    //         RFE_FW.PHYAGCCFG4            RFE_FW.PHYRX1RSSI
    0x200000D0,    //         RFE_FW.RXFRONTEND            RFE_FW.RXCODCCFG2
    0x00080003,    //         RFE_FW.IFADCPEAKTHR          RFE_FW.AGCCFG5
    0x00000000,    //         -                            RFE_FW.TXFRONTEND
    0x33B81002,    //     HW 16-bit region (start address = 0x33B8, count = 3)
    0x00000000,    //         RFE_FW.FEDELTANOISEFIGURE    RFE_FW.FEDELTARSSI
    0x0000001C,    //         -                            RFE_FW.AGCCFG6
    0x60D01003,    //     HW 16-bit region (start address = 0x60D0, count = 4)
    0x3580DC17,    //         LRFDOCE.SUNDEM0              LRFDOCE.SUNMOD0
    0x50062100,    //         LRFDOCE.SUNDEM2              LRFDOCE.SUNDEM1
    0x60F41002,    //     HW 16-bit region (start address = 0x60F4, count = 3)
    0x1F040800,    //         LRFDOCE.SUNPILOT0            LRFDOCE.SUNCORR3
    0x000094D3,    //         -                            LRFDOCE.SUNPILOT1
    0x00046004,    //     RAM 32-bit region (start address = 0x0004, count = 5)
    0x80050000,    //         PBE_RAM.MCEPOLY0H            PBE_RAM.MCEPOLY0L
    0x80050000,    //         PBE_RAM.MCEPOLY1H            PBE_RAM.MCEPOLY1L
    0xFFFF0000,    //         PBE_RAM.MCELFSR0INITH        PBE_RAM.MCELFSR0INITL
    0xFFFF0000,    //         PBE_RAM.MCELFSR1INITH        PBE_RAM.MCELFSR1INITL
    0x00000000,    //         PBE_RAM.MCECRCXORH           PBE_RAM.MCECRCXORL
    0x00007002,    //     RAM sparse region (address/value pairs, count = 3)
    0x080400FF,    //         PBE_BANK1_RAM.CSCTL5
    0x80080013,    //         OCE_MAIN_RAM.SUNSTFTHR_LOW
    0x800C012C,    //         OCE_MAIN_RAM.SUNLTFTHR
    0x68046004,    //     RAM 32-bit region (start address = 0x6804, count = 5)
    0x00000300,    //         RFE_RAM.TDCCAL1              RFE_RAM.TDCCAL0
    0x04000010,    //         RFE_RAM.TDCPLL               RFE_RAM.TDCCAL2
    0x010A569B,    //         RFE_RAM.K1MSB                RFE_RAM.K1LSB
    0x856B0383,    //         RFE_RAM.K2AL                 RFE_RAM.K2BL
    0x02E02659,    //         RFE_RAM.K3AL                 RFE_RAM.K3BL
    0x681E5019,    //     RAM 16-bit region (start address = 0x681E, count = 26)
    0x00000000,    //         RFE_RAM.RTRIMMIN             RFE_RAM.RTRIMOFF
    0x49040104,    //         RFE_RAM.DIVF                 RFE_RAM.DIVI
    0x00000000,    //         RFE_RAM.DIVLDOF              RFE_RAM.DIVLDOI
    0x01380014,    //         RFE_RAM.LDOSETTLE            RFE_RAM.DIVLDOIOFF
    0x00180000,    //         RFE_RAM.DIVSETTLE            RFE_RAM.CHRGSETTLE
    0x00000000,    //         RFE_RAM.RFLDORX              RFE_RAM.RFLDOTX
    0x00000000,    //         RFE_RAM.RTRIMTX              RFE_RAM.RFLDOOFDMTX
    0x00480000,    //         RFE_RAM.DCOAMPSETTLE         RFE_RAM.RTRIMRX
    0x00FF0000,    //         RFE_RAM.DCOLDO0VMAX          RFE_RAM.DCOLDO0VTRIM
    0x0FFF3FF3,    //         RFE_RAM.CALTIMEOUT           RFE_RAM.DCOOVR0INIT
    0x001800F0,    //         RFE_RAM.FSBWSETTLE           RFE_RAM.FSTXTONE
    0x00000000,    //         RFE_RAM.IFADCDLDOTX          RFE_RAM.IFADCDLDORX
    0x00000014     //         RFE_RAM.GPOEXTPADELAY        RFE_RAM.DACTRIMADD
};

// Configuration length: MAIN
const uint32_t LRF_mainRegConfig_dualrxSunOfdmO32gfsk50kbps_byteCount = sizeof(LRF_mainRegConfig_dualrxSunOfdmO32gfsk50kbps);

// TRX_TxPowerLevels data structure
const TRX_TxPowerLevels TRX_txPowerLevels_dualrxSunOfdmO32gfsk50kbps = {
    .numEntries  = 0x24,
    .powerLevels = {
        { .fraction = 0, .dBm = -30 },
        { .fraction = 0, .dBm = -20 },
        { .fraction = 0, .dBm = -19 },
        { .fraction = 0, .dBm = -18 },
        { .fraction = 0, .dBm = -17 },
        { .fraction = 0, .dBm = -16 },
        { .fraction = 0, .dBm = -15 },
        { .fraction = 0, .dBm = -14 },
        { .fraction = 0, .dBm = -13 },
        { .fraction = 0, .dBm = -12 },
        { .fraction = 0, .dBm = -11 },
        { .fraction = 0, .dBm = -10 },
        { .fraction = 0, .dBm =  -9 },
        { .fraction = 0, .dBm =  -8 },
        { .fraction = 0, .dBm =  -7 },
        { .fraction = 0, .dBm =  -6 },
        { .fraction = 0, .dBm =  -5 },
        { .fraction = 0, .dBm =  -4 },
        { .fraction = 0, .dBm =  -3 },
        { .fraction = 0, .dBm =  -2 },
        { .fraction = 0, .dBm =  -1 },
        { .fraction = 0, .dBm =   0 },
        { .fraction = 0, .dBm =   1 },
        { .fraction = 0, .dBm =   2 },
        { .fraction = 0, .dBm =   3 },
        { .fraction = 0, .dBm =   4 },
        { .fraction = 0, .dBm =   5 },
        { .fraction = 0, .dBm =   6 },
        { .fraction = 0, .dBm =   7 },
        { .fraction = 0, .dBm =   8 },
        { .fraction = 0, .dBm =   9 },
        { .fraction = 0, .dBm =  10 },
        { .fraction = 0, .dBm =  11 },
        { .fraction = 0, .dBm =  12 },
        { .fraction = 0, .dBm =  13 },
        { .fraction = 0, .dBm =  14 } 
    }
};

// TRX_TxPowerLevels data structure
const TRX_TxPowerLevels TRX_txPowerLevelsHigh_dualrxSunOfdmO32gfsk50kbps = {
    .numEntries  = 0x2F,
    .powerLevels = {
        { .fraction = 0, .dBm = -20 },
        { .fraction = 0, .dBm = -19 },
        { .fraction = 0, .dBm = -18 },
        { .fraction = 0, .dBm = -17 },
        { .fraction = 0, .dBm = -16 },
        { .fraction = 0, .dBm = -15 },
        { .fraction = 0, .dBm = -14 },
        { .fraction = 0, .dBm = -13 },
        { .fraction = 0, .dBm = -12 },
        { .fraction = 0, .dBm = -11 },
        { .fraction = 0, .dBm = -10 },
        { .fraction = 0, .dBm =  -9 },
        { .fraction = 0, .dBm =  -8 },
        { .fraction = 0, .dBm =  -7 },
        { .fraction = 0, .dBm =  -6 },
        { .fraction = 0, .dBm =  -5 },
        { .fraction = 0, .dBm =  -4 },
        { .fraction = 0, .dBm =  -3 },
        { .fraction = 0, .dBm =  -2 },
        { .fraction = 0, .dBm =  -1 },
        { .fraction = 0, .dBm =   0 },
        { .fraction = 0, .dBm =   1 },
        { .fraction = 0, .dBm =   2 },
        { .fraction = 0, .dBm =   3 },
        { .fraction = 0, .dBm =   4 },
        { .fraction = 0, .dBm =   5 },
        { .fraction = 0, .dBm =   6 },
        { .fraction = 0, .dBm =   7 },
        { .fraction = 0, .dBm =   8 },
        { .fraction = 0, .dBm =   9 },
        { .fraction = 0, .dBm =  10 },
        { .fraction = 0, .dBm =  11 },
        { .fraction = 0, .dBm =  12 },
        { .fraction = 0, .dBm =  13 },
        { .fraction = 0, .dBm =  14 },
        { .fraction = 0, .dBm =  15 },
        { .fraction = 0, .dBm =  16 },
        { .fraction = 0, .dBm =  17 },
        { .fraction = 1, .dBm =  17 },
        { .fraction = 0, .dBm =  18 },
        { .fraction = 1, .dBm =  18 },
        { .fraction = 0, .dBm =  19 },
        { .fraction = 1, .dBm =  19 },
        { .fraction = 0, .dBm =  20 },
        { .fraction = 1, .dBm =  20 },
        { .fraction = 0, .dBm =  21 },
        { .fraction = 0, .dBm =  22 } 
    }
};

// TRX_TxPowerLevels data structure
const TRX_TxPowerLevels TRX_txPowerLevelsHighOfdm_dualrxSunOfdmO32gfsk50kbps = {
    .numEntries  = 0x2E,
    .powerLevels = {
        { .fraction = 0, .dBm = -29 },
        { .fraction = 0, .dBm = -28 },
        { .fraction = 0, .dBm = -27 },
        { .fraction = 0, .dBm = -26 },
        { .fraction = 0, .dBm = -25 },
        { .fraction = 0, .dBm = -24 },
        { .fraction = 0, .dBm = -23 },
        { .fraction = 0, .dBm = -22 },
        { .fraction = 0, .dBm = -21 },
        { .fraction = 0, .dBm = -20 },
        { .fraction = 0, .dBm = -19 },
        { .fraction = 0, .dBm = -18 },
        { .fraction = 0, .dBm = -17 },
        { .fraction = 0, .dBm = -16 },
        { .fraction = 0, .dBm = -15 },
        { .fraction = 0, .dBm = -14 },
        { .fraction = 0, .dBm = -13 },
        { .fraction = 0, .dBm = -12 },
        { .fraction = 0, .dBm = -11 },
        { .fraction = 0, .dBm = -10 },
        { .fraction = 0, .dBm =  -9 },
        { .fraction = 0, .dBm =  -8 },
        { .fraction = 0, .dBm =  -7 },
        { .fraction = 0, .dBm =  -6 },
        { .fraction = 0, .dBm =  -5 },
        { .fraction = 0, .dBm =  -4 },
        { .fraction = 0, .dBm =  -3 },
        { .fraction = 0, .dBm =  -2 },
        { .fraction = 0, .dBm =  -1 },
        { .fraction = 0, .dBm =   0 },
        { .fraction = 0, .dBm =   1 },
        { .fraction = 0, .dBm =   2 },
        { .fraction = 0, .dBm =   3 },
        { .fraction = 0, .dBm =   4 },
        { .fraction = 0, .dBm =   5 },
        { .fraction = 0, .dBm =   6 },
        { .fraction = 0, .dBm =   7 },
        { .fraction = 0, .dBm =   8 },
        { .fraction = 0, .dBm =   9 },
        { .fraction = 0, .dBm =  10 },
        { .fraction = 0, .dBm =  11 },
        { .fraction = 0, .dBm =  12 },
        { .fraction = 0, .dBm =  13 },
        { .fraction = 0, .dBm =  14 },
        { .fraction = 0, .dBm =  15 },
        { .fraction = 0, .dBm =  16 } 
    }
};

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
// PHY                                       868 - 869.65 MHz - OMS Uplink GMSK
//     State                                 Characterized
// PHY abbreviation                          oms_ul_tx
//
//
// PHY PROPERTIES
//
// RF:
//     Frequency                             868.350 MHz
//     TX output power                       22.0 dBm (high output PA)
// Multi-PHY code export:
//     Enabled FSK rate                      10 kbps h = 0.5, 125 kbps h = 0.5
// Start of packet:
//     Transmit start of packet              Enabled
//     Preamble count                        4 bytes
//     Preamble bit pattern                  10101010...
//     Synchronization word length           32 bits
//     Synchronization word                  0x930B51DE 
// Packet format:
//     Header length                         0 bytes
//     Packet/payload length                 Fixed
//     Fixed packet length                   12 bytes
// End of packet:
//     Cyclic redundancy check (CRC) type    None

#include "rcl_settings_oms_ul_tx.h"


// Configuration: FRONTEND
const uint32_t LRF_frontendRegConfig_omsUlTx[] =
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
const uint32_t LRF_frontendRegConfig_omsUlTx_byteCount = sizeof(LRF_frontendRegConfig_omsUlTx);


// Configuration: MAIN
const uint32_t LRF_mainRegConfig_omsUlTx[] =
{
    0x000080D6,    // 3 segment(s), total length = 214
    0x00000085,    // Segment length = 133
    0x003C9004,    //     Data structure 32-bit no-copy region (pointer byte position = 60, count = 5)
    0x005F0960,    //         LRF_highPaVoltageComp : entry
    0x00460AF0,    //         LRF_highPaVoltageComp : -
    0x00350C80,    //         LRF_highPaVoltageComp : -
    0x00240E10,    //         LRF_highPaVoltageComp : -
    0x0013FFFF,    //         LRF_highPaVoltageComp : -
    0x00088001,    //     Data structure zero region (start byte position = 8, count = 2)
    0x0014A002,    //     Data structure 32-bit region (start byte position = 20, count = 3)
    0x00000011,    //         TRX_swParam : radioRequirements.defaultModem, radioRequirements.supportedRfModes
    0x00000700,    //         TRX_swParam : dcDcSelection.dcDcTx.dtime, dcDcSelection.dcDcTx.ipeak, dcDcSelection.dcDcTx.disableDcDc, dcDcSelection.dcDcRx.dtime, dcDcSelection.dcDcRx.ipeak, dcDcSelection.dcDcRx.disableDcDc, svtClockAdjustment.phaseMeasureVal.mantissa, svtClockAdjustment.phaseMeasureVal.exponent
    0x00000000,    //         TRX_swParam : sniffmodeTimeout
    0x0000301D,    //     HW sparse region (address/value pairs, count = 30)
    0x1060000C,    //         PBE_FW.CMDPAR1
    0x10881F37,    //         PBE_FW.MCECMDPAR0
    0x10905555,    //         PBE_FW.MODPREAMBLESHD
    0x115C1108,    //         PBE_FW.PKTCFG
    0x11640000,    //         PBE_FW.FSKCFG
    0x116CA110,    //         PBE_FW.CSCTL4
    0x12100007,    //         LRFDPBE.LFSR0N
    0x12200007,    //         LRFDPBE.LFSR1N
    0x209C0000,    //         LRFDMCE.OCESEND
    0x20A40080,    //         LRFDMCE.CCESEND
    0x20B4001F,    //         LRFDMCE.MODSYMMAP1
    0x20BC8000,    //         LRFDMCE.BAUD0
    0x21800040,    //         LRFDMCE.DEMWMCFG
    0x21880008,    //         LRFDMCE.DEMWMPTHR
    0x21B40000,    //         MCE_MAIN_FW.FWCFG2
    0x21BC0000,    //         MCE_MAIN_FW.FWCFG1
    0x23A00003,    //         LRFDMCE.FWPRECTRL
    0x30640000,    //         LRFDRFE.TXENABLE
    0x30748000,    //         LRFDRFE.TXDPD1
    0x30880000,    //         LRFDRFE.RXADCDIG
    0x30A40E00,    //         LRFDRFE.RX0CODC0
    0x311082A3,    //         RFE_FW.AGCCFG0
    0x317C0092,    //         LRFDRFE.IQIC
    0x31A00001,    //         LRFDRFE.RFECTL1
    0x31EC0000,    //         LRFDRFE.IFADC2
    0x32600000,    //         LRFDRFE.TXOFDMLDO
    0x3288D820,    //         LRFDRFE.MISC0
    0x32980C07,    //         LRFDRFE.PHEDISC
    0x32A0DF7F,    //         LRFDRFE.PLLMON0
    0x33C80055,    //         RFE_FW.AGCCFG8
    0x11841002,    //     HW 16-bit region (start address = 0x1184, count = 3)
    0x0118A110,    //         PBE_FW.CSCTL3            PBE_FW.CSCTL2
    0x000001FF,    //         -                        PBE_FW.TXPN9SEED
    0x20CC1003,    //     HW 16-bit region (start address = 0x20CC, count = 4)
    0x00010001,    //         LRFDMCE.BAUDCOMP         LRFDMCE.DEMMISC0
    0x000148C4,    //         LRFDMCE.DEMMISC2         LRFDMCE.DEMMISC1
    0x20E81008,    //     HW 16-bit region (start address = 0x20E8, count = 9)
    0x1F9D0001,    //         LRFDMCE.DEMENSHDW1       LRFDMCE.DEMENSHDW0
    0x01100000,    //         LRFDMCE.DEMDSXB0         < GAP >
    0x00070054,    //         LRFDMCE.DEMFIFE0         LRFDMCE.DEMD2XB0
    0x3E100200,    //         LRFDMCE.DEMMAFI1         LRFDMCE.DEMMAFI0
    0x00000061,    //         -                        LRFDMCE.DEMMAFI2
    0x21101003,    //     HW 16-bit region (start address = 0x2110, count = 4)
    0x7F270020,    //         LRFDMCE.DEMC1BE1         LRFDMCE.DEMC1BE0
    0x00C30100,    //         LRFDMCE.DEMC1BE10        LRFDMCE.DEMC1BE2
    0x21241002,    //     HW 16-bit region (start address = 0x2124, count = 3)
    0xD0C97F00,    //         LRFDMCE.MDMSYNC0         LRFDMCE.DEMC1BE12
    0x00007B8A,    //         -                        LRFDMCE.MDMSYNC1
    0x21681001,    //     HW 16-bit region (start address = 0x2168, count = 2)
    0xAAAAAAAA,    //         LRFDMCE.DEMC1BEREF5      LRFDMCE.DEMC1BEREF4
    0x21C41001,    //     HW 16-bit region (start address = 0x21C4, count = 2)
    0x10000000,    //         LRFDMCE.MODCTRL          MCE_MAIN_FW.FSKMODE
    0x30C81002,    //     HW 16-bit region (start address = 0x30C8, count = 3)
    0x163F140F,    //         LRFDRFE.RX0MAGNCTRL1     LRFDRFE.RX0MAGNCTRL0
    0x0000140F,    //         -                        LRFDRFE.RX0MAGNCTRL2
    0x30F41002,    //     HW 16-bit region (start address = 0x30F4, count = 3)
    0x163F140F,    //         LRFDRFE.RX1MAGNCTRL1     LRFDRFE.RX1MAGNCTRL0
    0x0000140F,    //         -                        LRFDRFE.RX1MAGNCTRL2
    0x31181001,    //     HW 16-bit region (start address = 0x3118, count = 2)
    0x206A9205,    //         RFE_FW.AGCCFG3           RFE_FW.AGCCFG2
    0x31C81007,    //     HW 16-bit region (start address = 0x31C8, count = 8)
    0x02060084,    //         LRFDRFE.ULNA             LRFDRFE.PA
    0x00000000,    //         LRFDRFE.IFADC0           LRFDRFE.RFLDO
    0x00000000,    //         LRFDRFE.IFADCLF          LRFDRFE.IFADC1
    0x00004000,    //         LRFDRFE.IFADCALDO        LRFDRFE.IFADCQUANT
    0x31F40002,    //     HW zero region (start address = 0x31F4, count = 3)
    0x32001016,    //     HW 16-bit region (start address = 0x3200, count = 23)
    0x01040800,    //         LRFDRFE.DIV              LRFDRFE.DIVCTL
    0x00000000,    //         LRFDRFE.TDCLDO           LRFDRFE.DIVLDO
    0x00000002,    //         LRFDRFE.DCOLDO1          LRFDRFE.DCOLDO0
    0x00000003,    //         LRFDRFE.DIVPDET          LRFDRFE.DCO
    0x55504000,    //         LRFDRFE.TXOFDM1          LRFDRFE.TXOFDM0
    0x00100005,    //         LRFDRFE.TXOFDM3          LRFDRFE.TXOFDM2
    0x00000368,    //         LRFDRFE.TXOFDM5          LRFDRFE.TXOFDM4
    0x805448D8,    //         LRFDRFE.TXOFDM7          LRFDRFE.TXOFDM6
    0x00100002,    //         LRFDRFE.TXOFDM9          LRFDRFE.TXOFDM8
    0x0022A666,    //         LRFDRFE.TXOFDM11         LRFDRFE.TXOFDM10
    0x50420000,    //         LRFDRFE.TXOFDM13         LRFDRFE.TXOFDM12
    0x00000028,    //         -                        LRFDRFE.TXOFDM14
    0x32701003,    //     HW 16-bit region (start address = 0x3270, count = 4)
    0x06030605,    //         LRFDRFE.PRE3             LRFDRFE.PRE2
    0x7F004008,    //         LRFDRFE.CAL1             LRFDRFE.CAL0
    0x32B00001,    //     HW zero region (start address = 0x32B0, count = 2)
    0x33701008,    //     HW 16-bit region (start address = 0x3370, count = 9)
    0x76543210,    //         LRFDRFE.DCOHFT1          LRFDRFE.DCOHFT0
    0xFEDCBA98,    //         LRFDRFE.DCOHFT3          LRFDRFE.DCOHFT2
    0x76543210,    //         LRFDRFE.DCOHFB1          LRFDRFE.DCOHFB0
    0xFEDCBA98,    //         LRFDRFE.DCOHFB3          LRFDRFE.DCOHFB2
    0x00005090,    //         -                        LRFDRFE.SPARE0
    0x339C1002,    //     HW 16-bit region (start address = 0x339C, count = 3)
    0x00901221,    //         RFE_FW.RXCODCCFG2        RFE_FW.PHYAGCCFG4
    0x00002000,    //         -                        RFE_FW.RXFRONTEND
    0x33A80006,    //     HW zero region (start address = 0x33A8, count = 7)
    0x00046004,    //     RAM 32-bit region (start address = 0x0004, count = 5)
    0x80050000,    //         PBE_RAM.MCEPOLY0H        PBE_RAM.MCEPOLY0L
    0x80050000,    //         PBE_RAM.MCEPOLY1H        PBE_RAM.MCEPOLY1L
    0xFFFF0000,    //         PBE_RAM.MCELFSR0INITH    PBE_RAM.MCELFSR0INITL
    0xFFFF0000,    //         PBE_RAM.MCELFSR1INITH    PBE_RAM.MCELFSR1INITL
    0x00000000,    //         PBE_RAM.MCECRCXORH       PBE_RAM.MCECRCXORL
    0x00007001,    //     RAM sparse region (address/value pairs, count = 2)
    0x080400FF,    //         PBE_BANK1_RAM.CSCTL5
    0x68142659,    //         RFE_RAM.K3BL
    0x68045002,    //     RAM 16-bit region (start address = 0x6804, count = 3)
    0x00000300,    //         RFE_RAM.TDCCAL1          RFE_RAM.TDCCAL0
    0x00000010,    //         -                        RFE_RAM.TDCCAL2
    0x680C6000,    //     RAM 32-bit region (start address = 0x680C, count = 1)
    0x010A569B,    //         RFE_RAM.K1MSB            RFE_RAM.K1LSB
    0x681E5019,    //     RAM 16-bit region (start address = 0x681E, count = 26)
    0x00000000,    //         RFE_RAM.RTRIMMIN         RFE_RAM.RTRIMOFF
    0x49040104,    //         RFE_RAM.DIVF             RFE_RAM.DIVI
    0x00000000,    //         RFE_RAM.DIVLDOF          RFE_RAM.DIVLDOI
    0x01380014,    //         RFE_RAM.LDOSETTLE        RFE_RAM.DIVLDOIOFF
    0x00180000,    //         RFE_RAM.DIVSETTLE        RFE_RAM.CHRGSETTLE
    0x00000000,    //         RFE_RAM.RFLDORX          RFE_RAM.RFLDOTX
    0x00000000,    //         RFE_RAM.RTRIMTX          RFE_RAM.RFLDOOFDMTX
    0x00480000,    //         RFE_RAM.DCOAMPSETTLE     RFE_RAM.RTRIMRX
    0x00FF0000,    //         RFE_RAM.DCOLDO0VMAX      RFE_RAM.DCOLDO0VTRIM
    0x0FFF3FF3,    //         RFE_RAM.CALTIMEOUT       RFE_RAM.DCOOVR0INIT
    0x001800F0,    //         RFE_RAM.FSBWSETTLE       RFE_RAM.FSTXTONE
    0x00000000,    //         RFE_RAM.IFADCDLDOTX      RFE_RAM.IFADCDLDORX
    0x00000014,    //         RFE_RAM.GPOEXTPADELAY    RFE_RAM.DACTRIMADD
    0x00014028,    // Segment length = 40 (FSK_RATE = 10KBPS_H0P5)
    0x0000A001,    //     Data structure 32-bit region (start byte position = 0, count = 2)
    0x000249F0,    //         TRX_swParam : rxIntFrequency0
    0xFFFDB610,    //         TRX_swParam : rxIntFrequency1
    0x0010A000,    //     Data structure 32-bit region (start byte position = 16, count = 1)
    0x000009C4,    //         TRX_swParam : modFrequencyDeviation
    0x00003009,    //     HW sparse region (address/value pairs, count = 10)
    0x20680000,    //         LRFDMCE.RFCHANNEL
    0x21207F0C,    //         LRFDMCE.DEMC1BE11
    0x213C0002,    //         LRFDMCE.DEMCMIXFB2P
    0x21840002,    //         LRFDMCE.DEMWMPRE
    0x21AC251B,    //         MCE_MAIN_FW.FWCFG0
    0x30B80086,    //         LRFDRFE.RX0BDEC
    0x30C00025,    //         LRFDRFE.RX0CICHF
    0x30E40084,    //         LRFDRFE.RX1BDEC
    0x30EC0025,    //         LRFDRFE.RX1CICHF
    0x319C0016,    //         LRFDRFE.RFECTL0
    0x20C01001,    //     HW 16-bit region (start address = 0x20C0, count = 2)
    0x004B0000,    //         LRFDMCE.BAUDPRE          LRFDMCE.BAUD1
    0x21301001,    //     HW 16-bit region (start address = 0x2130, count = 2)
    0x705E0000,    //         LRFDMCE.MDMSYNC3         LRFDMCE.MDMSYNC2
    0x31BCB001,    //     HW masked region (mask/value pairs, count = 2)
    0xFF0F4C0A,    //         LRFDRFE.LNA
    0x80FF00C6,    //         LRFDRFE.IFAMP
    0x32681001,    //     HW 16-bit region (start address = 0x3268, count = 2)
    0xC1000302,    //         LRFDRFE.PRE1             LRFDRFE.PRE0
    0x32A41001,    //     HW 16-bit region (start address = 0x32A4, count = 2)
    0x18E41F10,    //         LRFDRFE.MOD0             LRFDRFE.PLLMON1
    0x32B81009,    //     HW 16-bit region (start address = 0x32B8, count = 10)
    0x01010000,    //         LRFDRFE.DTX3             LRFDRFE.DTX2
    0x07050302,    //         LRFDRFE.DTX5             LRFDRFE.DTX4
    0x16110D0A,    //         LRFDRFE.DTX7             LRFDRFE.DTX6
    0x26231F1A,    //         LRFDRFE.DTX9             LRFDRFE.DTX8
    0x2D2E2B29,    //         LRFDRFE.DTX11            LRFDRFE.DTX10
    0x33941001,    //     HW 16-bit region (start address = 0x3394, count = 2)
    0x004C004C,    //         RFE_FW.PHYRX1RSSI        RFE_FW.PHYRX0RSSI
    0x00007001,    //     RAM sparse region (address/value pairs, count = 2)
    0x680A0000,    //         RFE_RAM.TDCPLL
    0x68160D6C,    //         RFE_RAM.K3AL
    0x68106000,    //     RAM 32-bit region (start address = 0x6810, count = 1)
    0x003D0101,    //         RFE_RAM.K2AL             RFE_RAM.K2BL
    0x00010026,    // Segment length = 38 (FSK_RATE = 125KBPS_H0P5)
    0x0000A001,    //     Data structure 32-bit region (start byte position = 0, count = 2)
    0x000493E0,    //         TRX_swParam : rxIntFrequency0
    0xFFFB6C20,    //         TRX_swParam : rxIntFrequency1
    0x0010A000,    //     Data structure 32-bit region (start byte position = 16, count = 1)
    0x00007A12,    //         TRX_swParam : modFrequencyDeviation
    0x00003009,    //     HW sparse region (address/value pairs, count = 10)
    0x20680001,    //         LRFDMCE.RFCHANNEL
    0x21207F7F,    //         LRFDMCE.DEMC1BE11
    0x213C0000,    //         LRFDMCE.DEMCMIXFB2P
    0x21840000,    //         LRFDMCE.DEMWMPRE
    0x21AC0000,    //         MCE_MAIN_FW.FWCFG0
    0x30B80041,    //         LRFDRFE.RX0BDEC
    0x30C0000D,    //         LRFDRFE.RX0CICHF
    0x30E40040,    //         LRFDRFE.RX1BDEC
    0x30EC000D,    //         LRFDRFE.RX1CICHF
    0x319C0012,    //         LRFDRFE.RFECTL0
    0x20C01001,    //     HW 16-bit region (start address = 0x20C0, count = 2)
    0x00120001,    //         LRFDMCE.BAUDPRE          LRFDMCE.BAUD1
    0x31BCB001,    //     HW masked region (mask/value pairs, count = 2)
    0xFF0F470A,    //         LRFDRFE.LNA
    0x80FF0076,    //         LRFDRFE.IFAMP
    0x32681001,    //     HW 16-bit region (start address = 0x3268, count = 2)
    0x00000807,    //         LRFDRFE.PRE1             LRFDRFE.PRE0
    0x32A41001,    //     HW 16-bit region (start address = 0x32A4, count = 2)
    0x18640410,    //         LRFDRFE.MOD0             LRFDRFE.PLLMON1
    0x32B81009,    //     HW 16-bit region (start address = 0x32B8, count = 10)
    0x03020100,    //         LRFDRFE.DTX3             LRFDRFE.DTX2
    0x160F0906,    //         LRFDRFE.DTX5             LRFDRFE.DTX4
    0x44372A1F,    //         LRFDRFE.DTX7             LRFDRFE.DTX6
    0x786D6053,    //         LRFDRFE.DTX9             LRFDRFE.DTX8
    0x8E8C8781,    //         LRFDRFE.DTX11            LRFDRFE.DTX10
    0x33941001,    //     HW 16-bit region (start address = 0x3394, count = 2)
    0x00470047,    //         RFE_FW.PHYRX1RSSI        RFE_FW.PHYRX0RSSI
    0x00007001,    //     RAM sparse region (address/value pairs, count = 2)
    0x680A0400,    //         RFE_RAM.TDCPLL
    0x681602E0,    //         RFE_RAM.K3AL
    0x68106000,    //     RAM 32-bit region (start address = 0x6810, count = 1)
    0x856B0383     //         RFE_RAM.K2AL             RFE_RAM.K2BL
};

// Configuration length: MAIN
const uint32_t LRF_mainRegConfig_omsUlTx_byteCount = sizeof(LRF_mainRegConfig_omsUlTx);

// TRX_TxPowerLevels data structure
const TRX_TxPowerLevels TRX_txPowerLevels_omsUlTx = {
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
const TRX_TxPowerLevels TRX_txPowerLevelsHigh_omsUlTx = {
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

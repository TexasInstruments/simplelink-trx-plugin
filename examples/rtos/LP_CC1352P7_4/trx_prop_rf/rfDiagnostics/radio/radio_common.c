#include "radio.h"
#include "radio_pvt.h"
#include "radio_common.h"
#include <ti/trx/host/trx_host.h>

#include <string.h>

/** Global multi-radio functions object. */
Radio_All_Fxns allRadios[NUM_RADIOS];

/** Global radio ID */
#ifdef NO_BUILTIN_RADIO
Radio_Id currentRadio = RADIO_ID_TRX;
#else
Radio_Id currentRadio = RADIO_ID_DEFAULT;
#endif

bool Radio_verifyRadioId(Radio_Id id){
    return ((id <= NUM_RADIOS) && (id > 0));
}

void Radio_setCurrentRadio(Radio_Id id){
    currentRadio = id;
}

Radio_Id Radio_getCurrentRadio(void){
    return (currentRadio);
}

#ifndef NO_BUILTIN_RADIO
extern void Radio_Builtin_registerFxns(Radio_Fxns *fxns);
#endif
#if defined(DUAL_RADIOS)
extern void Radio_Trx_registerFxns(Radio_All_Fxns *fxns);
#endif

void Radio_Init(void)
{
    static bool firstTime = true;
    if(firstTime){
#ifdef NO_BUILTIN_RADIO
        memset(&allRadios[RADIO_ID_BUILTIN-1], 0, sizeof(allRadios[RADIO_ID_BUILTIN-1]));
#else
        Radio_Builtin_registerFxns(&allRadios[RADIO_ID_BUILTIN-1].basic);
        memset(&allRadios[RADIO_ID_BUILTIN-1].ext, 0, sizeof(allRadios[RADIO_ID_BUILTIN-1].ext));
#endif
#if defined(DUAL_RADIOS)
        Radio_Trx_registerFxns(&allRadios[RADIO_ID_TRX-1]);
#endif
        firstTime = false;
    }
    if (allRadios[currentRadio-1].basic.init != NULL){
        allRadios[currentRadio-1].basic.init();
    }
}

bool Radio_setupPhy(uint8_t phyIndex, uint8_t phyIndex2){
    if (allRadios[currentRadio-1].basic.setupPhy == NULL){
        return false;
    }
    else{
        return allRadios[currentRadio-1].basic.setupPhy(phyIndex, phyIndex2);
    }
}

bool Radio_enableMdr(uint8_t region){
    if (allRadios[currentRadio-1].basic.enableMdr == NULL){
        return false;
    }
    else{
        return(allRadios[currentRadio-1].basic.enableMdr(region));
    }
}

bool Radio_packetTx(uint16_t numPkts, uint32_t *pktLen){
    if (allRadios[currentRadio-1].basic.packetTx == NULL){
        return false;
    }
    else{
        return(allRadios[currentRadio-1].basic.packetTx(numPkts, pktLen));
    }
}

bool Radio_packetRx(uint16_t pktLen){
    if (allRadios[currentRadio-1].basic.packetRx == NULL){
        return false;
    }
    else{
        return(allRadios[currentRadio-1].basic.packetRx(pktLen));
    }
}

bool Radio_packetMdrTx(uint16_t numPkts, uint32_t *pktLen){
    if (allRadios[currentRadio-1].basic.packetMdrTx == NULL){
        return false;
    }
    else{
        return(allRadios[currentRadio-1].basic.packetMdrTx(numPkts, pktLen));
    }
}

bool Radio_packetMdrRx(uint16_t pktLen){
    if (allRadios[currentRadio-1].basic.packetMdrRx == NULL){
        return false;
    }
    else{
        return(allRadios[currentRadio-1].basic.packetMdrRx(pktLen));
    }
}

bool Radio_packetMdrCsTx(uint16_t numPkts, uint32_t *pktLen){
    if (allRadios[currentRadio-1].basic.packetMdrCsTx == NULL){
        return false;
    }
    else{
        return(allRadios[currentRadio-1].basic.packetMdrCsTx(numPkts, pktLen));
    }
}

bool Radio_packetCsTx(uint16_t numPkts, uint32_t *pktLen){
    if (allRadios[currentRadio-1].basic.packetCsTx == NULL){
        return false;
    }
    else{
        return(allRadios[currentRadio-1].basic.packetCsTx(numPkts, pktLen));
    }
}

bool Radio_contTx(bool cw){
    if (allRadios[currentRadio-1].basic.contTx == NULL){
        return false;
    }
    else{
        return(allRadios[currentRadio-1].basic.contTx(cw));
    }
}

bool Radio_contRx(void){
    if (allRadios[currentRadio-1].basic.contRx == NULL){
        return false;
    }
    else{
        return(allRadios[currentRadio-1].basic.contRx());
    }
}

void Radio_setFreq(uint32_t freq, uint32_t mdrFreq){
    if (allRadios[currentRadio-1].basic.setFreq == NULL){
        return;
    }
    else{
        allRadios[currentRadio-1].basic.setFreq(freq,mdrFreq);
    }
}

void Radio_getFreq(RF_Frequency *freqs){
    if (allRadios[currentRadio-1].basic.getFreq == NULL){
        freqs->freq = RADIO_ERROR_VALUE;
        freqs->mdrFreq = RADIO_ERROR_VALUE;
        return;
    }
    else{
        allRadios[currentRadio-1].basic.getFreq(freqs);
    }
}

bool Radio_setPower(int8_t i8TxPowerDbm){
    if (allRadios[currentRadio-1].basic.setPower == NULL){
        return false;
    }
    else{
        return(allRadios[currentRadio-1].basic.setPower(i8TxPowerDbm));
    }
}

int8_t Radio_getPower(void){
    if (allRadios[currentRadio-1].basic.getPower == NULL){
        return RADIO_ERROR_VALUE;
    }
    else{
        return(allRadios[currentRadio-1].basic.getPower());
    }
}

int8_t Radio_getCurrentRssi(void){
    if (allRadios[currentRadio-1].basic.getCurrentRssi == NULL){
        return RADIO_ERROR_VALUE;
    }
    else{
        return(allRadios[currentRadio-1].basic.getCurrentRssi());
    }
}

int32_t Radio_getAvgRssi(void){
    if (allRadios[currentRadio-1].basic.getAvgRssi == NULL){
        return RADIO_ERROR_VALUE;
    }
    else{
        return(allRadios[currentRadio-1].basic.getAvgRssi());
    }
}

int8_t Radio_getMinRssi(void){
    if (allRadios[currentRadio-1].basic.getMinRssi == NULL){
        return RADIO_ERROR_VALUE;
    }
    else{
        return(allRadios[currentRadio-1].basic.getMinRssi());
    }
}

int8_t Radio_getMaxRssi(void){
    if (allRadios[currentRadio-1].basic.getMaxRssi == NULL){
        return RADIO_ERROR_VALUE;
    }
    else{
        return(allRadios[currentRadio-1].basic.getMaxRssi());
    }
}

void Radio_cancelRx(void){
    if (allRadios[currentRadio-1].basic.cancelRx == NULL){
        return;
    }
    else{
        allRadios[currentRadio-1].basic.cancelRx();
    }
}

void Radio_cancelTx(void){
    if (allRadios[currentRadio-1].basic.cancelTx == NULL){
        return;
    }
    else{
        allRadios[currentRadio-1].basic.cancelTx();
    }
}

uint16_t Radio_getNumRxPackets(void){
    if (allRadios[currentRadio-1].basic.getNumRxPackets == NULL){
        return 0;
    }
    else{
        return(allRadios[currentRadio-1].basic.getNumRxPackets());
    }
}

uint16_t Radio_getNumRxPacketsNok(void){
    if (allRadios[currentRadio-1].basic.getNumRxPacketsNok == NULL){
        return 0;
    }
    else{
        return(allRadios[currentRadio-1].basic.getNumRxPacketsNok());
    }
}

uint16_t Radio_getNumRxSync(void){
    if (allRadios[currentRadio-1].basic.getNumRxSync == NULL){
        return 0;
    }
    else{
        return(allRadios[currentRadio-1].basic.getNumRxSync());
    }
}

uint8_t Radio_getRxPhyIndex(void){
    if (allRadios[currentRadio-1].basic.getRxPhyIndex == NULL){
        return 0;
    }
    else{
        return(allRadios[currentRadio-1].basic.getRxPhyIndex());
    }
}

bool Radio_checkPacketLength(uint32_t *perPktLen){
    if (allRadios[currentRadio-1].basic.checkPacketLength == NULL){
        return false;
    }
    else{
        return(allRadios[currentRadio-1].basic.checkPacketLength(perPktLen));
    }
}

uint8_t Radio_getNumSupportedPhys(void){
    if (allRadios[currentRadio-1].basic.getNumSupportedPhys == NULL){
        return 0;
    }
    else{
        return(allRadios[currentRadio-1].basic.getNumSupportedPhys());
    }
}

char *Radio_getPhyName(uint8_t phyIndex){
    if (allRadios[currentRadio-1].basic.getPhyName == NULL){
        return RADIO_UNSUPPORTED_CMD;
    }
    else{
        return(allRadios[currentRadio-1].basic.getPhyName(phyIndex));
    }
}

char *Radio_getRadioVersion(void){
    if (allRadios[currentRadio-1].basic.getRadioVersion == NULL){
        return RADIO_UNSUPPORTED_CMD;
    }
    else{
        return (allRadios[currentRadio-1].basic.getRadioVersion());
    }
}

/* Added functions, not present for builtin radio */
bool Radio_setPower0p5dBmStep(int8_t i8TxPower0p5)
{
    if (allRadios[currentRadio-1].ext.setPower0p5dBmStep == NULL){
        int8_t i8TxPower;
        if((i8TxPower0p5 == TRX_MAX_POWER) || (i8TxPower0p5 == TRX_MIN_POWER))
        {
            i8TxPower = i8TxPower0p5;
        }
        else
        {
             i8TxPower = i8TxPower0p5 / 2;
        }
        return Radio_setPower(i8TxPower);
    }
    else
    {
        return(allRadios[currentRadio-1].ext.setPower0p5dBmStep(i8TxPower0p5));
    }
}

extern int8_t Radio_getPower0p5dBmStep(void)
{
    if(allRadios[currentRadio-1].ext.getPower0p5dBmStep == NULL){
        int8_t i8TxPower = Radio_getPower();
        if(i8TxPower > 63 || i8TxPower < -63){
            return RADIO_ERROR_VALUE;
        }
        else{
            return(i8TxPower * 2);
        }
    }
    else
    {
        return(allRadios[currentRadio-1].ext.getPower0p5dBmStep());
    }
}

bool Radio_setActivePa(int8_t newPa)
{
    if(allRadios[currentRadio-1].ext.setActivePa == NULL){
        return false;
    }
    else{
        return(allRadios[currentRadio-1].ext.setActivePa(newPa));
    }
}

int8_t Radio_getActivePa(void)
{
    if(allRadios[currentRadio-1].ext.getActivePa == NULL){
        return RADIO_ERROR_VALUE;
    }
    else{
        return(allRadios[currentRadio-1].ext.getActivePa());
    }
}

bool Radio_setPaSelection(int8_t newPaSel)
{
    if(allRadios[currentRadio-1].ext.setPaSelection == NULL){
        return false;
    }
    else{
        return(allRadios[currentRadio-1].ext.setPaSelection(newPaSel));
    }
}

int8_t Radio_getPaSelection(void)
{
    if(allRadios[currentRadio-1].ext.getPaSelection == NULL){
        return RADIO_ERROR_VALUE;
    }
    else{
        return(allRadios[currentRadio-1].ext.getPaSelection());
    }
}

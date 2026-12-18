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

#ifndef RADIO_COMMON_H
#define RADIO_COMMON_H

#include <stdint.h>
#include <stdbool.h>
#include "radio.h"
#include "radio_pvt.h"

/** Structure defining all the virtual functions of the Radio Object, including added ones for TRX */
typedef struct Radio_All_Fxns_t{
    Radio_Fxns basic;
    struct Radio_Ext_Fxns_t {
        bool (*setPower0p5dBmStep)(int8_t i8TxPower0p5);
        int8_t (*getPower0p5dBmStep)(void);
        bool (*setActivePa)(int8_t newPa);
        int8_t (*getActivePa)(void);
        bool (*setPaSelection)(int8_t newPaSel);
        int8_t (*getPaSelection)(void);
    } ext;
}Radio_All_Fxns;

/* Global multi-radio functions object. */
extern Radio_All_Fxns allRadios[NUM_RADIOS];

/* Prototypes for the extended functions */

/***************************************************************************************************
 *
 * Set the TX Power with 0.5 dBm resolution
 *
 * param i8TxPower0p5 - Twice the TX power in dBm
 *
 * return true or false, depending on success or not
 *
 ***************************************************************************************************/
extern bool Radio_setPower0p5dBmStep(int8_t i8TxPower0p5);

/***************************************************************************************************
 *
 * Get the current TX power
 *
 * param none
 *
 * return twice the TX power in dBm, or RADIO_ERROR_VALUE if the TX Power cannot be determined
 *
 ***************************************************************************************************/
extern int8_t Radio_getPower0p5dBmStep(void);

/***************************************************************************************************
 *
 * Set the active PA
 *
 * param newPa - the new active PA
 *
 * return true or false, depending on success or not
 *
 ***************************************************************************************************/
extern bool Radio_setActivePa(int8_t newPa);

/***************************************************************************************************
 *
 * Get the active PA
 *
 * param none
 *
 * return the active PA, or RADIO_ERROR_VALUE if the active PA cannot be determined
 *
 ***************************************************************************************************/
extern int8_t Radio_getActivePa(void);

/***************************************************************************************************
 *
 * Set the PA selection
 *
 * param newPaSel - the new PA selection value
 *
 * return true or false, depending on success or not
 *
 ***************************************************************************************************/
extern bool Radio_setPaSelection(int8_t newPaSel);

/***************************************************************************************************
 *
 * Get the current PA selection
 *
 * param none
 *
 * return the PA selection, or RADIO_ERROR_VALUE if the PA selection cannot be determined
 *
 ***************************************************************************************************/
extern int8_t Radio_getPaSelection(void);

#endif // RADIO_TRX_H


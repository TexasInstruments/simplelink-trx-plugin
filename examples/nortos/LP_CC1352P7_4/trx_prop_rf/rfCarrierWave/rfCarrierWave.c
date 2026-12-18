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

/***** Defines *****/

// Slot for the TX cmd. Can be anything in the range 0, TRX_MAX_NUM_COMMANDS excluding TRX_MAX_NUM_COMMANDS
#define TX_CMD_SLOT      (0U)

// ID of the PHY configuration on the TRX. Can be anything in the range 1, TRX_MAX_CONFIGURATIONS inclusive
#define RF_CONFIG_ID     (1U)

/***** Prototypes *****/

static void generalCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                            TRX_Request *request, uint64_t events, uintptr_t arg);

static void configCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                                        TRX_Request *request, uint64_t events, uintptr_t arg);

static void transmitTestCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                                 TRX_Request *request, uint64_t events, uintptr_t arg);

static void storeDeviceConfigCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                                 TRX_Request *request, uint64_t events, uintptr_t arg);

/***** Variable declarations *****/

/* Semaphore signaling configurations were submitted to the TRX */
SemaphoreP_Handle configSem;

/* Semaphore signaling the device configuration was stored on the TRX */
SemaphoreP_Handle deviceConfigStoreCompleteSem;

// LRF register configurations
#include "rfconfig/BP_CC140XP_X_FE/rcl_settings_wisun_hash.h"
#define RF_CONFIG_SIZE (LRF_mainRegConfig_byteCount)
#define RF_CONFIG_PTR  ((uint8_t *)LRF_mainRegConfig)
#define FE_CONFIG_SIZE (LRF_frontendRegConfig_byteCount)
#define FE_CONFIG_PTR  ((uint8_t *)LRF_frontendRegConfig)


/* Handle to the RF driver object */
TRX_Host_Handle trxHostHandle;

/* Global Transmit command */
TRX_Request_CommandStore cmdTxTest;

/***** Function definitions *****/

static void storeDeviceConfigCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                                      TRX_Request *request, uint64_t events, uintptr_t arg)
{
    /* If this loops, something went wrong when a TRX_Request_DeviceConfigStore
     * was sent to the TRX */
    while(TRX_EventLastStatusError & events);

    if(TRX_EventDeviceConfigStoreComplete & events)
    {
        SemaphoreP_post(deviceConfigStoreCompleteSem);
    }
    if(TRX_EventDeviceConfigPersistComplete & events)
    {
        SemaphoreP_post(deviceConfigStoreCompleteSem);
    }
}

static void generalCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                            TRX_Request *request, uint64_t events, uintptr_t arg)
{
    /* If this loops, a typical application should post a semaphore and
     * call TRX_Host_eraseNv() */
    while(events & TRX_EventNvCorrupt);

    /* If this loops, a typical application should post a semaphore and
     * call TRX_Host_close(), then re-initialize the TRX */
    while(events & TRX_EventTransportError);
}

static void configCallback(TRX_Host_Handle handle, uintptr_t pConfigData,
                           TRX_Request *request, uint64_t events, uintptr_t arg)
{
    /* If this loops, something went wrong when a TRX_Request_ConfigStore was
     * sent to the TRX */
    while(TRX_EventLastStatusError & events);

    if(TRX_EventNvEraseComplete & events)
    {
        SemaphoreP_post(configSem);
    }

    if(TRX_EventConfigStoreComplete & events)
    {
        // Would typically post a semaphore being pended on elsewhere
        SemaphoreP_post(configSem);
    }

    if(TRX_EventConfigPersistComplete & events)
    {
        SemaphoreP_post(configSem);
    }
}

static void transmitTestCallback(TRX_Host_Handle handle, uintptr_t pCmdStore,
                                 TRX_Request *request, uint64_t events, uintptr_t arg)
{
    /* If this loops, something went wrong when the cmd was being stored or
     * submitted on the TRX */
    while(TRX_EventLastStatusError & events);

    if(TRX_EventCmdStatus & events)
    {
        /* Something went wrong check pCmdStatusRequest->status for the reason */
        TRX_Request_CommandStatus *pCmdStatusRequest = (TRX_Request_CommandStatus *)request;
        (void)pCmdStatusRequest;
    }
}

void *mainThread(void *arg0)
{
    /* Initialize the configuration semaphore */
    SemaphoreP_Params semParamsConfig;
    SemaphoreP_Params_init(&semParamsConfig);
    configSem = SemaphoreP_create(0,&semParamsConfig);

    /* Initialize the store device config complete semaphore */
    SemaphoreP_Params semParamsDeviceConfigStoreComplete;
    SemaphoreP_Params_init(&semParamsDeviceConfigStoreComplete);
    deviceConfigStoreCompleteSem = SemaphoreP_create(0, &semParamsDeviceConfigStoreComplete);

    /* Init the RF driver */
    TRX_Host_Params params = {
        .bitRate = PLATFORM_DEFAULT_SPI_BITRATE,
        .generalCb = generalCallback,
        .arg = (uintptr_t)NULL
    };

    trxHostHandle = TRX_Host_open(&params);

    TRX_Host_Status status;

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
        status = TRX_Host_storeConfig(trxHostHandle, TRX_CONFIG_ID_FRONTEND, FE_CONFIG_PTR, FE_CONFIG_SIZE,
                                      (LRF_frontendRegConfig_HASH ^ deviceConfigHash), true, configCallback, TRX_EventConfigStoreComplete | TRX_EventConfigPersistComplete);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);
        status = TRX_Host_persistConfig(trxHostHandle, TRX_CONFIG_ID_FRONTEND);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);

        /* Load the phy configuration */
        status = TRX_Host_storeConfig(trxHostHandle, RF_CONFIG_ID,
                                      RF_CONFIG_PTR, RF_CONFIG_SIZE,
                                      LRF_mainRegConfig_HASH, false, configCallback,
                                      TRX_EventConfigStoreComplete | TRX_EventConfigPersistComplete);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);

        status = TRX_Host_persistConfig(trxHostHandle, RF_CONFIG_ID);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(configSem, SemaphoreP_WAIT_FOREVER);
    }

    /* Create a Tx Test command */
    cmdTxTest.slot = TX_CMD_SLOT;
    cmdTxTest.cmd_id = TRX_RadioCommand_TransmitTest;
    cmdTxTest.enable_on_true = false;
    cmdTxTest.enable_on_false = false;
    cmdTxTest.enable_on_compare = false;
    cmdTxTest.trigger = Command_Trigger_Immediate;
    cmdTxTest.conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
    cmdTxTest.allow_delay = false;
    cmdTxTest.params.txTest.phy0.config_id = RF_CONFIG_ID;
    cmdTxTest.params.txTest.phy0.option_mask = TRX_PHY_FEATURE_FSK_MODE_2B;
    cmdTxTest.params.tx.pa = TRX_TxPa_High; //see also TRX_TxPa in TRX.h
    cmdTxTest.params.txTest.frequency = 920600;
    cmdTxTest.params.txTest.modem = TRX_RadioCommand_Modem_FSK;
    //cmdTxTest.params.txTest.power.rawValue = TRX_MAX_POWER;
    cmdTxTest.params.txTest.power.dBm = 21; //21 dBm, 
    cmdTxTest.params.txTest.power.fraction = 1; // +0.5 dBm. Total power = 21.5dBm
    cmdTxTest.params.txTest.mode = TRX_TxTestMode_Unmodulated; // Unmodulated carrier wave at center frequency
    cmdTxTest.params.txTest.pattern = 0U; // 1-byte pattern modulated during transmission. Only used if mode = TRX_TxTestMode_Modulated

    /* Store the TX Test command to the TRX and submit it to the radio */
    status = TRX_Host_storeCmds(trxHostHandle, &cmdTxTest, 1U, &cmdTxTest,
                                transmitTestCallback, TRX_EventCmdStatus);
    while(TRX_Host_Success != status);

    /* TX Test command transmits forever */
    while(1);
}

/**
 * @file TransponderMgmt.c
 * @brief Main transponder management - 10Hz cyclic execution
 */

#include "TransponderMgmt.h"
#include "TransponderAcknowledge.h"
#include "TransponderBuiltInTests.h"
#include "TransponderIcd.h"
#include "WCET.h"
#include "HealthMonitor.h"
#include "CCDL.h"

static uint8_t cycleCounter = 0;
static bool transponderInitialized = false;

/**
 * @brief Initialize transponder management module
 */
void TransponderMgmt_Init(void)
{
    cycleCounter = 0;
    transponderInitialized = false;
    TransponderAck_Init();
    TransponderBIT_Init();
}

/**
 * @brief Main 10Hz cyclic function for transponder management
 */
void TransponderMgmt_Cyclic(void)
{
    WCET_START();

    cycleCounter++;

    /* Wait for 10 cycles before starting transponder communication */
    if (cycleCounter < 10U)
    {
        WCET_END();
        return;
    }

    /* Process CCDL messages */
    CCDL_Status_t ccdlStatus = CCDL_GetStatus();
    if (ccdlStatus == CCDL_CRC_FAILURE)
    {
        HM_RaiseError(HM_ERR_CCDL_CRC, HM_SEVERITY_MAJOR);
        WCET_END();
        return;
    }

    /* Process transponder acknowledge */
    TransponderAck_Process();

    /* Run Built-In Tests */
    TransponderBIT_Cyclic();

    WCET_END();
}

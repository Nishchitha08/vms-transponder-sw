/**
 * @file TransponderBuiltInTests.c
 * @brief PBIT and CBIT for transponder health monitoring
 */

#include "TransponderBuiltInTests.h"
#include "HealthMonitor.h"

static TransponderBIT_Status_t pbitStatus = BIT_STATUS_NOT_RUN;
static TransponderBIT_Status_t cbitStatus = BIT_STATUS_NOT_RUN;

/**
 * @brief Initialize Built-In Test module
 */
void TransponderBIT_Init(void)
{
    pbitStatus = BIT_STATUS_NOT_RUN;
    cbitStatus = BIT_STATUS_NOT_RUN;
}

/**
 * @brief Run Power-on BIT
 * @return BIT status result
 */
TransponderBIT_Status_t TransponderBIT_RunPBIT(void)
{
    if (!Transponder_HW_SelfTest())
    {
        pbitStatus = BIT_STATUS_FAIL;
        HM_RaiseError(HM_ERR_XPDR_PBIT_FAIL, HM_SEVERITY_CRITICAL);
        return BIT_STATUS_FAIL;
    }

    pbitStatus = BIT_STATUS_PASS;
    return BIT_STATUS_PASS;
}

/**
 * @brief Cyclic BIT execution (called every 10Hz cycle)
 */
void TransponderBIT_Cyclic(void)
{
    if (!Transponder_IsCommLinkActive())
    {
        cbitStatus = BIT_STATUS_FAIL;
        /* HM error removed - redundant with timeout/ack failure HM error */
        return;
    }

    cbitStatus = BIT_STATUS_PASS;
}

/**
 * @brief Get current PBIT status
 */
TransponderBIT_Status_t TransponderBIT_GetPbitStatus(void)
{
    return pbitStatus;
}

/**
 * @brief Get current CBIT status
 */
TransponderBIT_Status_t TransponderBIT_GetCbitStatus(void)
{
    return cbitStatus;
}

/**
 * @file TransponderAcknowledge.c
 * @brief Handles acknowledge/NACK for transponder commands
 */

#include "TransponderAcknowledge.h"
#include "HealthMonitor.h"

#define ACK_TIMEOUT_CYCLES  (50U)

static uint16_t ackWaitCounter = 0U;
static bool     waitingForAck = false;
static uint8_t  lastCommandId = 0U;

/**
 * @brief Initialize acknowledge handler
 */
void TransponderAck_Init(void)
{
    ackWaitCounter = 0U;
    waitingForAck  = false;
    lastCommandId  = 0U;
}

/**
 * @brief Process acknowledge state machine
 */
void  TransponderAck_Process(void)
{
    if (!waitingForAck)
    {
        return;
    }

    ackWaitCounter++;

    if (ackWaitCounter >= ACK_TIMEOUT_CYCLES)
    {
        /* Timeout - no acknowledge received */
        HM_RaiseError(HM_ERR_XPDR_ACK_TIMEOUT, HM_SEVERITY_MAJOR);
        waitingForAck = false;
        ackWaitCounter = 0U;
    }
}

/**
 * @brief Send a command and wait for acknowledge
 * @param commandId Command identifier
 * @return true if command was sent successfully
 */
bool TransponderAck_SendCommand(uint8_t commandId)
{
    if (waitingForAck)
    {
        return false;
    }

    lastCommandId = commandId;
    waitingForAck = true;
    ackWaitCounter = 0U;

    return true;
}

/**
 * @brief Handle received acknowledge
 * @param commandId Acknowledged command ID
 */
void TransponderAck_HandleResponse(uint8_t commandId)
{
    if (commandId == lastCommandId)
    {
        waitingForAck = false;
        ackWaitCounter = 0U;
    }
}

/**
 * @file TransponderAcknowledge.h
 * @brief Transponder Acknowledge handling header
 */

#ifndef TRANSPONDER_ACKNOWLEDGE_H
#define TRANSPONDER_ACKNOWLEDGE_H

#include <stdint.h>
#include <stdbool.h>

void TransponderAck_Init(void);
void  TransponderAck_Process(void);
bool TransponderAck_SendCommand(uint8_t commandId);
void TransponderAck_HandleResponse(uint8_t  commandId);

#endif /* TRANSPONDER_ACKNOWLEDGE_H */

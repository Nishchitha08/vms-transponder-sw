/**
 * @file TransponderMgmt.h
 * @brief Transponder Management module header
 */

#ifndef TRANSPONDER_MGMT_H
#define TRANSPONDER_MGMT_H

#include <stdint.h>
#include <stdbool.h>

/* Transponder states */
typedef enum
{
    XPDR_STATE_OFF = 0,
    XPDR_STATE_STANDBY,
    XPDR_STATE_ACTIVE,
    XPDR_STATE_MAX
} Transponder_State_t;

/* Public function prototypes */
void TransponderMgmt_Init(void);
void TransponderMgmt_Cyclic(void);

#endif /* TRANSPONDER_MGMT_H */

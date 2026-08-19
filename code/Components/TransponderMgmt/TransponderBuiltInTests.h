/**
 * @file TransponderBuiltInTests.h
 * @brief Transponder Built-In Tests header
 */

#ifndef TRANSPONDER_BUILT_IN_TESTS_H
#define TRANSPONDER_BUILT_IN_TESTS_H

#include <stdint.h>
#include <stdbool.h>

typedef enum
{
    BIT_STATUS_NOT_RUN = 0,
    BIT_STATUS_PASS,
    BIT_STATUS_FAIL
} TransponderBIT_Status_t;

void TransponderBIT_Init(void);
TransponderBIT_Status_t TransponderBIT_RunPBIT(void);
void TransponderBIT_Cyclic(void);
TransponderBIT_Status_t TransponderBIT_GetPbitStatus(void);
TransponderBIT_Status_t TransponderBIT_GetCbitStatus(void);

#endif /* TRANSPONDER_BUILT_IN_TESTS_H */

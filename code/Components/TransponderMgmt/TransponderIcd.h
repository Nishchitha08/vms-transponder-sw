/**
 * @file TransponderIcd.h
 * @brief Transponder ICD encode/decode header
 */

#ifndef TRANSPONDER_ICD_H
#define TRANSPONDER_ICD_H

#include <stdint.h>
#include <stdbool.h>

typedef struct
{
    float groundTrack;    /* Ground track in RAD */
    float airspeed;       /* Airspeed in m/s */
    float altitude;       /* Altitude in meters */
} TransponderInput_t;

typedef struct
{
    bool extSquitterEnable;
    uint8_t emergencyStatus;
    bool identPositionFeature;
    uint16_t squawkCode;
} TransponderConfig_t;

void TransponderIcd_EncodePosition(const TransponderInput_t* pInput, uint8_t* pOutput);
void TransponderIcd_EncodeControl(const TransponderConfig_t* pConfig, uint8_t* pOutput);

#endif /* TRANSPONDER_ICD_H */

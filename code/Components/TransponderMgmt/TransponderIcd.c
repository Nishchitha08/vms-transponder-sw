/**
 * @file TransponderIcd.c
 * @brief ICD encode/decode logic for ADS-B transponder messages
 */

#include "TransponderIcd.h"
#include <math.h>

#define RAD_TO_DEG  (57.2957795f)
#define KNOTS_TO_MPS (0.514444f)

/**
 * @brief Encode ADS-B position message
 * @param pInput Pointer to input data (from NSE/SolSel)
 * @param pOutput Pointer to output buffer (ICD format)
 */
void TransponderIcd_EncodePosition(const TransponderInput_t* pInput, uint8_t* pOutput)
{
    /* Ground Track: input is in RAD, ICD requires degrees */
    float groundTrackDeg = pInput->groundTrack * RAD_TO_DEG;
    uint16_t groundTrackEncoded = (uint16_t)(groundTrackDeg * 128.0f / 360.0f);

    pOutput[0] = (uint8_t)(groundTrackEncoded >> 8);
    pOutput[1] = (uint8_t)(groundTrackEncoded & 0xFF);

    /* Airspeed: input is in m/s, ICD requires knots */
    float airspeedKnots = pInput->airspeed / KNOTS_TO_MPS;
    uint16_t airspeedEncoded = (uint16_t)(airspeedKnots);

    pOutput[2] = (uint8_t)(airspeedEncoded >> 8);
    pOutput[3] = (uint8_t)(airspeedEncoded & 0xFF);

    /* Altitude: input is in meters, ICD requires feet */
    float altitudeFeet = pInput->altitude * 3.28084f;
    uint16_t altitudeEncoded = (uint16_t)((altitudeFeet + 1000.0f) / 25.0f);

    pOutput[4] = (uint8_t)(altitudeEncoded >> 8);
    pOutput[5] = (uint8_t)(altitudeEncoded & 0xFF);
}

/**
 * @brief Encode transponder control message
 * @param pConfig Transponder configuration
 * @param pOutput Output buffer
 */
void TransponderIcd_EncodeControl(const TransponderConfig_t* pConfig, uint8_t* pOutput)
{
    pOutput[0] = 0x00; /* Store Power Up State */
    pOutput[1] = pConfig->extSquitterEnable ? 0x01 : 0x00;
    pOutput[2] = pConfig->emergencyStatus;
    pOutput[3] = pConfig->identPositionFeature ? 0x01 : 0x00;
    pOutput[4] = (uint8_t)(pConfig->squawkCode >> 8);
    pOutput[5] = (uint8_t)(pConfig->squawkCode & 0xFF);
}

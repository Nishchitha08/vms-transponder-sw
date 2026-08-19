/**
 * @file TransponderMgmt_EncodeMsg_test.c
 * @brief Unit tests for transponder ICD encode logic
 */

#include "unity.h"
#include "TransponderIcd.h"

void setUp(void) {}
void tearDown(void) {}

/**
 * @brief Test ground track encoding (RAD to DEG conversion)
 */
void test_EncodePosition_GroundTrack_180Deg(void)
{
    TransponderInput_t input = {0};
    uint8_t output[6] = {0};

    input.groundTrack = 3.14159f;  /* 180 deg in RAD */
    input.airspeed = 0.0f;
    input.altitude = 0.0f;

    TransponderIcd_EncodePosition(&input, output);

    TEST_ASSERT_EQUAL_HEX8(0x00, output[0]);
    TEST_ASSERT_EQUAL_HEX8(0x40, output[1]);
}

/**
 * @brief Test airspeed encoding (m/s to knots conversion)
 */
void test_EncodePosition_Airspeed_100Knots(void)
{
    TransponderInput_t input = {0};
    uint8_t output[6] = {0};

    input.groundTrack = 0.0f;
    input.airspeed = 51.4444f;  /* 100 knots in m/s */
    input.altitude = 0.0f;

    TransponderIcd_EncodePosition(&input, output);

    TEST_ASSERT_EQUAL_HEX8(0x00, output[2]);
    TEST_ASSERT_EQUAL_HEX8(0x64, output[3]);
}

/**
 * @brief Test altitude encoding (meters to feet)
 */
void test_EncodePosition_Altitude_1000Feet(void)
{
    TransponderInput_t input = {0};
    uint8_t output[6] = {0};

    input.groundTrack = 0.0f;
    input.airspeed = 0.0f;
    input.altitude = 304.8f;  /* 1000 feet in meters */

    TransponderIcd_EncodePosition(&input, output);

    TEST_ASSERT_EQUAL_HEX8(0x00, output[4]);
    TEST_ASSERT_EQUAL_HEX8(0x50, output[5]);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_EncodePosition_GroundTrack_180Deg);
    RUN_TEST(test_EncodePosition_Airspeed_100Knots);
    RUN_TEST(test_EncodePosition_Altitude_1000Feet);
    return UNITY_END();
}

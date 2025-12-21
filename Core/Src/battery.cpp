/*
 * battery.cpp
 *
 *  Created on: Dec 20, 2025
 *      Author: peral
 */

#include "battery.hpp"

#include "adc.h"

static float readAdcVoltage()
{
    HAL_ADC_Start(&hadc1);

    if (HAL_ADC_PollForConversion(&hadc1, 10) != HAL_OK) {
        HAL_ADC_Stop(&hadc1);
        return -1.0f;
    }

    uint32_t raw = HAL_ADC_GetValue(&hadc1);
    HAL_ADC_Stop(&hadc1);

    return (raw * 3.3f) / 4095.0f;
}

BatteryLevel getBatteryLevel()
{
    constexpr float R_TOP = 30000.0f;
    constexpr float R_BOTTOM = 11000.0f;
    constexpr float DIVIDER_FACTOR = (R_TOP + R_BOTTOM) / R_BOTTOM;

    float v_adc = readAdcVoltage();
    if (v_adc < 0.0f)
        return BatteryLevel::LOW;

    float v_bat = v_adc * DIVIDER_FACTOR;

    if (v_bat >= 8.0f)
        return BatteryLevel::HIGH;
    else if (v_bat >= 7.0f)
        return BatteryLevel::MEDIUM;
    else
        return BatteryLevel::LOW;
}



/*
 * sound.cpp
 *
 *  Created on: Dec 20, 2025
 *      Author: peral
 */

#include "sound.hpp"

#include "tim.h"

static uint32_t soundEndTick = 0;
static bool soundActive = false;

static void playTone(uint32_t freqHz, uint32_t durationMs)
{
    const uint32_t arr = 65535;

    uint32_t psc = (84000000 / (freqHz * (arr + 1))) - 1;

    __HAL_TIM_SET_PRESCALER(&htim3, psc);
    __HAL_TIM_SET_AUTORELOAD(&htim3, arr);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 500);

    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);

    soundEndTick = HAL_GetTick() + durationMs;
    soundActive = true;
}

void soundUpdate()
{
    if (soundActive && (int32_t)(HAL_GetTick() - soundEndTick) >= 0) {
        HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_3);
        soundActive = false;
    }
}

void soundMove()
{
    playTone(1200, 20);   // short click
}

void soundEat()
{
    playTone(600, 80);    // lower, longer beep
}

void soundGameOver()
{
    playTone(300, 300);   // long low tone
}



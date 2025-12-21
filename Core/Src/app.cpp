#include "app.hpp"

#include "display.hpp"
#include "game.hpp"
#include "tilt_direction.hpp"
#include "sound.hpp"
#include "battery.hpp"

#include "stm32f4xx_hal.h"
#include "spi.h"
#include "adc.h"
#include "tim.h"

#include "stdio.h"

static uint8_t tiltDirectionToUint8(TiltDirection tilt) {
	uint8_t dir = 255;
	switch (tilt) {
		case TiltDirection::TILT_FRONT:  dir = 1; break;
		case TiltDirection::TILT_BACK:   dir = 0; break;
		case TiltDirection::TILT_LEFT:   dir = 3; break;
		case TiltDirection::TILT_RIGHT:  dir = 2; break;
		case TiltDirection::TILT_NONE:
		default:
			break;
	}
	return dir;
}

static uint32_t getSnakeDelay(const SnakeGame &game) {
    const uint32_t baseDelay = 500;  // starting speed in ms
    const int minDelay  = 100;   // fastest allowed speed
    const uint8_t  length     = game.getSnakeLength();
    const uint8_t snakeInitLength = 3;

    int delay = baseDelay - (length - snakeInitLength) * 5; // accelerate by 5ms per eaten food
    if (delay < minDelay)
        delay = minDelay;

    return delay;
}


void toggleAllLeds()
{
    HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12);
}

void soundTestStart()
{
	uint32_t arr = 65535;
	uint32_t psc = (84000000 / (200 * (arr + 1))) - 1;
	__HAL_TIM_SET_PRESCALER(&htim3, psc);
	__HAL_TIM_SET_AUTORELOAD(&htim3, arr);
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 50); // 50% dutyy
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
}

void soundTestStop()
{
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
}

static void updateBatteryLeds()
{
    BatteryLevel level = getBatteryLevel();

    HAL_GPIO_WritePin(GPIOC,
        GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12,
        GPIO_PIN_RESET);

    switch (level) {
        case BatteryLevel::HIGH:
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, GPIO_PIN_SET); // green
            break;

        case BatteryLevel::MEDIUM:
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_11, GPIO_PIN_SET); // yellow
            break;

        case BatteryLevel::LOW:
        default:
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_12, GPIO_PIN_SET); // red
            break;
    }
}


extern "C" void run() {
    Display lcd(&hspi1);
    initMPU6050();

    SnakeGame game(lcd);

    uint32_t lastBatMs   = 0;
    uint32_t lastGameMs  = 0;
    uint32_t tickNow     = 0;

    while (1)
    {
        tickNow = HAL_GetTick();

        if (tickNow - lastBatMs >= 10000) {
            updateBatteryLeds();
            lastBatMs = tickNow;
        }

        uint32_t snakeDelay = getSnakeDelay(game);
        if (tickNow - lastGameMs >= snakeDelay) {
            lastGameMs = tickNow;

            TiltDirection tilt = getTiltDirection();
			uint8_t dir = tiltDirectionToUint8(tilt);
			if (dir != 255)
				game.onInput(dir);

            RenderDiff diff = game.update();

            if (diff.gameOver) {
                soundGameOver();
            } else {
                if (diff.drawHead)
                    soundMove();
                if (diff.drawFood)
                    soundEat();
            }

            game.render(diff);
        }
        soundUpdate();
    }
}


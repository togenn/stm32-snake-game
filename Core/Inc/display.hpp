#pragma once

#include "st7735.h"
#include "stm32f4xx_hal.h"

#define ST7735_BLACK       0x0000
#define ST7735_BLUE        0x001F
#define ST7735_RED         0xF800
#define ST7735_GREEN       0x07E0
#define ST7735_CYAN        0x07FF
#define ST7735_MAGENTA     0xF81F
#define ST7735_YELLOW      0xFFE0
#define ST7735_WHITE       0xFFFF
#define ST7735_GRAY        0x8410
#define ST7735_ORANGE      0xFD20
#define ST7735_PINK        0xF81F
#define ST7735_PURPLE      0x780F
#define ST7735_BROWN       0xA145

class Display
{
public:
    explicit Display(SPI_HandleTypeDef* spiHandle);

    void clear(uint16_t color);
    void drawPixel(uint16_t x, uint16_t y, uint16_t color);
    void fillRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color);
    void drawRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color);
    void drawLineH(uint16_t x, uint16_t y, uint16_t length, uint16_t color);
    void drawLineV(uint16_t x, uint16_t y, uint16_t length, uint16_t color);

private:
    ST7735_Object_t lcd;
    SPI_HandleTypeDef* spiHandle;
    void registerIO();

    static int32_t ioInit();
    static int32_t ioDeInit();
    static int32_t ioGetTick();
    static int32_t ioSendData(uint8_t* data, uint32_t length);
    static int32_t ioWriteReg(uint8_t reg, uint8_t* data, uint32_t length);

    static Display* instance;
};

#include "display.hpp"

#define LCD_DC_GPIO_Port GPIOB
#define LCD_DC_Pin GPIO_PIN_4

#define LCD_RST_GPIO_Port GPIOA
#define LCD_RST_Pin GPIO_PIN_10

#define LCD_CS_GPIO_Port GPIOC
#define LCD_CS_Pin GPIO_PIN_4

#define LCD_LED_GPIO_Port GPIOB
#define LCD_LED_Pin GPIO_PIN_10

#define LCD_Select()   HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, GPIO_PIN_RESET)
#define LCD_Unselect() HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, GPIO_PIN_SET)
#define LCD_CommandMode() HAL_GPIO_WritePin(LCD_DC_GPIO_Port, LCD_DC_Pin, GPIO_PIN_RESET)
#define LCD_DataMode()    HAL_GPIO_WritePin(LCD_DC_GPIO_Port, LCD_DC_Pin, GPIO_PIN_SET)
#define LCD_Backlight_On() HAL_GPIO_WritePin(LCD_LED_GPIO_Port, LCD_LED_Pin, GPIO_PIN_SET)

Display* Display::instance = nullptr;

static void LCD_Reset()
{
    // Pull reset low
    HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_RESET);
    HAL_Delay(5);   // At least 1 ms, 5 is safe

    // Release reset high
    HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_SET);
    HAL_Delay(5);   // Allow panel to wake
}

Display::Display(SPI_HandleTypeDef* spiHandle)
    : spiHandle(spiHandle)
{
    instance = this;
    registerIO();
    LCD_Reset();
    int status = ST7735_Init(&lcd, ST7735_FORMAT_RBG565, ST7735_ORIENTATION_LANDSCAPE);
    LCD_Backlight_On();
    ST7735_LCD_Driver.DisplayOn(&lcd);
}

void Display::registerIO()
{
    ST7735_IO_t ioContext = {
        ioInit,
        ioDeInit,
        0,
        ioWriteReg,
        nullptr,
        ioSendData,
        nullptr,
        ioGetTick
    };

    ST7735_RegisterBusIO(&lcd, &ioContext);
}


int32_t Display::ioInit() { return ST7735_OK; }
int32_t Display::ioDeInit() { return ST7735_OK; }
int32_t Display::ioGetTick() { return HAL_GetTick(); }

int32_t Display::ioSendData(uint8_t* data, uint32_t length)
{
    if (!instance || !instance->spiHandle) return ST7735_ERROR;

    LCD_Select();
    LCD_DataMode();
    HAL_StatusTypeDef status = HAL_SPI_Transmit(instance->spiHandle, data, length, HAL_MAX_DELAY);
    LCD_Unselect();

    return (status == HAL_OK) ? ST7735_OK : ST7735_ERROR;
}

int32_t Display::ioWriteReg(uint8_t reg, uint8_t* data, uint32_t length)
{
    if (!instance || !instance->spiHandle) return ST7735_ERROR;

    LCD_Select();
    LCD_CommandMode();
    HAL_SPI_Transmit(instance->spiHandle, &reg, 1, HAL_MAX_DELAY);

    if (length > 0)
    {
        LCD_DataMode();
        HAL_SPI_Transmit(instance->spiHandle, data, length, HAL_MAX_DELAY);
    }

    LCD_Unselect();
    return ST7735_OK;
}


void Display::clear(uint16_t color)
{
    ST7735_LCD_Driver.FillRect(&lcd, 0, 0, ST7735_WIDTH, ST7735_HEIGHT, color);
}

void Display::drawPixel(uint16_t x, uint16_t y, uint16_t color)
{
    ST7735_LCD_Driver.SetPixel(&lcd, x, y, color);
}

void Display::fillRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color)
{
    ST7735_LCD_Driver.FillRect(&lcd, x, y, width, height, color);
}

void Display::drawRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color)
{
    ST7735_LCD_Driver.DrawHLine(&lcd, x, y, width, color);
    ST7735_LCD_Driver.DrawHLine(&lcd, x, y + height - 1, width, color);
    ST7735_LCD_Driver.DrawVLine(&lcd, x, y, height, color);
    ST7735_LCD_Driver.DrawVLine(&lcd, x + width - 1, y, height, color);
}

void Display::drawLineH(uint16_t x, uint16_t y, uint16_t length, uint16_t color)
{
    ST7735_LCD_Driver.DrawHLine(&lcd, x, y, length, color);
}

void Display::drawLineV(uint16_t x, uint16_t y, uint16_t length, uint16_t color)
{
    ST7735_LCD_Driver.DrawVLine(&lcd, x, y, length, color);
}

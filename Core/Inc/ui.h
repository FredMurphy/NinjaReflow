/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __UI_H
#define __UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f0xx_hal.h"

#define TM16XX_CMD_DATA_AUTO 0x40
#define TM16XX_CMD_DATA_READ 0x42     // command to read data used on two wire interfaces of TM1637
#define TM16XX_CMD_DATA_FIXED 0x44
#define TM16XX_CMD_DISPLAY 0x80
#define TM16XX_CMD_ADDRESS 0xC0

#define DIGITS 8

typedef enum
{
    BUTTON_NONE = 0,
    BUTTON_DIAL_PRESS = 1<<0,
    BUTTON_TIME = 1<<1,
    BUTTON_TEMP = 1<<2,
    BUTTON_POWER = 1<<3,
    BUTTON_LIGHT = 1<<4
} UI_Buttons;

void ui_setup(GPIO_TypeDef* STB_Port, uint16_t STB_Pin, GPIO_TypeDef* CLK_Port, uint16_t CLK_Pin, GPIO_TypeDef* DIO_Port, uint16_t DIO_Pin);
void ui_brightness(uint8_t brightness);
void ui_clear();
void ui_show_time(uint16_t seconds);
void ui_show_temp(uint16_t temp, uint8_t showF);
void ui_show_cool();
void ui_show_end();
void ui_update();
UI_Buttons ui_get_buttons();

void ui_test();

#endif /* __UI_H */

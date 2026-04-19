#include "ui.h"
#include "stm32f0xx_hal_gpio.h"

GPIO_InitTypeDef DIO_AsOutput = {0, GPIO_MODE_OUTPUT_PP, GPIO_NOPULL, GPIO_SPEED_FREQ_LOW};
GPIO_InitTypeDef DIO_AsInput = {0, GPIO_MODE_INPUT, GPIO_PULLUP, GPIO_SPEED_FREQ_LOW};

GPIO_TypeDef* stb_Port;
uint16_t stb_Pin;
GPIO_TypeDef* clk_Port;
uint16_t clk_Pin;
GPIO_TypeDef* dio_Port;
uint16_t dio_Pin;

// The SP101 aligns each digit on a 16-bit boundary, so easiest to use 16-bit ints
uint16_t data[DIGITS];

uint16_t digits[] = {
    0b0000001111110000, // 0
    0b0000000110000000, // 1
    0b0000001101101000, // 2
    0b0000001111001000, // 3
    0b0000000110011000, // 4
    0b0000001011011000, // 5
    0b0000001011111000, // 6
    0b0000001110000000, // 7
    0b0000001111111000, // 8
    0b0000001111011000,  // 9
    0, // blank
    // So that we can display Cool and End. I'll only add letters as needed
    0b0000001001110000, // C
    0b0000000111101000, // d
    0b0000001001111000, // E
    0b0000000000110000, // l
    0b0000000010101000, // n
    0b0000000011101000, // o
};

#define BLANK 10
#define ALPHA_C 11
#define ALPHA_d 12
#define ALPHA_E 13
#define ALPHA_l 14
#define ALPHA_n 15
#define APLHA_o 16

void start() {
    HAL_GPIO_WritePin(stb_Port, stb_Pin, GPIO_PIN_RESET);
}

void stop() {
    HAL_GPIO_WritePin(stb_Port, stb_Pin, GPIO_PIN_SET);
}

void send(uint16_t data, uint8_t bits)
{
    for (uint8_t i = 0; i < bits; i++) {
        // clock low
        HAL_GPIO_WritePin(clk_Port, clk_Pin, GPIO_PIN_RESET);
        // send bit
        HAL_GPIO_WritePin(dio_Port, dio_Pin, data & 1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
        // shift bits
        data >>= 1;
        // clock high
        HAL_GPIO_WritePin(clk_Port, clk_Pin, GPIO_PIN_SET);
  }
}

void sendCommand(uint8_t command)
{
    start();
    send(command, 8);
    stop();
}

// Sends all the display data at once
void ui_update() {
    // Use auto increment addressing mode
    sendCommand(TM16XX_CMD_DATA_AUTO);

	start();
	// send the address of teh first byte
    send(TM16XX_CMD_ADDRESS, 8);
	// send the data in 2-byte chunks
    for (int i = 0; i < DIGITS; i++) {
        send(data[i],16);
    }
	stop();
}

void setDigit(uint8_t index, uint8_t value)
{
    // Mask so we don't alter non-digit bits
    uint16_t b = data[index];
    b &= 0b1111110000000111;
    b |= digits[value];
    data[index] = (data[index] & ~0b0000001111111000) | digits[value];
}

void setDioAsOutput()
{
    HAL_GPIO_Init(dio_Port, &DIO_AsOutput);
}

void setDioAsInput()
{
    HAL_GPIO_Init(dio_Port, &DIO_AsInput);
}

uint8_t receiveByte()
{
    uint8_t received = 0;

    for (uint8_t i = 0; i < 8; i++) {
        received >>= 1;

         // clock low
        HAL_GPIO_WritePin(clk_Port, clk_Pin, GPIO_PIN_RESET);

        if (HAL_GPIO_ReadPin(dio_Port, dio_Pin) == GPIO_PIN_SET) {
            received |= 0x80;
        }

        // clock high
        HAL_GPIO_WritePin(clk_Port, clk_Pin, GPIO_PIN_SET);
  }
  return received;
}

void showColon()
{
    // show : between time digits
    data[0] |= 1<<2;
    data[1] |= 1<<2;
}
void hideColon()
{
    // hide : between time digits
    data[0] &= ~1<<2;
    data[1] &= ~1<<2;
}

void ui_setup(GPIO_TypeDef* STB_Port, uint16_t STB_Pin, GPIO_TypeDef* CLK_Port, uint16_t CLK_Pin, GPIO_TypeDef* DIO_Port, uint16_t DIO_Pin)
{
    stb_Port = STB_Port;
    stb_Pin = STB_Pin;
    clk_Port = CLK_Port;
    clk_Pin = CLK_Pin;
    dio_Port = DIO_Port;
    dio_Pin = DIO_Pin;

    DIO_AsOutput.Pin = DIO_Pin;
    DIO_AsInput.Pin = DIO_Pin;

    setDioAsOutput();
    HAL_GPIO_WritePin(stb_Port, stb_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(clk_Port, clk_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(dio_Port, dio_Pin, GPIO_PIN_SET);
    // On and full brightness
    ui_brightness(7);
}

void ui_clear()
{
    for (int i = 0; i < DIGITS; i++) {
        data[i] = 0;
    }
	ui_update();
}

void ui_brightness(uint8_t brightness)
{
    uint8_t command = TM16XX_CMD_DISPLAY;
    if (brightness) {
        if (brightness > 7)
            brightness = 7;
        command = command | 0x08 | brightness;
    }
    sendCommand(command);
}

void ui_show_time(uint16_t seconds)
{
    uint8_t min10 = seconds / 600;
    if (min10 == 0)
        min10 = BLANK;
    seconds = seconds % 600;
    uint8_t min1 = seconds / 60;
    seconds = seconds % 60;
    uint8_t sec10 = seconds / 10;
    uint8_t sec1 = seconds %10;
    setDigit(0, min10);
    setDigit(1, min1);
    setDigit(2, sec10);
    setDigit(3, sec1);
    showColon();
}

void ui_show_temp(uint16_t temp, uint8_t showF)
{
    uint8_t hideZero = 1;
    uint8_t temp100 = temp / 100;
    temp = temp % 100;
    if (temp100 == 0) {
        temp100 = BLANK;
    } else {
        hideZero = 0;
    }
        
    uint8_t temp10 = temp / 10;
    temp = temp % 10;
    if (temp10 == 0 && hideZero) {
        temp10 = BLANK;
    }

    setDigit(4, temp100);
    setDigit(5, temp10);
    setDigit(6, temp);

    if (showF) {
        data[2] |= 1<<2;    // F
        data[3] &= ~(1<<2); // C
    } else {
        data[3] |= 1<<2;    // C
        data[2] &= ~(1<<2); // F
    }
}

void ui_show_cool()
{
    setDigit(0, ALPHA_C);
    setDigit(1, APLHA_o);
    setDigit(2, APLHA_o);
    setDigit(3, ALPHA_l);
    hideColon();
}

void ui_show_end()
{
    setDigit(0, ALPHA_E);
    setDigit(1, ALPHA_n);
    setDigit(2, ALPHA_d);
    setDigit(3, BLANK);
    hideColon();
}

UI_Buttons ui_get_buttons()
{
    start();
    send(TM16XX_CMD_DATA_READ, 8);

    setDioAsInput();

    UI_Buttons buttons = BUTTON_NONE;

    for (int i = 0; i < 4; i++) {
  	    uint8_t received = receiveByte();
        if (received) {
            if (i==1 && received & 4)
                buttons |= BUTTON_DIAL_PRESS;
            if (i==1 && received & 64)
                buttons |= BUTTON_TEMP;
            if (i==2 && received & 4)
                buttons |= BUTTON_TIME;
            if (i==3 && received & 4)
                buttons |= BUTTON_LIGHT;
            if (i==3 && received & 64)
                buttons |= BUTTON_POWER;
        }
    }
    stop();
    setDioAsOutput();
    return buttons;
}

void ui_test()
{
    ui_show_temp(123, 1);
    ui_update();
    ui_show_temp(456, 0);
    ui_update();

    ui_show_time(1000);
    ui_update();

    ui_show_cool();
    ui_update();

    ui_show_temp(456, 0);
    ui_update();
}
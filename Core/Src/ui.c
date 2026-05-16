#include "ui.h"
#include "stm32f0xx_hal_gpio.h"

GPIO_InitTypeDef DIO_AsOutput = {UI_DIO_Pin, GPIO_MODE_OUTPUT_PP, GPIO_NOPULL, GPIO_SPEED_FREQ_LOW};
GPIO_InitTypeDef DIO_AsInput = {UI_DIO_Pin, GPIO_MODE_INPUT, GPIO_PULLUP, GPIO_SPEED_FREQ_LOW};

// The SP101 aligns each digit on a 16-bit boundary, so easiest to use 16-bit ints
uint16_t ui_data[DIGITS];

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
    0b0000000000101000, // o
};

#define BLANK 10
#define ALPHA_C 11
#define ALPHA_d 12
#define ALPHA_E 13
#define ALPHA_l 14
#define ALPHA_n 15
#define APLHA_o 16
#define ALPHA_r 17

void start() {
    // Ensure MAX31855 is not selected as these share clock and data lines
    HAL_GPIO_WritePin(THERMOCOUPLE_CS_GPIO_Port, THERMOCOUPLE_CS_Pin, GPIO_PIN_SET);
    // clock high
    HAL_GPIO_WritePin(UI_CLK_GPIO_Port, UI_CLK_Pin, GPIO_PIN_SET);
    // enable
    HAL_GPIO_WritePin(UI_STB_GPIO_Port, UI_STB_Pin, GPIO_PIN_RESET);
}

void stop() {
    HAL_GPIO_WritePin(UI_STB_GPIO_Port, UI_STB_Pin, GPIO_PIN_SET);
}

void send(uint16_t data, uint8_t bits)
{
    for (uint8_t i = 0; i < bits; i++) {
        // clock low
        HAL_GPIO_WritePin(UI_CLK_GPIO_Port, UI_CLK_Pin, GPIO_PIN_RESET);
        // send bit
        HAL_GPIO_WritePin(UI_DIO_GPIO_Port, UI_DIO_Pin, data & 1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
        // shift bits
        data >>= 1;
        // clock high
        HAL_GPIO_WritePin(UI_CLK_GPIO_Port, UI_CLK_Pin, GPIO_PIN_SET);
  }
}

void sendCommand(uint8_t command)
{
    start();
    send(command, 8);
    stop();
}

void setDioAsOutput()
{
    HAL_GPIO_Init(UI_DIO_GPIO_Port, &DIO_AsOutput);
}

void setDioAsInput()
{
    HAL_GPIO_Init(UI_DIO_GPIO_Port, &DIO_AsInput);
}

// Sends all the display data at once
void ui_update() {

    setDioAsOutput();
    // Use auto increment addressing mode
    sendCommand(TM16XX_CMD_DATA_AUTO);

	start();
	// send the address of teh first byte
    send(TM16XX_CMD_ADDRESS, 8);
	// send the data in 2-byte chunks
    for (int i = 0; i < DIGITS; i++) {
        send(ui_data[i],16);
    }
	stop();
}

void setDigit(uint8_t index, uint8_t value)
{
    // Mask so we don't alter non-digit bits
    uint16_t b = ui_data[index];
    b &= 0b1111110000000111;
    b |= digits[value];
    ui_data[index] = (ui_data[index] & ~0b0000001111111000) | digits[value];
}


uint8_t receiveByte()
{
    uint8_t received = 0;

    for (uint8_t i = 0; i < 8; i++) {
        received >>= 1;

         // clock low
        HAL_GPIO_WritePin(UI_CLK_GPIO_Port, UI_CLK_Pin, GPIO_PIN_RESET);

        if (HAL_GPIO_ReadPin(UI_DIO_GPIO_Port, UI_DIO_Pin) == GPIO_PIN_SET) {
            received |= 0x80;
        }

        // clock high
        HAL_GPIO_WritePin(UI_CLK_GPIO_Port, UI_CLK_Pin, GPIO_PIN_SET);
  }
  return received;
}

void showColon()
{
    // show : between time digits
    ui_data[0] |= 1<<2;
    ui_data[1] |= 1<<2;
}
void hideColon()
{
    // hide : between time digits
    ui_data[0] &= ~1<<2;
    ui_data[1] &= ~1<<2;
}

void ui_setup()
{
    // Off
    HAL_GPIO_WritePin(UI_STB_GPIO_Port, UI_STB_Pin, GPIO_PIN_SET);

    // Display on and full brightness
    ui_brightness(7);
}

void ui_clear()
{
    for (int i = 0; i < DIGITS; i++) {
        ui_data[i] = 0;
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

void ui_show_number(uint16_t display) {
    if (display > 999)
        display = 999;
    
    uint8_t hideZero = 1;
    uint8_t display100 = display / 100;
    display = display % 100;
    if (display100 == 0) {
        display100 = BLANK;
    } else {
        hideZero = 0;
    }
        
    uint8_t display10 = display / 10;
    display = display % 10;
    if (display10 == 0 && hideZero) {
        display10 = BLANK;
    }

    setDigit(4, display100);
    setDigit(5, display10);
    setDigit(6, display);

    ui_data[3] &= ~(1<<2); // C
    ui_data[2] &= ~(1<<2); // F
}

// Expects temperature as taken from MAX31855 - i.e. Celcius*4
void ui_show_temp(uint16_t temp, uint8_t showF)
{
    // divide by 4 and round up any half
    uint16_t display = temp >> 2;
    
    if (temp & 0x02)
     display++;

    // TODO - convert to F?

    ui_show_number(display);

    if (showF) {
        ui_data[2] |= 1<<2;    // F
        //data[3] &= ~(1<<2); // C
    } else {
        ui_data[3] |= 1<<2;    // C
        //data[2] &= ~(1<<2); // F
    }
}

void ui_show_error(uint16_t code) {
    code -= ERR;
    setDigit(0, ALPHA_E);
    setDigit(1, ALPHA_r);
    setDigit(2, ALPHA_r);
    setDigit(3, BLANK);
    hideColon();
    ui_show_number(code);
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
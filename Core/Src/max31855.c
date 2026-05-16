#include "max31855.h"
#include "stm32f0xx_hal_gpio.h"
#include <stdint.h>

//GPIO_InitTypeDef DIO_AsOutput = {0, GPIO_MODE_OUTPUT_PP, GPIO_NOPULL, GPIO_SPEED_FREQ_LOW};
GPIO_InitTypeDef MAX31855_DIO_AsInput = {UI_DIO_Pin, GPIO_MODE_INPUT, GPIO_PULLUP, GPIO_SPEED_FREQ_LOW};



void max31855_start() {
    // Ensure UI's TM1629D is not selected as these share clock and data lines
    HAL_GPIO_WritePin(UI_STB_GPIO_Port, UI_STB_Pin, GPIO_PIN_SET);

    // clock low
    HAL_GPIO_WritePin(UI_CLK_GPIO_Port, UI_CLK_Pin, GPIO_PIN_RESET);
    // DIO as input
    HAL_GPIO_Init(UI_DIO_GPIO_Port, &MAX31855_DIO_AsInput);
    // select
    HAL_GPIO_WritePin(THERMOCOUPLE_CS_GPIO_Port, THERMOCOUPLE_CS_Pin, GPIO_PIN_RESET);
}

void max31855_stop() {
    // Ensure UI's TM1629D is not selected as these share clock and data lines
    HAL_GPIO_WritePin(THERMOCOUPLE_CS_GPIO_Port, THERMOCOUPLE_CS_Pin, GPIO_PIN_SET);
}

void max31855_setup() {
    // Off
    max31855_stop();
}

uint32_t max31855_read_data() {

    uint32_t data = 0;
    max31855_start();

    uint8_t bit;
    for(bit = 32; bit > 0; bit--)
    {
        // shift
        data <<= 1;
        // clock high
        HAL_GPIO_WritePin(UI_CLK_GPIO_Port, UI_CLK_Pin, GPIO_PIN_SET);

        if (HAL_GPIO_ReadPin(UI_DIO_GPIO_Port, UI_DIO_Pin) == GPIO_PIN_SET) {
            data |= 0x01;
        }
        
        // clock low
        HAL_GPIO_WritePin(UI_CLK_GPIO_Port, UI_CLK_Pin, GPIO_PIN_RESET);
    }
/*
    int16_t bitCount;

    //Shift in 32-bit of data
    for (bitCount = 31; bitCount >= 0; bitCount--)
    {
        
        HAL_GPIO_WritePin(UI_CLK_GPIO_Port, UI_CLK_Pin, GPIO_PIN_SET);

        // If data bit is high
        if (HAL_GPIO_ReadPin(UI_DIO_GPIO_Port, UI_DIO_Pin) == GPIO_PIN_SET)
        {
            // Need to type cast data type to unsigned long, else compiler will
            // truncate to 16-bit
            data |= ((uint32_t)1 << bitCount);
        }	

        HAL_GPIO_WritePin(UI_CLK_GPIO_Port, UI_CLK_Pin, GPIO_PIN_RESET);
    }
*/
    max31855_stop();
    return data;
}

// Reads temperature. Leaves it as Celcius * 4, so we have 2 bits after dp
uint16_t max31855_read_temperature() {

    uint32_t data = max31855_read_data();

    // Is this a MAX31855?  Bits 3 and 17 must be zero
    if (data & 0x20008)
        return ERR_NOT_MAX31855;

    // If fault is detected
    if (data & 0x00010000)
    {
        // Check for fault type (3 LSB)
        switch (data & 0x00000007)
        {
            // Open circuit
            case 0x01:
                return ERR_FAULT_OPEN;

            // Thermocouple short to GND
            case 0x02:
                return ERR_FAULT_SHORT_GND;

            // Thermocouple short to VCC	
            case 0x04:
                return ERR_FAULT_SHORT_VCC;
        }
    }
    // No fault detected
 
    // Retrieve thermocouple temperature data and strip redundant data
    data = data >> 18;

    // Negative - just return 0 rather than negative
    if (data & 0x00002000)
        return 0;

    uint16_t temp = data;
    return temp;
}
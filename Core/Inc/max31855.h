/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAX31855_H
#define __MAX31855_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "stm32f0xx_hal.h"

void max31855_setup();
uint16_t max31855_read_temperature();

#ifdef __cplusplus
}
#endif

#endif /* __MAX31855_H */
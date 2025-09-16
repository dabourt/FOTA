#ifndef _LED_H_
#define _LED_H_

#include "hal_stm32f401ccu.h"
#include "hal_stm32f401xc.h"

#define BUILTIN_LED_SET                 GPIOC_P13_OUT_RESET_BIT
#define BUILTIN_LED_RESET               GPIOC_P13_OUT_SET_BIT
#define BUILTIN_LED_TOGGLE							2u
#define BUILTIN_LED_PORT								&GPIOC
#define BUILTIN_LED_PIN									(1<<13)

void led_builtin_init(void);
void led_builtin_conf(uint8_t led_status);

#endif
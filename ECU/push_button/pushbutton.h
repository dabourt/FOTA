#ifndef _PUSH_BUTTON_H_
#define _PUSH_BUTTON_H_

#include "hal_stm32f401ccu.h"
#include "hal_stm32f401xc.h"


#define BUTTON_PUSHED                   0U
#define BUTTON_RELEASED                 1U
#define BUTTON_GET_STATUS()             ((GPIOA->IDR & 0x1))


void pushbutton_builtin_init(void);

#endif
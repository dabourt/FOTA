#include "pushbutton.h"

void pushbutton_builtin_init(void)
{
    /* Push Button Configration */
    /* Enable Clock to PORtA from RCC */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    /* Set PA0 as input pin*/
    GPIOA->MODER &= ~GPIO_MODER_MODER0;
    /* Set pull up pin */
    GPIOA->PUPDR |= GPIO_PUPDR_PUPD0_0;
    GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD0_1;
}
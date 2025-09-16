#include "led.h"


void led_builtin_init(void)
{
    /* LED Configration */
    /* Enable Clock to PortC from RCC */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    /* Set PC13 as output pin (Builtin LED)*/
    GPIOC->MODER |= GPIO_MODER_MODER13_0;   
}

void led_builtin_conf(uint8_t led_status)
{
    if(led_status== 1)
    {
        GPIOC->BSRR = BUILTIN_LED_SET;
    }
    else if(led_status== 0)
    {
        GPIOC->BSRR = BUILTIN_LED_RESET;
    }
    else if(led_status== 2)
    {
        GPIOC->ODR ^= (1<<13);
    }
    else{         }

}
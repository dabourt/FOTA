#ifndef _HAL_STM32F401_CCU_H_
#define _HAL_STM32F401_CCU_H_

#define RCC_AHP1_REG                    (*(volatile uint32_t *)(0x40023830))

#define GPIOC_IO_MOD_REG                (*(volatile uint32_t *)(0x40020800))
#define GPIOC_OUT_SET_RESET_REG         (*(volatile uint32_t *)(0x40020818))

#define GPIOA_IO_MOD_REG                (*(volatile uint32_t *)(0x40020000))
#define GPIOA_OUT_SET_RESET_REG         (*(volatile uint32_t *)(0x40020018))
#define GPIOA_PUPDR                     (*(volatile uint32_t *)(0x4002000C))
#define GPIOA_IDR                       (*(volatile uint32_t *)(0x40020010))

#define RCC_PORTA_EN_BIT                (RCC_AHP1_REG | (1<<0))
#define RCC_PORTC_EN_BIT                (RCC_AHP1_REG | (1<<2))

#define GPIOC_P13_OUT_BIT               (GPIOC_IO_MOD_REG | (1<<26))

#define GPIOC_P13_OUT_RESET_BIT         (GPIOC_OUT_SET_RESET_REG | (1<<(13+16)))
#define GPIOC_P13_OUT_SET_BIT           (GPIOC_OUT_SET_RESET_REG | (1<<13))

#define GPIOA_P0_IN_BIT                 (GPIOA_IO_MOD_REG | (0<<0))

#define GPIOA_P0_PULL_UP                (GPIOA_PUPDR | (1<<0))

#endif
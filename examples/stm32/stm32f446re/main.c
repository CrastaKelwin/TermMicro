#include "stm32f4xx.h"

int main(void)
{
    /* 1. Enable GPIOA peripheral clock */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    /* 2. Configure PA5 as output mode */
    GPIOA->MODER &= ~(3U << (5U * 2U));
    GPIOA->MODER |=  (1U << (5U * 2U));

    /* 3. Configure push-pull output */
    GPIOA->OTYPER &= ~(1U << 5U);

    /* 4. Configure low-speed output */
    GPIOA->OSPEEDR &= ~(3U << (5U * 2U));

    /* 5. Disable pull-up and pull-down */
    GPIOA->PUPDR &= ~(3U << (5U * 2U));

    while (1)
    {
        /* LED ON */
        GPIOA->BSRR = (1U << 5U);

        for (volatile uint32_t i = 0; i < 1000000U; i++)
        {
            __NOP();
        }

        /* LED OFF */
        GPIOA->BSRR = (1U << (5U + 16U));

        for (volatile uint32_t i = 0; i < 1000000U; i++)
        {
            __NOP();
        }
    }
}
#include "stm32f4xx.h"

#include "termmicro.h"

#include <stdio.h>
#include <string.h>

#define UART_BAUDRATE 115200U
#define PCLK1_HZ 16000000U

#define TERM_MICRO_BUFFER_SIZE 512U

static void uart_init(void)
{
    /* Enable GPIOA clock */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    /* Enable USART2 clock */
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    /* Configure PA2 and PA3 as alternate function */
    GPIOA->MODER &= ~((3U << 4U) | (3U << 6U));
    GPIOA->MODER |= ((2U << 4U) | (2U << 6U));

    /* Configure AF7 for PA2 and PA3 */
    GPIOA->AFR[0] &= ~((0xFU << 8U) | (0xFU << 12U));
    GPIOA->AFR[0] |= ((7U << 8U) | (7U << 12U));

    /* Configure output type and speed */
    GPIOA->OTYPER &= ~((1U << 2U) | (1U << 3U));
    GPIOA->OSPEEDR |= ((2U << 4U) | (2U << 6U));

    /* No pull-up or pull-down */
    GPIOA->PUPDR &= ~((3U << 4U) | (3U << 6U));

    /* Configure USART2 baud rate */
    USART2->BRR = (PCLK1_HZ + (UART_BAUDRATE / 2U)) / UART_BAUDRATE;

    NVIC_EnableIRQ(USART2_IRQn);

    /* Enable transmitter, receiver and USART */
    USART2->CR1 |= USART_CR1_TE | USART_CR1_RE | USART_CR1_UE | USART_CR1_RXNEIE;
}

static term_status_t uart_transmit(uint8_t *data, uint32_t size)
{
    for (uint32_t index = 0; index < size; index++)
    {
        /* Wait until transmit data register is empty */
        while (!(USART2->SR & USART_SR_TXE))
        {
        }

        USART2->DR = data[index];
    }
    return kTermOk;
}
#if 0
static char uart_receive(void)
{
    /* Wait until data is received */
    while (!(USART2->SR & USART_SR_RXNE))
    {
    }

    return (char)USART2->DR;
}
#endif

termmicro_t tm_config = {};

void USART2_IRQHandler(void)
{
    if ((USART2->SR & USART_SR_RXNE))
    {
        uint8_t byte = USART2->DR;
        termmicro_received(&tm_config, &byte, 1);
    }
}

term_status_t led_cmd_callback(
    int argc,
    const char **argv)
{
    if (argc != 2)
        return kTermInvalidParam;

    if (strcmp(argv[1], "on") == 0)
    {
        // 4. Turn LED ON by setting PA5 high
        GPIOA->BSRR |= GPIO_BSRR_BS5;
    }
    else if (strcmp(argv[1], "off") == 0)
    {
        GPIOA->BSRR |= GPIO_BSRR_BR5;
    }
    else if (strcmp(argv[1], "state") == 0)
    {
        tm_config.write((uint8_t *)"LED is ", 7);
        if (GPIOA->IDR & GPIO_IDR_ID5)
        {
            tm_config.write((uint8_t *)"On\r\n", 4);
        }
        else
        {
            tm_config.write((uint8_t *)"Off\r\n", 5);
        }
    }
    else
    {
        tm_config.write("Invalid arg: led on|off|state\r\n", 31);
    }

    return kTermOk;
}

int main(void)
{
    uint8_t termmicro_buffer[TERM_MICRO_BUFFER_SIZE];
    termmicro_cmd_list_t led_cmd;

    uart_init();

    // 2. Configure PA5 as General-Purpose Output (01 in MODER5)
    GPIOA->MODER &= ~GPIO_MODER_MODER5_Msk;
    GPIOA->MODER |= GPIO_MODER_MODER5_0;

    // 3. Ensure Push-Pull output type (0 = push-pull, default at reset)
    GPIOA->OTYPER &= ~GPIO_OTYPER_OT5;

    termmicro_init(&tm_config, termmicro_buffer, sizeof(termmicro_buffer), &uart_transmit);

    termmicro_register_cmd(&tm_config, &led_cmd, "led", led_cmd_callback);

    while (1)
    {
        termmicro_task(&tm_config);
    }
}

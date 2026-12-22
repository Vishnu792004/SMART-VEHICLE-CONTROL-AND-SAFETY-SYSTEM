#ifndef USART_H_
#define USART_H_

#include<stdint.h>
#include "header.h"

volatile char command = 0;

void USART2_INIT(void)
{
    // Enable USART2 clock
	RCC_APB1ENR |= (1U << 17);
    // PA2 -> Alternate Function
    GPIOA_MODER &= ~(3U << (2 * 2));
    GPIOA_MODER |=  (2U << (2 * 2));

    // PA3 -> Alternate Function
    GPIOA_MODER &= ~(3U << (3 * 2));
    GPIOA_MODER |=  (2U << (3 * 2));

    // PA2 -> AF7 (USART3_TX)
    GPIOA_AFRL &= ~(0xFU << (2 * 4));
    GPIOA_AFRL |=  (7U   << (2* 4));

    // PA3 -> AF7 (USART3_RX)
    GPIOA_AFRL &= ~(0xFU << (3 * 4));
    GPIOA_AFRL |=  (7U   << (3 * 4));

    // Reset USART2
    USART2_CR1 = 0;
    USART2_CR2 = 0;
    USART2_CR3 = 0;

    // 9600 baud, assuming PCLK1 = 16 MHz
    USART2_BRR = 0x0683;

    // UE = 1
    // TE = 1
    // RE = 1
    USART2_CR1 |= (1U << 13) |
                  (1U << 5)  |
                  (1U << 3)  |
                  (1U << 2);

    NVIC_ISER1 |= (1u<<6);
}

void USART2_WRITE_CHAR(char ch)
{

	while(!(USART2_SR & (1u<<7))); //checking the transmit buffer empty

	USART2_DR = (uint8_t) ch;

}

void USART2_WRITE_STR(char *str)
{

	while(*str != '\0')
	{

		USART2_WRITE_CHAR(*str);
		str++;

	}

}

void USART2_IRQHandler(void)
{

	if(USART2_SR & (1u<<5)) //RXNE (read data register not empty)
	{

		command = USART2_DR;

	}

}

#endif /* USART_H_ */

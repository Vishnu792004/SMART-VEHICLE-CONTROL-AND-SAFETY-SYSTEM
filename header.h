#ifndef HEADER_H_
#define HEADER_H_

#include<stdio.h>
#include<stdint.h>

/* ================RCC=================== */
#define RCC_BASE 0x40023800
#define RCC_AHB1ENR *(volatile uint32_t*)(RCC_BASE + 0x30)
#define RCC_APB1ENR *(volatile uint32_t*)(RCC_BASE + 0x40)
#define RCC_APB2ENR *(volatile uint32_t*)(RCC_BASE + 0x44)

/* ================GPIOA=================== */
#define GPIOA_BASE 0x40020000
#define GPIOA_MODER *(volatile uint32_t*)(GPIOA_BASE + 0x00)
#define GPIOA_OTYPER *(volatile uint32_t*)(GPIOA_BASE + 0x04)
#define GPIOA_OSPEEDR *(volatile uint32_t*)(GPIOA_BASE + 0x08)
#define GPIOA_BSSR *(volatile uint32_t*)(GPIOA_BASE + 0x18)
#define GPIOA_AFRL *(volatile uint32_t*)(GPIOA_BASE + 0x20)
#define GPIOA_AFRH *(volatile uint32_t*)(GPIOA_BASE + 0x24)

/* ================GPIOB=================== */
#define GPIOB_BASE 0x40020400
#define GPIOB_MODER *(volatile uint32_t*)(GPIOB_BASE + 0x00)
#define GPIOB_OTYPER *(volatile uint32_t*)(GPIOB_BASE + 0x04)
#define GPIOB_OSPEEDR *(volatile uint32_t*)(GPIOB_BASE + 0x08)
#define GPIOB_PUPDR *(volatile uint32_t*)(GPIOB_BASE + 0x0C)
#define GPIOB_ODR *(volatile uint32_t*)(GPIOB_BASE + 0x14)
#define GPIOB_AFRL *(volatile uint32_t*)(GPIOB_BASE + 0x20)

/* ================GPIOC=================== */
#define GPIOC_BASE 0x40020800
#define GPIOC_MODER *(volatile uint32_t*)(GPIOC_BASE + 0x00)
#define GPIOC_ODR *(volatile uint32_t*)(GPIOC_BASE + 0x14)
#define GPIOC_AFRH *(volatile uint32_t*)(GPIOC_BASE + 0x24)
#define GPIOC_OTYPER *(volatile uint32_t*)(GPIOC_BASE + 0x04)
#define GPIOC_OSPEEDR *(volatile uint32_t*)(GPIOC_BASE + 0x08)
#define GPIOC_PUPDR *(volatile uint32_t*)(GPIOC_BASE + 0x0C)

/* ================= GPIOE ================= */
#define GPIOE_BASE 0x40021000U
#define GPIOE_MODER (*(volatile uint32_t *)(GPIOE_BASE + 0x00))
#define GPIOE_ODR (*(volatile uint32_t *)(GPIOE_BASE + 0x14))

/* ================USART2=================== */
#define USART2_BASE 0x40004400
#define USART2_SR *(volatile uint32_t*)(USART2_BASE + 0x00)
#define USART2_DR *(volatile uint32_t*)(USART2_BASE + 0x04)
#define USART2_BRR *(volatile uint32_t*)(USART2_BASE + 0x08)
#define USART2_CR1 *(volatile uint32_t*)(USART2_BASE + 0x0C)
#define USART2_CR2 *(volatile uint32_t*)(USART2_BASE + 0x10)
#define USART2_CR3 *(volatile uint32_t*)(USART2_BASE + 0x14)

/* =================I2C1=================== */
#define I2C1_BASE 0x40005400
#define I2C1_CR1 *(volatile uint32_t*)(I2C1_BASE + 0x00)
#define I2C1_CR2 *(volatile uint32_t*)(I2C1_BASE + 0x04)
#define I2C1_DR *(volatile uint32_t*)(I2C1_BASE + 0x10)
#define I2C1_SR1 *(volatile uint32_t*)(I2C1_BASE + 0x14)
#define I2C1_SR2 *(volatile uint32_t*)(I2C1_BASE + 0x18)
#define I2C1_TRISE *(volatile uint32_t*)(I2C1_BASE + 0x20)
#define I2C1_CCR *(volatile uint32_t*)(I2C1_BASE + 0x1C)

/* =================SPI1=================== */
#define SPI1_BASE 0x40013000
#define SPI1_CR1 *(volatile uint32_t*)(SPI1_BASE + 0x00)
#define SPI1_CR2 *(volatile uint32_t*)(SPI1_BASE + 0x04)
#define SPI1_SR *(volatile uint32_t*)(SPI1_BASE + 0x08)
#define SPI1_DR *(volatile uint32_t*)(SPI1_BASE + 0x0C)

/* =================TIM2=================== */
#define TIM2_BASE 0x40000000
#define TIM2_CR1 *(volatile uint32_t*)(TIM2_BASE + 0x00)
#define TIM2_SR *(volatile uint32_t*)(TIM2_BASE + 0x10)
#define TIM2_EGR *(volatile uint32_t*)(TIM2_BASE + 0x14)
#define TIM2_CCMR1 *(volatile uint32_t*)(TIM2_BASE + 0x18)
#define TIM2_CCER *(volatile uint32_t*)(TIM2_BASE + 0x20)
#define TIM2_CNT *(volatile uint32_t*)(TIM2_BASE + 0x24)
#define TIM2_PSC *(volatile uint32_t*)(TIM2_BASE + 0x28)
#define TIM2_ARR *(volatile uint32_t*)(TIM2_BASE + 0x2C)
#define TIM2_CCR1 *(volatile uint32_t*)(TIM2_BASE + 0x34)
#define TIM2_CCR2 *(volatile uint32_t*)(TIM2_BASE + 0x38)

/* =================ADC1=================== */
#define ADC1_BASE 0x40012000
#define ADC1_SR *(volatile uint32_t*)(ADC1_BASE + 0x00)
#define ADC1_CR1 *(volatile uint32_t*)(ADC1_BASE + 0x04)
#define ADC1_CR2 *(volatile uint32_t*)(ADC1_BASE + 0x08)
#define ADC1_SQR3 *(volatile uint32_t*)(ADC1_BASE + 0x34)
#define ADC1_DR *(volatile uint32_t*)(ADC1_BASE + 0x4C)

/* ===============SYSTICK TIMER ============= */
#define STK_BASE 0xE000E010
#define STK_CSR *(volatile uint32_t*)(STK_BASE + 0x00)
#define STK_RVR *(volatile uint32_t*)(STK_BASE + 0x04)
#define STK_CVR *(volatile uint32_t*)(STK_BASE + 0x08)

/* ============= NVIC ============== */
#define NVIC_BASE  0xE000E100
#define NVIC_ISER1 *(volatile uint32_t*)(NVIC_BASE + 0x04)
#define NVIC_ISER2 *(volatile uint32_t*)(NVIC_BASE + 0x08)


void INIT(void)
{

		RCC_AHB1ENR |= 7U<<0; //Enable the GPIO Ports(A,B, and C)
		RCC_APB1ENR |= (1U<<0)|(1U<<21); //Enable the TIM2, and I2C1
		RCC_APB2ENR |= (1U<<8)|(1U<<12); //Enable the ADC1 and SPI1
		RCC_APB1ENR &= ~(1u<<17); //USART2 CLEAR
		RCC_APB1ENR |= (1u<<17); //USART2 ENABLE


	 //Set PA0-PA2,PA5-PA7 in Alternate function mode and PA4 in Anolog mode
		GPIOA_MODER &= ~(
		    (3U << (0 * 2)) |
		    (3U << (1 * 2)) |
		    (3U << (4 * 2)) |
		    (3U << (5 * 2)) |
		    (3U << (6 * 2)) |
		    (3U << (7 * 2))
		);

		//=======================SPI=====================//

		GPIOA_MODER |= (2U << (5*2));   // PA5 → AF2
		GPIOA_MODER |= (2U << (6*2));   // PA6 → AF2
		GPIOA_MODER |= (2U << (7*2));   // PA7 → AF2


		GPIOA_OSPEEDR &= ~((3U << (5 * 2)) |(3U << (6 * 2)) |(3U << (7 * 2)));
		GPIOA_OSPEEDR |= ((3U << (5 * 2)) |(3U << (6 * 2)) |(3U << (7 * 2))); // PA5,PA6, and PA7 Set as the High speed mode


		GPIOA_AFRL &= ~((0xFU<<(5*4))|(0xFU<<(6*4))|(0xFU<<(7*4)));
		GPIOA_AFRL |= (5U<<(5*4))|(5U<<(6*4))|(5U<<(7*4));  //PA5, PA6, and PA7 Set as AF5 for SPI1 SCL,MISO, and MOSI

		//=====================I2C======================//

		GPIOB_MODER |= (2U<<12)|(2U<<14);  //Set PB6,PB7 in Alternate function mode

		GPIOB_PUPDR &= ~(0xFU<<(6*2));
		GPIOB_PUPDR |= (0x5U<<(6*2));  //PB6 and PB7 Set as Internal PullUp mode

		GPIOB_OTYPER |= 3U<<6; //PB6,PB7 SET AS OPEN DRAIN OUTPUT

		GPIOB_OSPEEDR &= ~((3U<<(6*2))|(3U<<(7*2)));
		GPIOB_OSPEEDR |= (3U<<(6*2))|(3U<<(7*2));  //PB6 and PB7 Set as the High speed mode

		GPIOB_AFRL &= ~((0xFU << (6*4)) | (0xFU << (7*4)));
		GPIOB_AFRL |=  (4U << (6*4)) | (4U << (7*4));

		GPIOC_MODER =0;
		GPIOC_MODER |= (1U<<(3*2));  //Set PC3 in Output mode

		GPIOC_PUPDR &= ~(3U<<(3*2));
		GPIOC_PUPDR |= (1U<<(3*2)); //PC3 Set as Internal PullUp mode

		GPIOC_OTYPER &= ~(1U<<3); //PC3 Set as Output push-pull

		GPIOC_OSPEEDR &= ~(3U<<(3*2));
		GPIOC_OSPEEDR |= (3U<<(3*2));  //PC3 Set as High speed Mode
		GPIOC_ODR |= (1U << 3);

}

#endif /* HEADER_H_ */



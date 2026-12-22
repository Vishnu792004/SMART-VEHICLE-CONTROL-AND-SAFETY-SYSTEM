#ifndef ADC_H_
#define ADC_H_

#include<stdint.h>
#include"header.h"
#include"usart.h"

void ADC1_INIT(void)
{

	GPIOC_MODER &= ~((3u<<24)|(3u<<26)); //PC12 & PC13 moder clear

	GPIOC_MODER |= ((1u<<24)|(1u<<26)); //PC12 & PC13 set to output mode

	GPIOC_MODER |= ((1u<<2));

	GPIOA_MODER &= ~(3u<<8); //clear moder at PA4

	GPIOA_MODER |= (3u<<8); //PA4 set to analog mode

	ADC1_CR1 &= ~(3u<<24); //resolution set to (12-bit)

	ADC1_SQR3 &= ~(31u<<0); //clear channel at SQR3

	ADC1_SQR3 |= (4u<<0); //channel - 4 selected

	ADC1_CR2 |= (1u<<0); //set ADON to start conversion

}



#endif /* ADC_H_ */

#ifndef MOTOR_H_
#define MOTOR_H_

#include <stdint.h>
#include "header.h"
#include"i2c.h"
#include"usart.h"

volatile uint8_t power = 0;

volatile uint32_t ADC_VALUE;
volatile uint32_t trun_count=0;
volatile uint32_t motor_count=0;
volatile uint32_t LDR_Threshold =1000;
volatile uint32_t ldr_count=0;

volatile int8_t x = 0, y = 0, z = 0;
volatile int32_t magnitude = 0;

volatile uint8_t adxl_flag = 0;
volatile uint32_t ADXL_count = 0;
volatile uint32_t adxl_threshold = 80;

volatile int8_t previous_x = 0;
volatile int8_t previous_y = 0;
volatile int8_t previous_z = 0;

volatile uint8_t accel_initialized = 0;
volatile uint8_t bump_detected = 0;
volatile uint8_t bump_restore_flag = 0;

volatile uint32_t bump_timer_ms = 0;

volatile uint8_t display_flag = 0;
volatile uint32_t step = 0;
char buff[30];

volatile uint32_t target_speed = 0; //we will set the target speed upto where it should reach
volatile uint32_t current_speed = 0; //this will be raised by systick_handler like it will be increased by 10 for every 20ms

void TIM2_INIT(void)
{

	GPIOA_MODER &= ~((3u<<0)|(3u<<2)); //PA0 - PA1 moder clear

	GPIOA_MODER |= ((2u<<0)|(2u<<2)); //PA0 - PA1 moder set to alternate mode


	GPIOB_MODER &= ~((3u<<0)|(3u<<2)); //PB0 - PB1 moder clear (LEFT MOTOR)

	GPIOB_MODER |= ((1u<<0)|(1u<<2)); //PB0 - PB1 moder set to output mode


	// PB10 and PB11 as outputs
	GPIOB_MODER &= ~((3U << 20) | (3U << 22));

	GPIOB_MODER |=  ((1U << 20) | (1U << 22));


	GPIOA_AFRL &= ~((0xFu<<0)|(0xFu<<4)); //PA0,PA1 AFRL clear


	GPIOA_AFRL |= ((1u<<(0*4))|(1u<<(1*4))); //PA0(TIM2-CH1),PA1(TIM2-CH2) = AF1

	TIM2_CR1 &= ~(1u<<0); //clear counter (CEN)

	TIM2_CR1 |= (1U << 7);  // Enable auto-reload preload

	TIM2_PSC = 15u; //(total clk frequency / (used frequency * 16))

	TIM2_ARR = 999; //tells when the counter should restart count

	TIM2_CCR1 = 0;
	TIM2_CCR2 = 0;


	/*setting PWM to mode 1(110) --> CNT < CCR -- HIGH ; CNT >= CCR -- LOW
	PWM MODE 2(111) --> CNT < CRR -- LOW ; CNT >= CRR -- HIGH
	CNT is current register that keeps track of the timer count handled by hardware
	since TIM2_CH1 & TIM2_CH2 we are taking 1,2 perload mode and compare mode*/

	TIM2_CCMR1 &= ~((3u<<3)|(7u<<4)|  //clear output compare 1 preload mode , output compare 1 mode
				  (3u<<11)|(7u<<12)); //clear output compare 2 preload mode , output compare 2 mode

	TIM2_CCMR1 |= ((1u<<3)|(6u<<4)|  //output compare 1 preload mode , output compare 1 mode
				  (1u<<11)|(6u<<12)); //output compare 2 preload mode , output compare 2 mode


	TIM2_EGR = (1u<<0); //UG - generates update event

	TIM2_CCER &= ~((1u<<0)|(1u<<4)); //channel 1 & channel 2 selected (as PA0(TIM2_CH1),PA1(TIM2_CH2))
	TIM2_CCER |= ((1u<<0)|(1u<<4)); //channel 1 & channel 2 selected (as PA0(TIM2_CH1),PA1(TIM2_CH2))

	TIM2_CR1 |= (1u<<0); //enable counter(CEN)

}

void STK_INIT(void)
{

	STK_RVR = 16000 - 1; //reload value

	STK_CVR = 0; //current value

	STK_CSR &= ~(1u<<2);
	STK_CSR |= (1u<<2); //selected processor clock

	STK_CSR &= ~(1u<<1);
	STK_CSR |= (1u<<1); //interrupt enabled

	STK_CSR &= ~(1u<<0);
	STK_CSR |= (1u<<0); //counter enabled

}

void MOTOR_SPEED(void)
{
    if (current_speed < target_speed)
    {
        current_speed += 2;

        if (current_speed > target_speed)
            current_speed = target_speed;
    }
    else if (current_speed > target_speed)
    {
        if (current_speed - target_speed > 10)
            current_speed -= 10;
        else
            current_speed = target_speed;
    }

    TIM2_CCR1 = current_speed + 10U;
    TIM2_CCR2 = current_speed + 10U;
}

void display(void)
{
	if(magnitude <= adxl_threshold)
	{
		LCD_SetCursor(2, 0);
		LCD_Print("SMOOTH");
	}
	else
	{
		LCD_SetCursor(2, 0);
		LCD_Print("GO SLOW");
		target_speed = 200;
//		TIM2_CCR1 = 100;
	}
}

void SysTick_Handler(void)
{
    motor_count++;
    trun_count++;
    ldr_count++;
    ADXL_count++;
    step++;

    // Update motor speed every 10 ms
    if (motor_count >= 10)
    {
        motor_count = 0;
        MOTOR_SPEED();
    }

    // Toggle indicators every 500 ms
    if (trun_count >= 500)
    {
        trun_count = 0;

        if (command == '1')
        {
            GPIOC_ODR ^= (1U << 12);
        }

        if (command == '3')
        {
            GPIOC_ODR ^= (1U << 13);
        }
    }

    if(ldr_count >=100)
    	{
    		ldr_count=0;

    		ADC1_CR2 |= (1U<<30);

    		while((ADC1_SR & (1U << 1)) == 0);

    		ADC_VALUE = ADC1_DR;

    		if(ADC_VALUE >= LDR_Threshold)
    			GPIOC_ODR |= (1U<<1); //PC1 headlight
    		else
    			GPIOC_ODR &= ~(1U<<1);
    	}


    // Request accelerometer reading every 50 ms
    if (ADXL_count >= 50)
    {
        ADXL_count = 0;
        adxl_flag = 1;
    }

    // Request LCD update every 150 ms
    if (step >= 150)
    {
        step = 0;

        if (power)
        {
            display_flag = 1;
        }
    }

    // Bump recovery timer: SysTick runs every 1 ms
    if (bump_timer_ms > 0U)
    {
        bump_timer_ms--;

        if (bump_timer_ms == 0U)
        {
            bump_restore_flag = 1U;
        }
    }

}

void MOTOR_STOP(void)
{

	GPIOB_ODR &= ~(3u<<0); //PB0 - PB1 ODR clear

	GPIOB_ODR &= ~(3u<<10); //PB10 - PB11 ODR clear

	target_speed = 0;

}

void ROTATE_RIGHT(void)
{

//	RIGHT_MOTOR_BACKWARD();
	GPIOB_ODR &= ~(3u<<10); //PB10 - PB11 ODR clear

	GPIOB_ODR |= (1u<<11); //PB10 = 0 - PB11 = 1


//	LEFT_MOTOR_FORWARD();
	GPIOB_ODR &= ~(3u<<0); //PB0 - PB1 ODR clear

	GPIOB_ODR |= (1u<<0); //PB0 = 1 - PB1 = 0

	//target_speed = 600;

}

void ROTATE_LEFT(void)
{

//	LEFT_MOTOR_BACKWARD();
	GPIOB_ODR &= ~(3u<<0); //PB0 - PB1 ODR clear

	GPIOB_ODR |= (1u<<1); //PB0 = 0 - PB1 = 1


//	RIGHT_MOTOR_FORWARD();

	GPIOB_ODR &= ~(3U << 10); //PB10 - PB11 ODR clear

	GPIOB_ODR |=  (1U << 10); //PB10 = 1 - PB11 = 0

	//target_speed = 600;

}

void MOVE_FORWARD(void)
{

//	LEFT_MOTOR_FORWARD();0101
	GPIOB_ODR &= ~(3u<<0); //PB0 - PB1 ODR clear

	GPIOB_ODR |= (1u<<0); //PB0 = 1 - PB1 = 0


//	RIGHT_MOTOR_FORWARD();
	GPIOB_ODR &= ~(3U << 10); //PB10 - PB11 ODR clear

	GPIOB_ODR |=  (1U << 10); //PB10 = 1 - PB11 = 0

}

void MOVE_BACKWARD(void)
{

//	RIGHT_MOTOR_BACKWARD();1010
	GPIOB_ODR &= ~(3u<<10); //PB10 - PB11 ODR clear

	GPIOB_ODR |= (1u<<11); //PB10 = 0 - PB11 = 1


//	LEFT_MOTOR_BACKWARD();
	GPIOB_ODR &= ~(3u<<0); //PB0 - PB1 ODR clear

	GPIOB_ODR |= (1u<<1); //PB0 = 0 - PB1 = 1

	//target_speed = 600;

}

#endif /* MOTOR_H_ */

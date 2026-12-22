#include<stdio.h>
#include<stdint.h>
#include"header.h"
#include"motor.h"
#include"usart.h"
#include"adc.h"
#include"i2c.h"
#include"spi.h"


volatile uint8_t who_am_i;
static char previous_command = 0;

int main(void)
{
	INIT();
	USART2_INIT();
	TIM2_INIT();
	ADC1_INIT();
	I2C1_INIT();
	LCD_INIT();
	SPI1_INIT();
	LIS302DL_INIT();
	who_am_i = LIS302DL_READ_REG(LIS302DL_WHO_AM_I);
	STK_INIT();
	LCD_Command(0x01);
	LCD_SetCursor(0,3);
	LCD_Print("SYSTEM ON");
	while(1)
	{
		  /* Read accelerometer when requested by SysTick */
		if (adxl_flag)
		{
			adxl_flag = 0;
			LIS302DL_READ_XYZ(&x, &y, &z);
			 /* Detect bump and reduce target speed */
			LIS302DL_CHECK_BUMP();
			/* Sum of absolute raw axis readings */
			magnitude = (x < 0 ? -(int32_t)x : x)
					  + (y < 0 ? -(int32_t)y : y)
					  + (z < 0 ? -(int32_t)z : z);
			sprintf(buff,"%ld", magnitude);
			LCD_SetCursor(3,0);
			LCD_Print("MAGNITUDE: ");
			LCD_SetCursor(3,13);
			LCD_Print(buff);
		}
		if (bump_restore_flag)
		{
		    bump_restore_flag = 0U;

		    if (power && (command >= '1' && command <= '4'))
		    {
		        target_speed = NORMAL_SPEED;
		    }
		    bump_detected = 0U;
		}
		if(display_flag)
		{
			display_flag = 0;
			display();
		}
		if (command != previous_command)
		{
		    previous_command = command;

		if(command == 's')
		{

//				LCD_Command(0x01);
//				LCD_CLEAR();

				LCD_SetCursor(0,3);

				LCD_Print("ACTIVE_MODE");

				power = 1;

		}else if(command == 'd')
		{

//				LCD_Command(0x01);
//				LCD_CLEAR();
				LCD_SetCursor(0,3);
				LCD_Print("STAND_BYYY");
				power = 0;
				MOTOR_STOP();
		}
		    // Process the new command here
		switch(command)
		{
		    case '0':
		        LCD_SetCursor(1,3);
		        LCD_Print("                 ");
		        LCD_SetCursor(1,3);
		        LCD_Print("STOP");

		        GPIOC_ODR &= ~(1U << 12);
		        GPIOC_ODR &= ~(1U << 13);

		        MOTOR_STOP();
		        break;

		    case '1':
		        if(power)
		        {
		            LCD_SetCursor(1,3);
		            LCD_Print("                 ");
		            LCD_SetCursor(1,3);
		            LCD_Print("RIGHT TURN");

		            target_speed = 600;
		            ROTATE_RIGHT();
		        }
		        break;

		    case '2':
		        if(power)
		        {
		            LCD_SetCursor(1,3);
		            LCD_Print("                 ");
		            LCD_SetCursor(1,3);
		            LCD_Print("FORWARD");

		            target_speed = 600;
		            MOVE_FORWARD();
		        }
		        break;

		    case '3':
		        if(power)
		        {
		            LCD_SetCursor(1,3);
		            LCD_Print("                 ");
		            LCD_SetCursor(1,3);
		            LCD_Print("LEFT TURN");

		            target_speed = 600;
		            ROTATE_LEFT();
		        }
		        break;

		    case '4':
		        if(power)
		        {
		            LCD_SetCursor(1,3);
		            LCD_Print("                 ");
		            LCD_SetCursor(1,3);
		            LCD_Print("BACKWARD");

		            target_speed = 600;
		            MOVE_BACKWARD();
		        }
		        break;

		    default:
		        MOTOR_STOP();
		        break;
		}
	}
}
}


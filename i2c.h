#ifndef I2C_H_
#define I2C_H_

#include<stdint.h>
#include"header.h"

#define LCD_ADDR 0x27

void delay_ms(uint32_t ms)
{
    volatile uint32_t i, j;

    for(i = 0; i < ms; i++)
    {
        for(j = 0; j < 1000; j++);
    }
}


void I2C1_INIT(void)
{
	I2C1_CR1 |= (1 << 15);
	I2C1_CR1 &= ~(1 << 15);  //Reset I2C1

	I2C1_CR2 = 16;  //Set I2C1 Clock Frequency (in MHz)(16 = 16MHz)

	I2C1_CCR = 80; //Set Clock Control (Standard Mode, 100 kHz) ->(16MHz / (2 * 100kHz))

	I2C1_TRISE = 17; //Set Rise Time -> (1000ns / (1/16MHz)) + 1

	I2C1_CR1 |= (1U<<0); //Enable I2C Peripheral

}

void I2C1_START(void)
{
	I2C1_CR1 |= (1U<<8); //Set the START bit

	while(!(I2C1_SR1 & (1U<<0)));  //Wait until SB flag (If bit is set (indicates start condition generated))

	//(void)I2C1_SR1; // Read SR1
}

void I2C1_WRITEADDR(uint8_t address)
{

	I2C1_DR = (address << 1); //Load 7-bit slave address

	uint32_t timeout = 1000;
	while(!(I2C1_SR1 & (1U<<1)))
	{
	    if(--timeout == 0)
	    {
	        // ADDR never came
	        return;
	    }
	} //Wait for ADDR flag


	(void)I2C1_SR1;
	(void)I2C1_SR2;
}

void I2C1_WriteData(uint8_t data)
{
	uint32_t timeout = 1000;
	while(!(I2C1_SR1 & (1U<<7))) //Wait for TXE  Data register empty
	{
	    if(--timeout == 0)
	    {
	        // ADDR never came
	        return;
	    }

	}
	I2C1_DR = data;  //// Send data

	while(!(I2C1_SR1 & (1U<<2)));  //Wait for BTF (Byte transfer finished)
}

void I2C1_Stop(void)
{
	I2C1_CR1 |= (1U<<9); //Set the STOP bit
}

void LCD_Pulse(uint8_t data)
{
	I2C1_WriteData(data | 0x04);     // E = 1
	delay_ms(1);

	I2C1_WriteData(data & ~0x04);    // E = 0
	delay_ms(1);
}

void LCD_SendNibble(uint8_t nibble, uint8_t mode)
{
	uint8_t data;

	data = (nibble & 0xF0) | mode | 0x08;  //(nibble & 0xF0) Extracts the upper four bits  //(Mode) Selects command or data using RS //(0x08) Turns on the backlight

	LCD_Pulse(data);  //Sends the nibble to the LCD
}

void LCD_SendByte(uint8_t value, uint8_t mode)
{
    LCD_SendNibble(value & 0xF0, mode); //Upper four bits

    LCD_SendNibble((value << 4) & 0xF0, mode); //Lower four bits
}

void LCD_Command(uint8_t cmd)
{
	I2C1_START();

    I2C1_WRITEADDR(LCD_ADDR);  // Slave address + Write

    LCD_SendByte(cmd, 0x00);   // RS = 0, command

    I2C1_Stop();
}

void LCD_Data(uint8_t data)
{
	I2C1_START();

    I2C1_WRITEADDR(LCD_ADDR);  // Slave address + Write

    LCD_SendByte(data, 0x01); // RS = 1, character data

    I2C1_Stop();
}

void LCD_INIT(void)
{
    delay_ms(50);

    I2C1_START();
    I2C1_WRITEADDR(LCD_ADDR);
    LCD_SendNibble(0x30, 0); //Initialize LCD in 8-bit interface sequence
    I2C1_Stop();
    delay_ms(1);

    I2C1_START();
    I2C1_WRITEADDR(LCD_ADDR);
    LCD_SendNibble(0x30, 0);
    I2C1_Stop();
    delay_ms(1);

    I2C1_START();
    I2C1_WRITEADDR(LCD_ADDR);
    LCD_SendNibble(0x30, 0);
    I2C1_Stop();
    delay_ms(1);

    // Switch to 4-bit mode
    I2C1_START();
    I2C1_WRITEADDR(LCD_ADDR);
    LCD_SendNibble(0x20, 0);  // 4-bit mode - Switch to 4-bit interface
    I2C1_Stop();
    delay_ms(1);

    // LCD configuration commands
    LCD_Command(0x28);  // 4-bit, 2-line, 5x8 font
    LCD_Command(0x0C);  // Display ON, cursor OFF
    LCD_Command(0x06);  // Increment cursor
    LCD_Command(0x01);  // Clear display

    delay_ms(1);
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t addr;

    if(row == 0)
    {
        addr = 0x80 + col;
    }
    else if(row == 1)
    {
    	addr = 0xC0 + col;
    }
    else if(row == 2)
    {
    	addr= 0x94 + col;
    }
    else
    {
        addr = 0xD4 + col;
    }

    LCD_Command(addr);
}

void LCD_Print(char *str)
{
    while(*str != '\0')
    {
        LCD_Data(*str);

        str++;
    }
}


void LCD_CLEAR(void)
{

	LCD_Command(0x01);
	delay_ms(2);

}

#endif /* I2C_H_ */

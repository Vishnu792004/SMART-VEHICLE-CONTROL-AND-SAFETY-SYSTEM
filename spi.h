#ifndef SPI_H_
#define SPI_H_

#include <stdint.h>
#include "header.h"
#include"motor.h"

/* LIS302DL chip select: PE3, active low */
#define LIS302DL_CS_LOW()  (GPIOE_ODR &= ~(1U << 3))
#define LIS302DL_CS_HIGH() (GPIOE_ODR |=  (1U << 3))

/* LIS302DL register addresses */
#define LIS302DL_WHO_AM_I  0x0F
#define LIS302DL_CTRL_REG1 0x20
#define LIS302DL_STATUS    0x27
#define LIS302DL_OUT_X     0x29
#define LIS302DL_OUT_Y     0x2B
#define LIS302DL_OUT_Z     0x2D

/* Bump-detection settings */
#define BUMP_THRESHOLD      12
#define BUMP_SPEED          300U
#define NORMAL_SPEED        600U
#define BUMP_DURATION_MS    1000U

/* SPI1 transfer: 8-bit, with timeout */
static uint8_t SPI1_TRANSFER(uint8_t data)
{
    uint32_t timeout = 100000U;

    while (!(SPI1_SR & (1U << 1)))  /* TXE */
    {
        if (--timeout == 0U)
            return 0U;
    }

    SPI1_DR = data;

    timeout = 100000U;

    while (!(SPI1_SR & (1U << 0)))  /* RXNE */
    {
        if (--timeout == 0U)
            return 0U;
    }

    return (uint8_t)SPI1_DR;
}

/* Initialize SPI1 and accelerometer CS */
void SPI1_INIT(void)
{
    RCC_AHB1ENR |= (1U << 0) | (1U << 4); /* GPIOA, GPIOE */
    RCC_APB2ENR |= (1U << 12);            /* SPI1 */

    /* PA5, PA6, PA7 -> alternate function */
    GPIOA_MODER &= ~((3U << 10) |
                     (3U << 12) |
                     (3U << 14));

    GPIOA_MODER |= ((2U << 10) |
                    (2U << 12) |
                    (2U << 14));

    /* AF5 for SPI1 */
    GPIOA_AFRL &= ~((0xFU << 20) |
                    (0xFU << 24) |
                    (0xFU << 28));

    GPIOA_AFRL |= ((5U << 20) |
                   (5U << 24) |
                   (5U << 28));

    /* PE3 -> output, active-low chip select */
    GPIOE_MODER &= ~(3U << 6);
    GPIOE_MODER |=  (1U << 6);
    LIS302DL_CS_HIGH();

    /* Configure SPI1:
       Master, software NSS, CPOL=1, CPHA=1, PCLK/16 */
    SPI1_CR1 = 0U;

    SPI1_CR1 = (1U << 2) |  /* Master */
               (1U << 9) |  /* SSM */
               (1U << 8) |  /* SSI */
               (1U << 1) |  /* CPOL */
               (1U << 0) |  /* CPHA */
               (3U << 3);   /* BR = PCLK/16 */

    SPI1_CR1 |= (1U << 6);  /* SPE */
}

/* Read one accelerometer register */
uint8_t LIS302DL_READ_REG(uint8_t reg)
{
    uint8_t value;

    LIS302DL_CS_LOW();

    /* Address bits 7:2; bit 0 = read */
    SPI1_TRANSFER((uint8_t)(reg | 0x80U));
    value = SPI1_TRANSFER(0x00U);

    while (SPI1_SR & (1U << 7))  /* BSY */
    {
    }

    LIS302DL_CS_HIGH();

    return value;
}

/* Write one accelerometer register */
void LIS302DL_WRITE_REG(uint8_t reg, uint8_t value)
{
    LIS302DL_CS_LOW();

    SPI1_TRANSFER((uint8_t)(reg & 0x3Fu));
    SPI1_TRANSFER(value);

    while (SPI1_SR & (1U << 7))  /* BSY */
    {
    }

    LIS302DL_CS_HIGH();
}

/* Initialize LIS302DL */
void LIS302DL_INIT(void)
{
    SPI1_INIT();

    for (volatile uint32_t i = 0; i < 10000U; i++)
    {
    }

    /* Power on; enable X, Y, Z; 100 Hz */
    LIS302DL_WRITE_REG(LIS302DL_CTRL_REG1, 0x47);
}

/* Read raw signed X, Y, Z values */
void LIS302DL_READ_XYZ(volatile int8_t *x,
                       volatile int8_t *y,
                       volatile int8_t *z)
{
    *x = (int8_t)LIS302DL_READ_REG(LIS302DL_OUT_X);
    *y = (int8_t)LIS302DL_READ_REG(LIS302DL_OUT_Y);
    *z = (int8_t)LIS302DL_READ_REG(LIS302DL_OUT_Z);
}

/*
 * Call this after reading X, Y, Z in main.c.
 * It compares the readings against the previous sample.
 *
 * Requires these existing motor.h variables:
 * x, y, z, previous_x, previous_y, previous_z,
 * accel_initialized, bump_detected, bump_timer_ms,
 * bump_restore_flag, power, command, target_speed.
 */
void LIS302DL_CHECK_BUMP(void)
{
    int32_t dx;
    int32_t dy;
    int32_t dz;

    if (!accel_initialized)
    {
        previous_x = x;
        previous_y = y;
        previous_z = z;

        accel_initialized = 1U;
        return;
    }

    dx = (int32_t)x - (int32_t)previous_x;
    dy = (int32_t)y - (int32_t)previous_y;
    dz = (int32_t)z - (int32_t)previous_z;

    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    if (dz < 0) dz = -dz;

    if ((dx >= BUMP_THRESHOLD) ||
        (dy >= BUMP_THRESHOLD) ||
        (dz >= BUMP_THRESHOLD))
    {
        bump_detected = 1U;

        if (power && (command >= '1' && command <= '4'))
        {
            target_speed = BUMP_SPEED;
            bump_timer_ms = BUMP_DURATION_MS;
            bump_restore_flag = 0U;
        }
    }

    previous_x = x;
    previous_y = y;
    previous_z = z;
}

#endif /* SPI_H_ */

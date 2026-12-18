/*
 * stm32l452xx_i2c_driver.c
 *
 *  Created on: Dec 9, 2026
 *      Author: cdac
 */


#include "stm32l452xx_i2c_driver.h"
#include "stm32l452xx.h"

#define HSI_VALUE 	16000000
#define HSE_VALUE	 8000000

uint32_t RCC_GetMSIFreq(void)
{
    static const uint32_t MSIRangeTable[12] = {
        100000U,   200000U,   400000U,   800000U,
        1000000U,  2000000U,  4000000U,  8000000U,
        16000000U, 24000000U, 32000000U, 48000000U
    };

	uint32_t range;
	if((RCC->CR & (1 >> 3) != 0)//If MSIRGSEL is set then
	{
		range = (RCC->CR >> 4) & (0xF);
	}
	else
	{
		range = (RCC->CSR >> 8) & (0xF);
	}

	return (range < 12) ? MSIRangeTable[range] : 4000000;

}

uint32_t RCC_GetPCLK1Value(void)
{
	uint32_t pclk1;
	uint8_t clksrc;
	clksrc = (RCC->CR) >> 2 & (0x3);
	if (Clksrc == 0)
	{
		systemclk = RCC_GetMSIFreq(); /* 00: MSI (4 MHz default at reset) */
	}
	else if(clksrc == 1)
	{
		systemclk = HSI_VALUE/* 01: HSI16 (16 MHz) */
	}
	else if(clksrc == 2)
	{
		systemclk = HSE_VALUE; /* 10: HSE */
	}

	return pclk1;
}
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx , uint8_t EnOrDi)
{
	if(EnOrDi == ENABLE)
	{
		pI2Cx->CR1 |= (1 << I2C_CR1_PE);
	}
	else
	{
		pI2Cx->CR1 &=  ~(1 << I2C_CR1_PE);
	}

}

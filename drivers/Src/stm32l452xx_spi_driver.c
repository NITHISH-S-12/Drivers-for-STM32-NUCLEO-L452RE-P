/*
 * stm32l452xx_spi_driver.c
 *
 *  Created on: Jul 13, 2026
 *      Author: cdac
 */

#include "stm32l452xx_spi_driver.h"
#include "stm32l452xx.h"


static void spi_txe_interrupt_handler(SPI_Handle_t *pSPIHandle);
static void spi_rxne_interrupt_handler(SPI_Handle_t *pSPIHandle);
static void spi_ovr_err_interrupt_handler(SPI_Handle_t *pSPIHandle);




void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
		if(EnorDi == ENABLE)
		{
			if(pSPIx == SPI1)
			{
				SPI1_PCLK_EN();
			}
			else if(pSPIx == SPI2)
			{
				SPI2_PCLK_EN();
			}
			else if(pSPIx == SPI3)
			{
				SPI3_PCLK_EN();
			}
		}
}

void SPI_Init(SPI_Handle_t *pSPIHandle)
{

	//Enable the peripheral clock:
	SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);
	//Configure the SPI_CR1 register
	uint32_t temp_reg = 0;

	//1.Configure the device mode
	temp_reg |= pSPIHandle->SPIConfig.SPI_DeviceMode << SPI_CR1_MSTR;

	//2.Configure the bus config
	if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	{
		//BIMODE to be cleared
		temp_reg &= ~(1<< SPI_CR1_BIDIMODE);
	}
	else if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_HD)
	{
		//BIMODE to be set
		temp_reg |= (1<< SPI_CR1_BIDIMODE);
	}
	else if(pSPIHandle->SPIConfig.SPI_BusConfig ==  SPI_BUS_CONFIG_SIMPLEX_RXONLY)
	{
	    //BITMODE to be cleared
		temp_reg &= ~(1<< SPI_CR1_BIDIMODE);

		//RXonly bit to be set
		temp_reg |= (1<< SPI_CR1_RX_ONLY);
	}

	//3.Configure the serial clock speed of spi(baud rate)
	temp_reg |= pSPIHandle->SPIConfig.SPI_SclkSpeed << SPI_CR1_BR;

	//4. Configure the Data frame
	uint32_t temp_reg2 = 0;
	temp_reg2 |= pSPIHandle->SPIConfig.SPI_DFF << SPI_CR2_DS;


	//5. Configure RX FIFO threshold
	if(pSPIHandle->SPIConfig.SPI_DFF <= 7)
	{
	    temp_reg2 |= (1U << SPI_CR2_FRXTH);
	}

	//6.Configure the CPOL
	temp_reg |= pSPIHandle->SPIConfig.SPI_CPOL << SPI_CR1_CPOL ;

	//7.Configure the CPHA
	temp_reg |= pSPIHandle->SPIConfig.SPI_CPHA << SPI_CR1_CPHA;

	//Assign the temp_reg value to the CR1 register of SPI
	pSPIHandle->pSPIx->CR1 = temp_reg;

	//Assign the temp_reg2 value to the CR2 register of SPI
	pSPIHandle->pSPIx->CR2 = temp_reg2;
}

/*void SPI_DeInit()
{

}*/

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPI, uint32_t FlagName)
{
	if(pSPI->SR & FlagName)
	{
		return FLAG_SET;

	}
	return FLAG_RESET;
}




void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len)
{
	while(Len > 0)
	{
		//1. wait until  TXE is set
		while(SPI_GetFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET);

		//2.Check the DFF bit in CR2 is less than or equal to 8 bits
		if(((pSPIx->CR2 >> SPI_CR2_DS) & 0x0F) <= 7)
		{
			//Equal or less than 8 bit we will fix as 8 bit frame.
			//load the data in to DR.
			 *((__vo uint8_t *)&pSPIx->DR) = *pTxBuffer;

			 /*    HOW DOES IT WORK?
			 *
			 *    Step 1: &pSPIx->DR
			 *            Gets the ADDRESS of the SPI data register.
			 *
			 *    Step 2: (__vo uint8_t *)&pSPIx->DR
			 *            Treats that address as a pointer to an 8-bit
			 *            volatile object.
			 *
			 *    Step 3: *((__vo uint8_t *)&pSPIx->DR)
			 *            The * dereferences the pointer.
			 *            It refers to the actual register memory location,
			 *            so we can write a value to it.
			 *
			 *    Step 4: *pTxBuffer
			 *            Reads one byte from the transmit buffer.
			 *
			 *    Step 5: Assignment (=)
			 *            Writes that byte to the SPI data register
			 *            using an 8-bit access.*/
			 /*Since in the stm32 nucleo l452re-p data register is 16bit value.We are convert the address of data register as pointer of 16bit value to 8bit value
			  * so if we read that data register then first 8 bit only we can fetch
			  */
			Len--;
			pTxBuffer++;
		}
		else
		{
			//more than 8 bits we will fix as 16 bit frame.
			*((__vo uint16_t*)&pSPIx->DR) = *((uint16_t*)pTxBuffer);
			Len -= 2;
			pTxBuffer += 2;
		}
	}
}


void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len) //Len is number of bytes
{

	while(Len > 0)
		{
			//1. wait until  RXNE is set
			while(SPI_GetFlagStatus(pSPIx, SPI_RXNE_FLAG) == FLAG_RESET);

			//2.Check the DFF bit in CR2 is less than or equal to 8 bits
			if(((pSPIx->CR2 >> SPI_CR2_DS) & 0x0F) <= 7)
			{
				//Equal or less than 8 bit we will fix as 8 bit frame.
				//load the data from  DR to Rxbuffer Address.
				*(pRxBuffer) = *((__vo uint8_t *)&pSPIx->DR);
				Len--;
				pRxBuffer++;
			}
			else
			{
				//more than 8 bits we will fix as 16 bit frame.
				*((uint16_t*)pRxBuffer) = pSPIx->DR;
				Len--;
				Len--;
				pRxBuffer += 2;
			}


		}

}

<<<<<<< HEAD
=======




>>>>>>> ffa7825 (Laptop dec 20)
uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t Len)
{
		uint8_t state = pSPIHandle->TxState;
		if(state != SPI_BUSY_IN_TX)
		{
			//1.Save the Tx buffer address and Len information in some global variables
			pSPIHandle->pTxBuffer = pTxBuffer;
			pSPIHandle->TxLen = Len;

			//2.  Mark the SPI state as busy in transmission so that
			//    no other code can take over same SPI peripheral until transmission is over
			pSPIHandle->TxState = SPI_BUSY_IN_TX;

			//3. Enable the TXEIE control bit to get interrupt whenever TXE flag is set in SR
			pSPIHandle->pSPIx->CR2 |= ( 1 << SPI_CR2_TXEIE);
		}

		return state;
}

uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len)
{


<<<<<<< HEAD
	uint8_t state = pSPIHandle->RxState;
=======
	uint8_t state = pSPIHandle->Rxstate;
>>>>>>> ffa7825 (Laptop dec 20)
	if(state != SPI_BUSY_IN_RX)
	{
		//1.Save the Tx buffer address and Len information in some global variables
		pSPIHandle->RxBuffer = pRxBuffer;
		pSPIHandle->RxLen = Len;

		//2.  Mark the SPI state as busy in transmission so that
		//    no other code can take over same SPI peripheral until transmission is over
		pSPIHandle->Rxstate = SPI_BUSY_IN_RX;

		//3. Enable the TXEIE control bit to get interrupt whenever TXE flag is set in SR
		pSPIHandle->pSPIx->CR2 |= ( 1 << SPI_CR2_RXNEIE);
	}

	return state;

}

/*********************************************************************
 * @fn              - SPI_PeripheralControl
 *
 * @brief           -
 *
 * @param[in]       -
 * @param[in]       -
 * @param[in]       -
 *
 * @return          -
 *
 * @Note            -
 */

void SPI_PeripheralControl(SPI_RegDef_t *pSPIx , uint8_t EnOrDi)
{
	if(EnOrDi == ENABLE)
	{
		pSPIx->CR1 |= (1 << SPI_CR1_SPE);
	}
	else
	{
		pSPIx->CR1 &=  ~(1 << SPI_CR1_SPE);
	}

}
/*********************************************************************
 * @fn              - SPI_SSI Config
 *
 * @brief           -
 *
 * @param[in]       -
 * @param[in]       -
 * @param[in]       -
 *
 * @return          -
 *
 * @Note            -
 */
void SPI_SSIConfig(SPI_RegDef_t *pSPIx , uint8_t EnOrDi)
{

	if(EnOrDi == ENABLE)
	{
		pSPIx->CR1 |= (1 << SPI_CR1_SSI);
	}
	else
	{
		pSPIx->CR1 &= ~(1 << SPI_CR1_SSI);
	}

}


/*********************************************************************
 * @fn              - SPI_SSOE Config
 *
 * @brief           -
 *
 * @param[in]       -
 * @param[in]       -
 * @param[in]       -
 *
 * @return          -
 *
 * @Note            -
 */
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx , uint8_t EnOrDi)
{

	if(EnOrDi == ENABLE)
	{
		pSPIx->CR2 |= (1 << SPI_CR2_SSOE);
	}
	else
	{
		pSPIx->CR2 &= ~(1 << SPI_CR2_SSOE);
	}

}

/*
 * IRQ Configuration and ISR handling
*/
/*Configure the IRQ number of SPI pin(enabling and setup the interrupt number)*/
void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
if(EnorDi == ENABLE)
	{
		if(IRQNumber <= 31)
		{
			//Program ISER0 register
			*NVIC_ISER0 |= (1 << IRQNumber);  //for upto 31 IRQ Number
		}
		else if(IRQNumber > 32 && IRQNumber < 64)
		{
			//Program ISER1 register
			*NVIC_ISER1 |= (1 << IRQNumber%32); //for upto 32 to 64 IRQ Number
		}
		else if(IRQNumber >= 64 && IRQNumber < 96)
		{
			//Program ISER2 register 		 //for upto 64 to 95 IRQ Number
			*NVIC_ISER2 |= (1 << IRQNumber%64); //for upto 32 to 64 IRQ Number
		}

	}
	else
	{
				if(IRQNumber <= 31)
				{
					*NVIC_ICER0 |= (1 << IRQNumber);  //for upto 31 IRQ Number//Program ICER0 register
				}
				else if(IRQNumber > 32 && IRQNumber < 64)
				{
					*NVIC_ICER1 |= (1 << IRQNumber%32);
				}
				else if(IRQNumber >= 64 && IRQNumber < 96)
				{
					*NVIC_ICER2 |= (1 << IRQNumber%64); //for upto 32 to 64 IRQ Number//Program ICER2 register
				}

	}
}



void SPI_IRQHandling(SPI_Handle_t *pHandle)
{
	uint8_t temp1, temp2;

	//First check for TXE
<<<<<<< HEAD
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_TXE);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_TXE);

	if(temp1 && temp2)
	{
		//handle txe
		spi_txe_interrupt_handler(pHandle);
	}

	//Check for RXE
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_RXNE);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_RXNEIE);

	if(temp1 && temp2)
	{
		//handle rxe
		spi_rxne_interrupt_handler(pHandle);
	}

	//check for ovr(overrun error) flag
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_OVR);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_ERRIE);

	if(temp1 && temp2)
	{
		//handle ovr error
		spi_ovr_err_interrupt_handler(pHandle);
	}
}

//Some Helper Function Implementation

static void spi_txe_interrupt_handler(SPI_Handle_t *pSPIHandle)
{

			//2.Check the DFF bit in CR2 is less than or equal to 8 bits
			if(((pSPIHandle->pSPIx->CR2 >> SPI_CR2_DS) & 0x0F) <= 7)
			{
				//Equal or less than 8 bit we will fix as 8 bit frame.
				//load the data in to DR.
				 *((__vo uint8_t *)&pSPIHandle->pSPIx->DR) = *pSPIHandle->pTxBuffer;

				 /*    HOW DOES IT WORK?
				 *
				 *    Step 1: &pSPIx->DR
				 *            Gets the ADDRESS of the SPI data register.
				 *
				 *    Step 2: (__vo uint8_t *)&pSPIx->DR
				 *            Treats that address as a pointer to an 8-bit
				 *            volatile object.
				 *
				 *    Step 3: *((__vo uint8_t *)&pSPIx->DR)
				 *            The * dereferences the pointer.
				 *            It refers to the actual register memory location,
				 *            so we can write a value to it.
				 *
				 *    Step 4: *pTxBuffer
				 *            Reads one byte from the transmit buffer.
				 *
				 *    Step 5: Assignment (=)
				 *            Writes that byte to the SPI data register
				 *            using an 8-bit access.*/
				 /*Since in the stm32 nucleo l452re-p data register is 16bit value.We are convert the address of data register as pointer of 16bit value to 8bit value
				  * so if we read that data register then first 8 bit only we can fetch
				  */
				pSPIHandle->TxLen--;
				pSPIHandle->pTxBuffer++;
			}
			else
			{
				//more than 8 bits we will fix as 16 bit frame.
				*((__vo uint16_t*)&pSPIHandle->pSPIx->DR) = *((uint16_t*)pSPIHandle->pTxBuffer);
				pSPIHandle->TxLen -= 2;
				pSPIHandle->pTxBuffer += 2;
			}



			if(!pSPIHandle->TxLen)
			{
				//If TxLen is zero, so close the spi transmission and inform the application that Tx is over
				SPI_CloseTransmission(pSPIHandle);
				SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_TX_CMPLT);
			}
}



static void spi_rxne_interrupt_handler(SPI_Handle_t *pSPIHandle)
{


	//1.Check the DFF bit in CR2 is less than or equal to 8 bits
	if(((pSPIHandle->pSPIx->CR2 >> SPI_CR2_DS) & 0x0F) <= 7)
		//Equal or less than 8 bit we will fix as 8 bit frame.
		//load the data from  DR to Rxbuffer Address.
	{
		*(pSPIHandle->pRxBuffer) = *((__vo uint8_t *)&pSPIHandle->pSPIx->DR);
		pSPIHandle->RxLen--;
		pSPIHandle->pRxBuffer++;
	}
	else
	{
		//more than 8 bits we will fix as 16 bit frame.
		*((uint16_t*)pSPIHandle->pRxBuffer) = pSPIHandle->pSPIx->DR;
		pSPIHandle->RxLen--;
		pSPIHandle->RxLen--;
		pSPIHandle->pRxBuffer += 2;
	}

	if(!pSPIHandle->RxLen)
	{
		//When reception is completed, turn off the RXNEIE interrupt
		SPI_CloseReception(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_RX_CMPLT);

	}


}

static void spi_ovr_err_interrupt_handler(SPI_Handle_t *pSPIHandle)
{

	uint8_t temp;
	//1.clear the fLAG
	//We should not read the data and status register when the TX state is busy Because, the application has to read, right? Because that data may be required by the application.
	if(pSPIHandle->TxState != SPI_BUSY_IN_TX)
	{
		temp = pSPIHandle->pSPIx->DR;
		temp = pSPIHandle->pSPIx->SR;
	}

	//2.Inform the application
	SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_OVR_ERR);

}


void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx)
{
	uint8_t temp;
	temp = pSPIx->DR;
	temp = pSPIx->SR;
	(void)temp;
}

void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx->CR2 &= ~ (1 << SPI_CR2_TXEIE);
	pSPIHandle->pTxBuffer = NULL;
	pSPIHandle->TxLen = 0;
	pSPIHandle->TxState = SPI_READY;
}


void SPI_CloseReception(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pRxBuffer = NULL;
	pSPIHandle->RxLen = 0;
	pSPIHandle->RxState = SPI_READY;
	SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_RX_CMPLT);
}


__weak void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t AppEv)
{
	//This is a weak implementation. The application may override this function.
=======
	temp1 = pHandle->pSPIx->SR;
>>>>>>> ffa7825 (Laptop dec 20)
}



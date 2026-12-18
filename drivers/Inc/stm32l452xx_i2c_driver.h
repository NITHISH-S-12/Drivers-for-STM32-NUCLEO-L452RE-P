/*
 * stm32l452xx_i2c_driver.h
 *
 *  Created on: Dec 10, 2026
 *      Author: cdac
 */


/*
 * Configuration structure for I2Cx peripheral
 */
typedef struct
{
	uint32_t I2C_SCLSpeed;
	uint8_t  I2C_DeviceAddress;
	uint8_t  I2C_AckControl;
	uint8_t  I2C_FMDutyCycle;

}I2C_Config_t;



/*
 * Handle structure for I2Cx peripheral
 */
typedef struct
{
	I2C_RegDef_t pI2C;
	I2C_Config_t I2C_Config;
}I2C_handle_t;



/*
 * @I2C_SCLSpeed
 */

#define I2C_SCL_SPEED_SM      100000U
#define I2C_SCL_SPEED_FM2K    200000U
#define I2C_SCL_SPEED_FM4K    400000U
#define I2C_SCL_SPEED_FMP     1000000U



/*
 * @I2C_ACK and NACK Control
 */
#define I2C_ACK 					0
#define I2C_NACK				    1

/*
 * @I2C_FMDutyCycle
 */
#define I2C_FM_DUTY_2				0
#define I2C_FM_DUTY_16_9			1


/*
 *  Peripheral Clock Setup
 */
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);


/*
 * Init  and De-initselected
 */
void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_RegDef_t *pI2Cx);


/*
 *  Enable or Disable I2C Peripheral
 */
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx , uint8_t EnOrDi);


/*
 *I2C FLag Status
 */
uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2C, uint32_t FlagName);


/*
 * IRQ Configuration and ISR handling
 */
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);/*Configure the IRQ number of GPIO pin(enabling and setup the interrupt number)*/

void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority);

void I2C_IRQHandling(I2C_Handle_t *pHandle);/*IRQ handling means whenever the interrupt triggers the user application, then the user application call this IRQ handling function to process the interrupt*/


/*
 * Application Callback
 */
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEv);




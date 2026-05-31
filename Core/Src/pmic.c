#include "pmic.h"
#include "dtc.h"
#include "i2c.h"

static PMIC_Reg07Data_t reg07Data; //PMIC Register에서 읽은 1byte 데이터를 저장할 변수
static PMIC_Reg08Data_t reg08Data;

static volatile uint8_t i2cBusy = 0U; //I2C DMA가 동작 중인지 표시하는 flag/0: 사용 가능, 1: I2C DMA 동작 중

static volatile uint8_t currentReadReg = 0U; //현재 어떤 Register를 읽는 중인지 저장,  Callback에서 Reg07 처리인지 Reg08 처리인지 구분하기 위해 사용

static uint8_t VoutLowValue = 0x20U;
static uint8_t VoutHighValue = 0x00U;

void PMIC_Process(void)
{
	if (i2cBusy != 0U) //이미 I2C DMA가 동작 중이면 Callback이 올 때까지 대기.
	    {
	        return;
	    }

	currentReadReg = PMIC_UV_OV_REG; //먼저 Reg 0x07, UV/OV Fault Register 읽기 시작

	if(HAL_I2C_Mem_Read_DMA(&hi2c1, MP5475_I2C_SLAVE_ADDR, PMIC_UV_OV_REG,
                              I2C_MEMADD_SIZE_8BIT,&reg07Data.data,1U) == HAL_OK)
	{
		i2cBusy = 1U;
	}
	else
	{
		currentReadReg = 0U;
		i2cBusy = 0U;
	}
}

void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c)
	{
	    if (hi2c->Instance != hi2c1.Instance)
	    {
	        return;
	    }

	    if (currentReadReg == PMIC_UV_OV_REG)
	    {
	        if ((reg07Data.bits.buckA_uv != 0U) ||
	            (reg07Data.bits.buckB_uv != 0U) ||
	            (reg07Data.bits.buckC_uv != 0U) ||
	            (reg07Data.bits.buckD_uv != 0U))
	        {
	            DTC_Create(DTC_BRAKE_UV_FAULT,
	                       PMIC_UV_OV_REG,
	                       reg07Data.data);
	        }

	        if ((reg07Data.bits.buckA_ov != 0U) ||
	            (reg07Data.bits.buckB_ov != 0U) ||
	            (reg07Data.bits.buckC_ov != 0U) ||
	            (reg07Data.bits.buckD_ov != 0U))
	        {
	            DTC_Create(DTC_BRAKE_OV_FAULT,
	                       PMIC_UV_OV_REG,
	                       reg07Data.data);
	        }

	        currentReadReg = PMIC_OC_REG;

	        if (HAL_I2C_Mem_Read_DMA(&hi2c1,
	                                 MP5475_I2C_SLAVE_ADDR,
	                                 PMIC_OC_REG,
	                                 I2C_MEMADD_SIZE_8BIT,
	                                 &reg08Data.data,
	                                 1U) != HAL_OK)
	        {
	            currentReadReg = 0U;
	            i2cBusy = 0U;
	        }
	    }
	    else if (currentReadReg == PMIC_OC_REG)
	    {
	    	if ((reg08Data.bits.buckA_oc != 0U) ||
	    	            (reg08Data.bits.buckB_oc != 0U) ||
	    	            (reg08Data.bits.buckC_oc != 0U) ||
	    	            (reg08Data.bits.buckD_oc != 0U))
	    	        {
	    	            DTC_Create(DTC_BRAKE_OC_FAULT,
	    	                       PMIC_OC_REG,
	    	                       reg08Data.data);
	    	        }

	    	        currentReadReg = 0U;
	    	        i2cBusy = 0U;
	    }
	}

void PMIC_SetVout(void)
{
	/*if (i2cBusy != 0U) //이미 I2C DMA가 동작 중이면 Callback이 올 때까지 대기.
		    {
		        return;
		    }

	HAL_I2C_Mem_Write_DMA(&hi2c1, MP5475_I2C_SLAVE_ADDR, PMIC_VOUTA_LOW_REG, I2C_MEMADD_SIZE_8BIT, &voutValue, 1U);
	*/
}

#ifndef PMIC_H
#define PMIC_H

#include <stdint.h>

/*
 * MP5475_I2C_SLAVE_ADDR : MP5475 데이터시트 기준 I2C Slave Address는 0x60이다.
 * STM32 HAL의 I2C 함수는 7-bit 주소를 그대로 넣는 것이 아니라 주소를 왼쪽으로 1bit shift한 값을 사용하는 경우가 많다.
 *
 * 따라서 0x60U << 1 형태로 정의하였다. 0x60 = 0b0110_0000   ->   0x60 << 1 = 0b1100_0000
 *
 * 마지막 1bit는 I2C 전송 시 Read / Write bit로 사용되는 영역이기 때문에,
 * 7-bit Slave Address를 상위 bit 위치로 맞추기 위해 left shift한다.
 */
#define MP5475_I2C_SLAVE_ADDR   (0x60U << 1)

typedef enum
{
	PMIC_UV_OV_REG = 0x07U,
	PMIC_OC_REG = 0x08U,
	PMIC_SYSTEM_REG = 0x09U,
    PMIC_VOUTA_HIGH_REG = 0x13U,
	PMIC_VOUTA_LOW_REG = 0x14U
} PMIC_Reg_t;

typedef union
{
	uint8_t data;

	struct
	{
		uint8_t buckD_ov : 1;
		uint8_t buckC_ov : 1;
		uint8_t buckB_ov : 1;
		uint8_t buckA_ov : 1;
		uint8_t buckD_uv : 1;
		uint8_t buckC_uv : 1;
		uint8_t buckB_uv : 1;
		uint8_t buckA_uv : 1;
	} bits;
} PMIC_Reg07Data_t;

typedef union
{
	uint8_t data;

	struct
	{
		uint8_t buckD_oc_warn : 1;
		uint8_t buckC_oc_warn : 1;
		uint8_t buckB_oc_warn : 1;
		uint8_t buckA_oc_warn : 1;
		uint8_t buckD_oc : 1;
		uint8_t buckC_oc : 1;
		uint8_t buckB_oc : 1;
		uint8_t buckA_oc : 1;
	} bits;
} PMIC_Reg08Data_t;

extern void PMIC_Process(void);

extern void PMIC_SetVout(void);

#endif

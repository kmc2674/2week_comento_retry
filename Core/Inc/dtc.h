#ifndef DTC_H
#define DTC_H

#include <stdint.h>

#define DTC_BRAKE_UV_FAULT      0x0001U
#define DTC_BRAKE_OV_FAULT      0x0002U
#define DTC_BRAKE_OC_FAULT      0x0003U

#define DTC_STATUS_ACTIVE      1U
#define DTC_STATUS_INACTIVE    0U

typedef struct
{
	uint32_t dtcCode;
	uint8_t status;
	uint8_t sourceReg;
	uint8_t sourceData;
}DTC_Record_t;

extern void DTC_Create(uint32_t dtcCode, uint8_t sourceReg, uint8_t sourceData);

extern void DTC_Clear(void);

extern DTC_Record_t * DTC_GetRecord(void);

#endif

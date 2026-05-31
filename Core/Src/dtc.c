    #include "dtc.h"

static DTC_Record_t dtcRecord = {0};

void DTC_Create(uint32_t dtcCode, uint8_t sourceReg, uint8_t sourceData)
{
	dtcRecord.dtcCode = dtcCode;
	dtcRecord.sourceReg = sourceReg;
	dtcRecord.sourceData = sourceData;

	dtcRecord.status = DTC_STATUS_ACTIVE;
}

void DTC_Clear(void)
{
    dtcRecord = (DTC_Record_t){0};

    // TODO: EEPROM 구현 후 Clear된 DTC 상태도 EEPROM에 저장 요청
    //EEPROM_RequestWrite();
}

DTC_Record_t *DTC_GetRecord(void)
{
    return &dtcRecord;
}

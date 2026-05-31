#ifndef EEPROM_H
#define EEPROM_H

#define EEPROM_CMD_READ 0x03U //데이터시트 참고
#define EEPROM_CMD_WRITE 0x02U
#define EEPROM_CMD_WREN 0x06U

#define EEPROM_DTC_ADDR 0x0000U //DTC 데이터를 EEPROM의 0x0000 주소부터 저장

extern void EEPROM_Process(void);

extern void EEPROM_RequestWrite(void);

#endif

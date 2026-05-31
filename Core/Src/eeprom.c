#include "eeprom.h"
#include "dtc.h"
#include "spi.h" //hspi2 사용
#include "gpio.h"//EEPROM_CS_GPIO_PORT, EEPROM_CS_PIN 사용
#include <string.h>//memcpy 함수 사용하기 위해 추가, 이 함수는 C표준 라이브러리의 메모리 복사 함수


static volatile uint8_t eepromWriteRequest = 0U;
static volatile uint8_t spiBusy = 0U;
static uint8_t txBuffer[3U + sizeof(DTC_Record_t)] = {0};//EEPROM에 데이터를 쓰기전에 필요한 명령어 공간이 3byte 필요함 + 구조체 크기만큼 확장
static uint8_t wrenCommand = 0U;

typedef enum
{
    EEPROM_STATE_IDLE = 0U,
    EEPROM_STATE_WREN,
    EEPROM_STATE_WRITE
} EEPROM_State_t;

static volatile EEPROM_State_t eepromState = EEPROM_STATE_IDLE;

void EEPROM_Process(void)
{
	DTC_Record_t *dtc; //dtc는 DTC_Record_t 구조체를 가리키는 포인터 변수다.

	if(eepromWriteRequest == 0)
	{
		return;
	}

	if(spiBusy != 0U)
	{
		return;
	}

	dtc = DTC_GetRecord(); //DTC_GetRecord()는 dtc.c안의 실제 DTC기록 변수의 주소를 반환
	                       //- 그 주소를  dtc에 저장 - dtc를 통해 DTC_Record_t 구조체 안의 멤버를 읽거나 접근 가능

	txBuffer[0] = EEPROM_CMD_WRITE;//EEPROM에 보내는 첫 바이트 -0x02U주소, WRITE 명령어
	txBuffer[1] = (uint8_t)((EEPROM_DTC_ADDR >> 8)& 0xFFU);//EEPROM 주소 상위 byte 0b0000 0000 0000 0000 상위 8비트만 남기려면 8우측 시프트 값을 남기기 위한 FF(1111 1111) and 연산
	txBuffer[2] = (uint8_t)(EEPROM_DTC_ADDR & 0xFFU);//EEPROM 주소 하위 byte

	memcpy(&txBuffer[3], dtc, sizeof(DTC_Record_t));//구조체 내용 중 [3]부터 dtc 내용을 저장, 얼만큼? DTC_RECORD_t 구조체의 크기만큼
	//memcpy(복사받을_주소, 복사할_원본_주소, 복사할_크기);

	wrenCommand = EEPROM_CMD_WREN;

	eepromState = EEPROM_STATE_WREN;

	HAL_GPIO_WritePin(EEPROM_CS_GPIO_Port, EEPROM_CS_Pin, GPIO_PIN_RESET);

	//HAL_SPI_Transmit_DMA(&hspi2, &wrenCommand, 1U);//SPI 핸들 → &hspi2 / 보낼 데이터 주소 → &wrenCommand / 보낼 크기 → 1U

	if(HAL_SPI_Transmit_DMA(&hspi2, &wrenCommand, 1U) == HAL_OK)
	{
		spiBusy = 1U;
	}
	else
	{
		HAL_GPIO_WritePin(EEPROM_CS_GPIO_Port, EEPROM_CS_Pin, GPIO_PIN_SET);

		eepromState = EEPROM_STATE_IDLE;
		spiBusy = 0U;
	}

	//eepromWriteRequest = 0U; //쓰기 요청 비활성화
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
	if (hspi->Instance != hspi2.Instance)
	{
		return;
	}

	HAL_GPIO_WritePin(EEPROM_CS_GPIO_Port, EEPROM_CS_Pin, GPIO_PIN_SET);

	if(eepromState == EEPROM_STATE_WREN)
	{
		eepromState = EEPROM_STATE_WRITE;

		HAL_GPIO_WritePin(EEPROM_CS_GPIO_Port, EEPROM_CS_Pin, GPIO_PIN_RESET);

		if (HAL_SPI_Transmit_DMA(&hspi2, txBuffer, sizeof(txBuffer)) != HAL_OK)
		{
			HAL_GPIO_WritePin(EEPROM_CS_GPIO_Port, EEPROM_CS_Pin, GPIO_PIN_SET);
			eepromState = EEPROM_STATE_IDLE;
			spiBusy = 0U;
		}
	}
	else if (eepromState == EEPROM_STATE_WRITE)
	{
		eepromState = EEPROM_STATE_IDLE;
		spiBusy = 0U;
		eepromWriteRequest = 0U;
	}
}

void EEPROM_RequestWrite(void)
{
	eepromWriteRequest = 1U;//쓰기 요청 활성화
}

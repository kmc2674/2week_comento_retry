#include "uart.h"
#include "usart.h"
#include <string.h>

//HAL_UART_Transmit(UART 핸들,보낼 문자열 주소,보낼 데이터 길이,timeout);
//UART 핸들 → &huart2 / 보낼 문자열 → "System OK\r\n" / 길이 → strlen(msg) / timeout → 100U 정도

void UART_Process(void)
{
	static uint32_t lastTick = 0U;
	const char *msg = "System OK\r\n";

	if((HAL_GetTick() - lastTick) < 1000U)
		return;

	lastTick = HAL_GetTick();

	HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), 100U);
}

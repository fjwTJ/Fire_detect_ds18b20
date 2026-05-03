#include "interrupt.h"

static uint16_t cnt_20ms = 0;
volatile uint8_t f_20ms = 0;
static uint16_t cnt_300ms = 0;
volatile uint8_t f_300ms = 0;
static uint16_t cnt_400ms = 0;

static uint16_t cnt_500ms = 0;
volatile uint8_t blink_flag = 0;
volatile uint16_t temperature = 0;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if(htim->Instance == TIM2)
  {
	if(++cnt_400ms == 400)
	{
		cnt_400ms = 0;
		while(DS18B20_Init());
		temperature = DS18B20_Get_Temperature();
	}
	if(++cnt_500ms == 500)
	{
		cnt_500ms = 0;
		blink_flag = !blink_flag;
	}
	if(++cnt_300ms == 300)
	{
		cnt_300ms = 0;
		f_300ms = 1;
	}
	if(++cnt_20ms == 20)
	{
		KeyScan();
		cnt_20ms = 0;
	}
  }
}

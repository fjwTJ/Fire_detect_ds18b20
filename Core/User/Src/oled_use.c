#include "oled_use.h"

volatile uint8_t tmp_threshold = 30;
volatile uint8_t adc_threshold = 60;
volatile uint8_t warning = 0;
volatile uint8_t set_mode = 0;

// OLED 上电后的启动动画界面
void OLED_INITSHOW(void)
{
	OLED_Init();
	OLED_CLS();
	OLED_ON();
	OLED_ShowChar(12+0,2,'w',16);
	OLED_ShowChar(12+8,2,'a',16);
	OLED_ShowChar(12+16,2,'i',16);
	OLED_ShowChar(12+24,2,'t',16);
	OLED_ShowChar(12+40,2,'a',16);
	
	OLED_ShowChar(12+56,2,'m',16);
	OLED_ShowChar(12+64,2,'o',16);
	OLED_ShowChar(12+64+8,2,'m',16);
	OLED_ShowChar(12+64+16,2,'e',16);
	OLED_ShowChar(12+64+24,2,'n',16);
	OLED_ShowChar(12+64+32,2,'t',16);
	
	HAL_Delay(100);
	OLED_ShowChar(20,5,'o',8);
	HAL_Delay(100);
	OLED_ShowChar(20+16,5,'o',8);
	HAL_Delay(100);
	OLED_ShowChar(20+32,5,'o',8);
	HAL_Delay(100);
	OLED_ShowChar(20+48,5,'o',8);
	HAL_Delay(100);
	OLED_ShowChar(20+64,5,'o',8);
	HAL_Delay(100);
	OLED_ShowChar(20+80,5,'o',8);
}

static void OLED_ShowBlankNum(u8 x, u8 y, u8 len, u8 size2)
{
	u8 i;
	for(i = 0; i < len; i++)
	{
		OLED_ShowChar(x + (size2 / 2) * i, y, ' ', size2);
	}
}

void Key_Process(void)
{
	uint8_t key = Key_Data;

	if(key == 0) return;
	Key_Data = 0;

	if(key == 3)
	{
		set_mode++;
		if(set_mode > 2) set_mode = 0;
	}
	else if(key == 2)
	{
		if(set_mode == 1)
		{
			if(tmp_threshold < 99) tmp_threshold++;
		}
		else if(set_mode == 2)
		{
			if(adc_threshold <= 95) adc_threshold += 5;
			else adc_threshold = 100;
		}
	}
	else if(key == 1)
	{
		if(set_mode == 1)
		{
			if(tmp_threshold > 0) tmp_threshold--;
		}
		else if(set_mode == 2)
		{
			if(adc_threshold >= 5) adc_threshold -= 5;
			else adc_threshold = 0;
		}
	}
}

void Alarm_Process(void)
{
	uint8_t alarm = 0;

	if(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4) == GPIO_PIN_RESET)
	{
		warning = 1;
		alarm = 1;
	}
	else
	{
		warning = 0;
	}
	if((temperature / 10) >= tmp_threshold)
	{
		alarm = 1;
	}
	if(adc_buffer[1] >= adc_threshold)
	{
		alarm = 1;
	}

	if(alarm)
	{
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, blink_flag ? GPIO_PIN_RESET : GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);
	}
}
// OLED 实时数据�?
void OLED_READSHOW(void)
{
	OLED_ShowCN(32,0,0);
	OLED_ShowCN(32+16,0,1);
	OLED_ShowCN(32+16+16,0,2);
	OLED_ShowCN(32+16+16+16,0,3);
	
	// 温度+阈�?
	OLED_ShowCN(0,2,4);
	OLED_ShowCN(16,2,5);
	OLED_ShowChar(16+16,2,':',16);
	OLED_ShowNum(16+16+8,2,temperature/10,2,16);
	// OLED_ShowChar(16+16+8,2,'.',16);
	// OLED_ShowNum(16+16+16+8,2,temperature%10,1,16);

	OLED_ShowCN(64,2,10);
	OLED_ShowCN(64+16,2,11);
	OLED_ShowChar(64+16+16,2,':',16);
	if(set_mode == 1 && !blink_flag)
	{
		OLED_ShowBlankNum(64+16+16+8,2,3,16);
	}
	else
	{
		OLED_ShowNum(64+16+16+8,2,tmp_threshold,3,16);
	}

	// 烟雾+阈�?
	OLED_ShowCN(0,4,8);
	OLED_ShowCN(16,4,9);
	OLED_ShowChar(16+16,4,':',16);
	OLED_ShowNum(16+16+8,4,adc_buffer[1],2,16);

	OLED_ShowCN(64,4,10);
	OLED_ShowCN(64+16,4,11);
	OLED_ShowChar(64+16+16,4,':',16);
	if(set_mode == 2 && !blink_flag)
	{
		OLED_ShowBlankNum(64+16+16+8,4,3,16);
	}
	else
	{
		OLED_ShowNum(64+16+16+8,4,adc_threshold,3,16);
	}

	//火焰
	OLED_ShowCN(0,6,6);
	OLED_ShowCN(16,6,7);
	OLED_ShowChar(16+16,6,':',16);
	OLED_ShowNum(16+16+8,6,warning,1,16);
}
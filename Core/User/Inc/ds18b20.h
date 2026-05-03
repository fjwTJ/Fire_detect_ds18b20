#ifndef __DS18B20_H
#define __DS18B20_H

#include "all.h"

#define  DS18b20_READPIN           GPIO_PIN_7	//修改数据读取引脚
#define  DS18B20_DQ_OUT_HIGH       HAL_GPIO_WritePin(GPIOA, DS18b20_READPIN, GPIO_PIN_SET)
#define  DS18B20_DQ_OUT_LOW        HAL_GPIO_WritePin(GPIOA, DS18b20_READPIN, GPIO_PIN_RESET)
#define  DS18B20_DQ_IN             HAL_GPIO_ReadPin(GPIOA, DS18b20_READPIN)

uint8_t DS18B20_Init(void);
short DS18B20_Get_Temperature(void);

#endif

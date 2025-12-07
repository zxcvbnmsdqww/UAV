#ifndef __INF_LED_H__
#define __INF_LED_H__

#include "gpio.h"
#include "Com_Types.h"
#include "FreeRTOS.h"
#include "task.h"

void Inf_LED_Turn_On(LED_Struct *led);
void Inf_LED_Turn_Off(LED_Struct *led);
void Inf_LED_Blink(LED_Struct *led, uint16_t period);

#endif /* __INF_LED_H__ */

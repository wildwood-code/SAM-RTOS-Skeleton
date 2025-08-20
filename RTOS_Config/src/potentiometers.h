/*******************************************************************************
* Copyright © 2025 Kerry S. Martin, martin@wild-wood.net
* Free for usage without warranty, expressed or implied; attribution required
*
* Filename   : potentiometers.h
* Description:
*   Declares potentiometers task data structure and function
*
* Created    : 2025-08-18
* Modified   : 2025-08-19
* Author     : Kerry S. Martin, martin@wild-wood.net
*******************************************************************************/
#ifndef POTENTIOMETERS_H_INCLUDED
#define POTENTIOMETERS_H_INCLUDED

typedef uint16_t adc_result_t;

typedef struct
{
  QueueHandle_t xQueueADC_pot1;
  QueueHandle_t xQueueADC_pot2;
} Params_TaskReadPotentiometers;

extern void vTaskReadPotentiometers(void *pvParameters);

#endif // POTENTIOMETERS_H_INCLUDED

/*******************************************************************************
* Copyright © 2025 Kerry S. Martin, martin@wild-wood.net
* Free for usage without warranty, expressed or implied; attribution required
*******************************************************************************/
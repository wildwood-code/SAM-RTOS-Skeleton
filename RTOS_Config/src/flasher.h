/*******************************************************************************
* Copyright © 2025 Kerry S. Martin, martin@wild-wood.net
* Free for usage without warranty, expressed or implied; attribution required
*
* Filename   : flasher.h
* Description:
*   Declares LED flasher task data structure and function
*
* Created    : 2025-08-18
* Modified   : 2025-08-19
* Author     : Kerry S. Martin, martin@wild-wood.net
*******************************************************************************/
#ifndef FLASHER_H_INCLUDED
#define FLASHER_H_INCLUDED

#include "potentiometers.h"      // uses adc_result_t

typedef TickType_t (*PFN_CONVERT_ADC)(adc_result_t);

typedef struct
{
    QueueHandle_t xQueueADC_pot;
    uint32_t pin;
    port_group_registers_t *port_group_regs;
    PFN_CONVERT_ADC pfnConvertADC;
} Params_TaskFlasher;

extern void vTaskFlasher(void* pvParameters);

#endif // FLASHER_H_INCLUDED

/*******************************************************************************
* Copyright © 2025 Kerry S. Martin, martin@wild-wood.net
* Free for usage without warranty, expressed or implied; attribution required
*******************************************************************************/
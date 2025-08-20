/*******************************************************************************
* Copyright © 2025 Kerry S. Martin, martin@wild-wood.net
* Free for usage without warranty, expressed or implied; attribution required
*
* Filename   : flasher.c
* Description:
*   Task implementation for a variable-rate LED flasher/toggler
*
* Created    : 2025-08-18
* Modified   : 2025-08-19
* Author     : Kerry S. Martin, martin@wild-wood.net
*******************************************************************************/

#include <stdbool.h>                    // Defines true
#include "definitions.h"                // IWYU pragma: keep (required for FreeRTOS.h)
#include "FreeRTOS.h"                   // IWYU pragma: keep (required for queue.h)
#include "queue.h"                      // FreeRTOS queue
#include "flasher.h"                    // defines Params_TaskFlasher struct


/*******************************************************************************
* Function   : vTaskFlasher
* Arguments  : pvParameters = pointer to Params_TaskFlasher struct
* Returns    : never returns
* Description:
*   FreeRTOS task implenting a variable-rate LED flasher/toggler
*
* General task flow:
*   loop continuously:
*     receive immedate from queue the ADC value
*     if it was received, calculate a new tick interval
*     toggle LED
*     delay for tick interval
*/
void vTaskFlasher(void* pvParameters)
{
    // extract functional parameters from the passed parameter structure
    QueueHandle_t xQueueADC = ((Params_TaskFlasher*)pvParameters)->xQueueADC_pot;
    uint32_t pin = ((Params_TaskFlasher*)pvParameters)->pin;
    port_group_registers_t *port_group_regs = ((Params_TaskFlasher*)pvParameters)->port_group_regs;
    PFN_CONVERT_ADC pfnConvert = ((Params_TaskFlasher*)pvParameters)->pfnConvertADC;

    // calculate the default effective tick period
    TickType_t tick_effective = (*pfnConvert)(0);

    for (;;)
    {
        adc_result_t adc_temp;

        if ( xQueueReceive(xQueueADC, &adc_temp, 0) == pdPASS )
        {   // an ADC result was received, calculate the new effective tick value
            tick_effective = (*pfnConvert)(adc_temp);
        }

        // toggle the LED
        port_group_regs->PORT_OUTTGL = ((uint32_t)1U << pin);

        // delay to generate the effective flash rate
        vTaskDelay(tick_effective);
    }
}


/*******************************************************************************
* Copyright © 2025 Kerry S. Martin, martin@wild-wood.net
* Free for usage without warranty, expressed or implied; attribution required
*******************************************************************************/
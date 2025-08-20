/*******************************************************************************
* Copyright © 2025 Kerry S. Martin, martin@wild-wood.net
* Free for usage without warranty, expressed or implied; attribution required
*
* Filename   : potentiometers.c
* Description:
*   Task implementation to read and queue two ADC values from potentiometers
*
* Created    : 2025-08-18
* Modified   : 2025-08-19
* Author     : Kerry S. Martin, martin@wild-wood.net
*******************************************************************************/

#include <stdbool.h>                    // Defines true
#include "definitions.h"                // IWYU pragma: keep (required for FreeRTOS.h)
#include "FreeRTOS.h"                   // IWYU pragma: keep (required for queue.h)
#include "queue.h"
#include "potentiometers.h"


#define ADC_SAMPLE_INTERVAL_MS      50


typedef enum
{
    STATE_INIT,
    STATE_WAIT_ADC1,
    STATE_WAIT_ADC2
} STATE_POT_ADC_READ;


/*******************************************************************************
* Function   : vTaskReadPotentiometers
* Arguments  : pvParameters = pointer to Params_TaskReadPotentiometers struct
* Returns    : never returns
* Description:
*   FreeRTOS task reading two ADC values from potentiometers
*
* General task flow:
*   loop continuously:
*     select ADC input for potentiometer 1 then initiate a conversion
*     delay for some fixed interval
*     if the ADC conversion is complete (it should always be), queue the reading
*     switch to potentiometer 2 and repeat
*/
void vTaskReadPotentiometers(void *pvParameters)
{
    QueueHandle_t xQueuePot1 = ((Params_TaskReadPotentiometers*)pvParameters)->xQueueADC_pot1;
    QueueHandle_t xQueuePot2 = ((Params_TaskReadPotentiometers*)pvParameters)->xQueueADC_pot2;

    STATE_POT_ADC_READ state = STATE_INIT;

    adc_result_t adc_result;

    ADC_Enable();

    for (;;)
    {
        switch (state)
        {
            case STATE_INIT:
            case STATE_WAIT_ADC1:
            default:
                ADC_ChannelSelect(ADC_POSINPUT_PIN0, ADC_NEGINPUT_GND);
                ADC_ConversionStart();
                vTaskDelay(pdMS_TO_TICKS(ADC_SAMPLE_INTERVAL_MS));
                if (ADC_ConversionStatusGet())
                {
                    adc_result = ADC_ConversionResultGet();
                    xQueueOverwrite(xQueuePot1, (const void*)&adc_result);
                    state = STATE_WAIT_ADC2;
                }
                break;

            case STATE_WAIT_ADC2:
                ADC_ChannelSelect(ADC_POSINPUT_PIN1, ADC_NEGINPUT_GND);
                ADC_ConversionStart();
                vTaskDelay(pdMS_TO_TICKS(ADC_SAMPLE_INTERVAL_MS));
                if (ADC_ConversionStatusGet())
                {
                    adc_result = ADC_ConversionResultGet();
                    xQueueOverwrite(xQueuePot2, (const void*)&adc_result);
                    state = STATE_WAIT_ADC1;
                }
                break;
        }
    }
}

/*******************************************************************************
* Copyright © 2025 Kerry S. Martin, martin@wild-wood.net
* Free for usage without warranty, expressed or implied; attribution required
*******************************************************************************/
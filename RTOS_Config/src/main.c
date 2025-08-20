/*******************************************************************************
  Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This file contains the "main" function for a project.

  Description:
    This file contains the "main" function for a project.  The
    "main" function calls the "SYS_Initialize" function to initialize the state
    machines of all modules in the system
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include "definitions.h"                // SYS function prototypes
#include "FreeRTOS.h"                   // IWYU pragma: keep (required for task.h)
#include "task.h"
#include "queue.h"
#include "potentiometers.h"
#include "flasher.h"


/*******************************************************************************
* Function   : ulLinterpADC
* Arguments  : ulX    = input ADC value (0x0000L - 0x0FFFL)
*              ulY1   = output with ulX==0x0000L
*              ulY2   = output with ulX==0x0FFFL
* Returns    : value linearly interpolated result
* Description:
*   Calculate the linearly interpolated value between ulY1 and ulY2 for an 12-bit
*   ADC input from 0x000L to 0x0FFFL.
*   Note that results for an input outside of the specified range are not defined.
*/
static TickType_t ulLinterpADC(adc_result_t ulX, TickType_t ulY1, TickType_t ulY2)
{
    TickType_t ulResult;
    uint32_t ulCalc;

    if (ulY2 >= ulY1)
    {
        ulCalc = ulY2 - ulY1;
        ulCalc *= ulX;
        ulCalc /= 0x1000L;
        ulResult = ulY1 + ((TickType_t)ulCalc);
    }
    else
    {
        ulCalc = ulY1 - ulY2;
        ulCalc *= ulX;
        ulCalc /= 0x1000L;
        ulResult = ulY1 - ((TickType_t)ulCalc);
    }

    return ulResult;
}


/*******************************************************************************
* Function   : LED1_CalculateTick
* Arguments  : adc    = input ADC value (0x0000L - 0x0FFFL)
* Returns    : calculated tick value (assumes tick period is 1 ms)
* Description:
*   Calculates a tick value for a variable flash rate.
*/
static TickType_t LED1_CalculateTick(adc_result_t adc)
{
  return ulLinterpADC(adc, 100, 500);
}


/*******************************************************************************
* Function   : LED2_CalculateTick
* Arguments  : adc    = input ADC value (0x0000L - 0x0FFFL)
* Returns    : calculated tick value (assumes tick period is 1 ms)
* Description:
*   Calculates a tick value for a variable flash rate.
*/
static TickType_t LED2_CalculateTick(adc_result_t adc)
{
  return ulLinterpADC(adc, 20, 200);
}


// parameter structure passed to vTaskReadPotentiometers()
//   members xQueueADC_pot1 and xQueueADC_pot2 must be initialized after
//   the dynamic ADC queues are created
Params_TaskReadPotentiometers potentiometer_queues;


// parameter structures passed to vTaskFlasher()
//   member xQueueADC_pot must be initialized in the code after the dynamic
//   ADC queues are created
Params_TaskFlasher flasher_LED1 = { 0, LED1_PIN, &PORT_REGS->GROUP[0], LED1_CalculateTick };
Params_TaskFlasher flasher_LED2 = { 0, LED2_PIN, &PORT_REGS->GROUP[0], LED2_CalculateTick };


// *****************************************************************************
// *****************************************************************************
// Section: Main Entry Point
// *****************************************************************************
// *****************************************************************************

int main ( void )
{
    /* Initialize all modules */
    SYS_Initialize ( NULL );

    while ( true )
    {
        /* Maintain state machines of all polled MPLAB Harmony modules. */
        SYS_Tasks ( );

        // create queues used for inter-task communication
        potentiometer_queues.xQueueADC_pot1 = xQueueCreate(1, sizeof(adc_result_t));
        potentiometer_queues.xQueueADC_pot2 = xQueueCreate(1, sizeof(adc_result_t));

        // LED 1 flasher configuration
        flasher_LED1.xQueueADC_pot = potentiometer_queues.xQueueADC_pot1;

        // LED 2 flasher configuration
        flasher_LED2.xQueueADC_pot = potentiometer_queues.xQueueADC_pot2;

        // create tasks
        xTaskCreate(vTaskReadPotentiometers, "POTS", configMINIMAL_STACK_SIZE, (void*)&potentiometer_queues, 2, (TaskHandle_t*)NULL);
        xTaskCreate(vTaskFlasher, "LED1", configMINIMAL_STACK_SIZE, (void*)&flasher_LED1, 1, (TaskHandle_t*)NULL);
        xTaskCreate(vTaskFlasher, "LED2", configMINIMAL_STACK_SIZE, (void*)&flasher_LED2, 1, (TaskHandle_t*)NULL);

        vTaskStartScheduler();
    }

    /* Execution should not come here during normal operation */

    return ( EXIT_FAILURE );
}


/*******************************************************************************
 End of File
*/

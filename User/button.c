#include "button.h"
#include "main.h"
#include "user.h"

#include "FreeRTOS.h"
#include "cmsis_os2.h"
#include "queue.h"
#include "semphr.h"

extern osThreadId_t led_taskHandle;
extern osThreadId_t button_taskHandle;
extern osSemaphoreId_t xShutdownSemaphoreHandle;
/*
TODO реализовать функцию отрабоки дребезка при отпускании максимальный дребезг 700 мкс
*/

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if(GPIO_Pin == INT_button_Pin){
        if(button_taskHandle != NULL)
            { vTaskNotifyGiveFromISR(button_taskHandle, &xHigherPriorityTaskWoken);}
        if(led_taskHandle != NULL)
            { vTaskNotifyGiveFromISR(led_taskHandle, &xHigherPriorityTaskWoken);}
        HAL_GPIO_WritePin(debug_out_GPIO_Port, debug_out_Pin, true);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}

void button_task_func(void *argument){
    
    while(1){
        ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
        print_terminal("button pressed\n");
        osDelay(500);
        if(HAL_GPIO_ReadPin(INT_button_GPIO_Port,INT_button_Pin) == GPIO_PIN_RESET){
            print_terminal("button hold1\n");
        }else{
            continue;
        }
        osDelay(500);
        if(HAL_GPIO_ReadPin(INT_button_GPIO_Port,INT_button_Pin) == GPIO_PIN_RESET){
            print_terminal("button hold2\n");
            // Даем семафор для сигнала завершения
            xSemaphoreGive(xShutdownSemaphoreHandle);
        }
    }
}

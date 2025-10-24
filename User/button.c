#include "button.h"
#include "main.h"
#include "user.h"
#include "cmsis_os.h"

extern osThreadId_t led_taskHandle;
extern osThreadId_t button_taskHandle;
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
    }
}

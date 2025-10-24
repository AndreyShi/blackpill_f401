#include "main.h"
#include "cmsis_os.h"

void led_task_func(void *argument){

    while(1){
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        HAL_GPIO_TogglePin(blue_LED_GPIO_Port,blue_LED_Pin);
    }
}
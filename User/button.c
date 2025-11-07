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
extern osMessageQueueId_t debug_queueHandle;
/*
TODO реализовать функцию отрабоки дребезка при отпускании максимальный дребезг 700 мкс
*/

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){

}

void button_task_func(void *argument){
    //сигнал с не нажатой кнопкой равен GPIO_PIN_SET
    //кнопка нажата GPIO_PIN_RESET
    GPIO_PinState cur = GPIO_PIN_SET;
    GPIO_PinState prev = GPIO_PIN_SET;
    int holding_tick = 0;

    while(1){
       cur = HAL_GPIO_ReadPin(user_button_GPIO_Port, user_button_Pin);
       //детектируем переход состояний (фронт, спад)
       if(cur != prev){
          prev = cur;
          if(cur == GPIO_PIN_SET){ 
                printf("cur == GPIO_PIN_SET\n");
                xTaskNotifyGive(led_taskHandle);
          }else if(cur == GPIO_PIN_RESET){ 
                printf("cur == GPIO_PIN_RESET\n");
                holding_tick = 0;
          }
       }
       //состояние удержания кнопки GPIO_PIN_RESET
       if(cur == GPIO_PIN_RESET){
           holding_tick++;
           xQueueSend(debug_queueHandle, &holding_tick, 0);
           if(holding_tick >= 100){
               // Даем семафор для сигнала завершения
               xSemaphoreGive(xShutdownSemaphoreHandle);
               holding_tick = 0;
           }
       } 
       osDelay(10);
    }
}

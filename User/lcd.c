#include "FreeRTOS.h"
#include "cmsis_os2.h"
#include "queue.h"
#include "semphr.h"

#include "lcd.h"
#include <stdbool.h>
#include "cmsis_os.h"

#ifndef USE_SSD1306_128x32

#include "../Component/ssd1306.h"
#include "../Component/ssd1306.c"

//TO DO если обрывается функция upd_lcd ,то дисплей виснет, что то придумать чтоб это обойти 
//ситуации когда передача по i2c Обрывается: сброс NRST
//Идея питание дисплея через транзисторный клич и ножку МК, сброс МК -> сброс дисплея через питание

//TO DO придумать расширение буфера экрана для реализации скроллинга

extern I2C_HandleTypeDef hi2c1;
extern osMessageQueueId_t vref_int_queueHandle;
extern osSemaphoreId_t xShutdownSemaphoreHandle;
extern osMessageQueueId_t debug_queueHandle;
extern osMessageQueueId_t mempage_queueHandle;
extern QueueHandle_t rpm_Queue;
extern QueueHandle_t rpm_error_Queue;
extern QueueHandle_t coolant_Queue;
extern QueueHandle_t coolant_error_Queue;
extern QueueHandle_t checkengine_Queue;
extern QueueHandle_t checkengine_error_Queue;

void init_lcd(void){
    OLED_Init(&oled, &hi2c1);
    OLED_FlipHorizontal(&oled,1);
    OLED_FlipVertical(&oled, 1);
    OLED_InvertColors(&oled, true);
}

void print_lcd(int x, int y, const char *format, ...){

    char buff[50] = {0};

    va_list args;
    va_start(args, format);
    vsnprintf(buff, sizeof(buff), format, args);
    va_end(args);

    OLED_WriteString_light(0, &oled, y, x, buff);
}

void upd_lcd(void){
    OLED_UpdateScreen(&oled);
}

void lcd_task_func(void *argument){

    signed char t = 0;
    TickType_t xLastWakeTime = xTaskGetTickCount();
    init_lcd();
    float result = 0.0F;
    int holding_tick = 0;
    int mempage = 0;
    const char* null_message = "NULL";
    const char* er_message = NULL; 

    while(1){
        xQueueReceive(vref_int_queueHandle, &result, 0);
        print_lcd(0, 1, "stm vdda: %.2f", result);
        print_lcd(0, 2,"t: %.2f ",(float)t++); 
        xQueueReceive(mempage_queueHandle, &mempage, 0);
        oled.mempage = mempage;
        print_lcd(0, 3,"m: %4d",mempage);
        xQueueReceive(debug_queueHandle, &holding_tick, 0);
        print_lcd(0, 0,"ht: %4d ",holding_tick);
        
        er_message = null_message; 
        if(xQueueReceive(rpm_error_Queue, &er_message, 0) == pdFAIL){
            float rpm = -1.0F;
            xQueueReceive(rpm_Queue, &rpm, 0);
            print_lcd(0, 4, "rpm: %6.1f", rpm);
        }else{ print_lcd(0, 4, er_message);}

        er_message = null_message;
        if(xQueueReceive(coolant_error_Queue, &er_message, 0) == pdFAIL){
            float coolant = -2.0F;
            xQueueReceive(coolant_Queue, &coolant, 0);
            print_lcd(0, 5, "coolant: %5.1f", coolant);
        }else{ print_lcd(0, 5, er_message);}

        er_message = null_message;
        if(xQueueReceive(checkengine_error_Queue, &er_message, 0) == pdFAIL){
            signed char checkengine = -3;
            xQueueReceive(checkengine_Queue, &checkengine, 0);
            print_lcd(0, 6, "check: %2d", checkengine);
        }else{ print_lcd(0, 6, er_message);}

        upd_lcd(); //18ms на скорости I2C 1MHz 
        //vTaskDelayUntil( &xLastWakeTime, pdMS_TO_TICKS( 100 ) ); // Стабильный период 100ms
        //osDelayUntil()
        osDelay(1);
        if(holding_tick == 100) {
            // Получили сигнал завершения
            oled.mempage = 0;
            memset(oled.buffer, 0, sizeof(oled.buffer));
            print_lcd(8,1,"RESET");
            upd_lcd();
            osDelay(500);// задержка для принятия решения: держим дальше(входим в загрузчик) или отпускаем(просто сброс)
            HAL_NVIC_SystemReset();
        }
    }
}

#endif
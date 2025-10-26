#include "lcd.h"
#include <stdbool.h>
#include "cmsis_os.h"

#ifndef USE_SSD1306_128x32

#include "../Component/ssd1306.h"
#include "../Component/ssd1306.c"

extern I2C_HandleTypeDef hi2c1;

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
    
    while(1){
        print_lcd(0,2,"t: %.2f ",(float)t++); 
        print_lcd(0,3,"s: %4d",uxTaskGetStackHighWaterMark(NULL));
        upd_lcd(); //18ms на скорости I2C 1MHz 
        //vTaskDelayUntil( &xLastWakeTime, pdMS_TO_TICKS( 100 ) ); // Стабильный период 100ms
        //osDelayUntil()
        osDelay(1);
    }
}

#endif
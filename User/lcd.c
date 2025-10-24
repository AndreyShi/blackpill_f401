#include "lcd.h"
#include <stdbool.h>

#ifndef USE_SSD1306_128x32

#include "../Component/ssd1306.h"
#include "../Component/ssd1306.c"

extern I2C_HandleTypeDef hi2c1;

void init_lcd(void){
    OLED_Init(&oled, &hi2c1);
    OLED_Clear(&oled);
    OLED_FlipHorizontal(&oled,1);
    OLED_FlipVertical(&oled, 1);
    OLED_InvertColors(&oled, true);
}

void print_lcd(int x, int y, const char *format, ...){
    va_list args;
    va_start(args, format);
    OLED_WriteString(0, &oled, y, x, (char*)format, args);
    va_end(args);
}

void upd_lcd(void){
    OLED_UpdateScreen(&oled);
}

#endif
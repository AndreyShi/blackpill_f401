#include "button.h"
#include "main.h"
#include "user.h"

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
    if(GPIO_Pin == INT_button_Pin){
        HAL_GPIO_TogglePin(blue_LED_GPIO_Port,blue_LED_Pin);
        printf("Hello from GPIO callback\n");
    }
}
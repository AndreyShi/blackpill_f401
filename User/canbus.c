#include "FreeRTOS.h"
#include "cmsis_os2.h"
#include "queue.h"

#include "../Component/mcp2515.h"
#include "../Component/mcp2515.c"

#include "user.h"

QueueHandle_t rpm_Queue;
QueueHandle_t rpm_error_Queue;

QueueHandle_t coolant_Queue;
QueueHandle_t coolant_error_Queue;

QueueHandle_t checkengine_Queue;
QueueHandle_t checkengine_error_Queue;

/**
  * @brief  Проверка и чтение принятого сообщения (режим опроса)
  * @param  data: указатель на буфер для данных (минимум 8 байт)
  * @retval 0 - сообщения нет, >0 - количество принятых байт
  */
uint8_t MCP2515_Read_Message_Polling_FreeRTOS(uint8_t *data, uint8_t pid, uint32_t timeout) {
  uint32_t wait_start = osKernelGetTickCount();

  while((osKernelGetTickCount() - wait_start) < timeout){
    // ОПРОС флага принятия сообщения в регистре CANINTF (бит 0 - RX0IF)
      if (MCP2515_Read_Register(MCP2515_REG_CANINTF) & 0x01) {
        
        // Читаем DLC чтобы узнать длину данных
        uint8_t dlc = MCP2515_Read_Register(MCP2515_REG_RXB0DLC) & 0x0F;
        
        // Читаем данные из буфера RXB0
        for (int i = 0; i < dlc; i++) {
          data[i] = MCP2515_Read_Register(MCP2515_REG_RXB0D0 + i);
        }
        
        // !!! ВАЖНО: Сбрасываем флаг вручную, записывая 0 в бит RX0IF !!!
        MCP2515_Write_Register(MCP2515_REG_CANINTF, 0x00);
        if(data[2] == pid)
            { return dlc;} // Возвращаем количество принятых байт
      }
      osDelay(1);
  }
  return 0; // Сообщения нет
}

void canbus_task_func(void *argument){

    rpm_Queue = xQueueCreate(1, sizeof(float));
    rpm_error_Queue = xQueueCreate(1, sizeof(const char*));

    coolant_Queue  = xQueueCreate(1, sizeof(float));
    coolant_error_Queue = xQueueCreate(1, sizeof(const char*));

    checkengine_Queue = xQueueCreate(1, sizeof(char));
    checkengine_error_Queue = xQueueCreate(1, sizeof(const char*));
    /*
    while(1){
    MCP2515_Write_Register(MCP2515_REG_CANCTRL, 0x80);
    print_terminal("MCP2515_REG_CANCTRL: %d\n", MCP2515_Read_Register(MCP2515_REG_CANCTRL));
    osDelay(1000);
    }
    */

    MCP2515_Init_ISO15765();
     
    while(1){
        uint8_t rx_data[8] = {0};

        MCP2515_Send_OBD_Request(CAN_OBD_REQUEST_ID, PID_ENGINE_RPM); 
        uint8_t data_length = MCP2515_Read_Message_Polling_FreeRTOS(rx_data, PID_ENGINE_RPM, 50);
        if (data_length > 0) {
          if(Handle_Negative_Response(rx_data, 8)){
              xQueueOverwrite(rpm_error_Queue, &(const char*){"rpm: er    "});
          }else{
              float engine_rpm = Parse_Engine_RPM(rx_data, 8);
              xQueueOverwrite(rpm_Queue, &engine_rpm);
          }
        }else{ xQueueOverwrite(rpm_error_Queue, &(const char*){"rpm: -    "}); }  
        
        osDelay(10); //задержка для восстановления MCP2515
        //TO DO coolant не считывается проверить
        //одиночный запрос только coolant, проверить запрос coolant + Check Engine 
        //Отправляем запрос COOLANT
        MCP2515_Send_OBD_Request(CAN_OBD_REQUEST_ID, PID_COOLANT_TEMP);  
        if(MCP2515_Read_Message_Polling_FreeRTOS(rx_data, PID_COOLANT_TEMP, 50) > 0){
          if(Handle_Negative_Response(rx_data, 8)){
              xQueueOverwrite(coolant_error_Queue, &(const char*){"coolant: er    "});
          }else{
              float t = Parse_Coolant_Temperature(rx_data,8);
              xQueueOverwrite(coolant_Queue, &t);
          }
        }else{ xQueueOverwrite(coolant_error_Queue, &(const char*){"coolant: -    "});}  
        
        osDelay(10); //задержка для восстановления MCP2515
        //Отправляем запрос Check Engine
        MCP2515_Send_OBD_Request(CAN_OBD_REQUEST_ID, PID_DTC_STATUS); 
        if(MCP2515_Read_Message_Polling_FreeRTOS(rx_data, PID_DTC_STATUS, 50) > 0){
          if(Handle_Negative_Response(rx_data, 8)){
              xQueueOverwrite(checkengine_error_Queue, &(const char*){"check: er    "});
          }else{
              DTC_Status dt = Parse_DTC_Status(rx_data,8);
              xQueueOverwrite(checkengine_Queue, &dt.mil_status);
          }
        }else{ xQueueOverwrite(checkengine_error_Queue, &(const char*){"check: -    "});}

        osDelay(100);
    }
}
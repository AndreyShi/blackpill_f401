#include "FreeRTOS.h"
#include "cmsis_os2.h"
#include "queue.h"

#include "../Component/mcp2515.h"
#include "../Component/mcp2515.c"

void canbus_task_func(void *argument){
     
    while(1){
    /*
            uint8_t rx_data[8] = {0};

    MCP2515_Send_OBD_Request(CAN_OBD_REQUEST_ID, PID_ENGINE_RPM); 
    uint8_t data_length = MCP2515_Read_Message_Polling(rx_data, PID_ENGINE_RPM, 50);
    if (data_length > 0) {
      if(Handle_Negative_Response(rx_data, 8)){
          OLED_WriteString(0,&oled,1,0, "rpm: er    ");
      }else{
          //printf("RPM %x %x %x %x %x %x %x %x\n",rx_data[0],rx_data[1],rx_data[2],rx_data[3],rx_data[4],rx_data[5],rx_data[6],rx_data[7]);
          float engine_rpm = Parse_Engine_RPM(rx_data, 8);
          OLED_WriteString(0,&oled,1,0, "rpm: %6.1f",engine_rpm);// 2567.1
      }
    }else{ print("RPM message not coming \n"); }  

    //Отправляем запрос COOLANT
    MCP2515_Send_OBD_Request(CAN_OBD_REQUEST_ID, PID_COOLANT_TEMP);  
    if(MCP2515_Read_Message_Polling(rx_data, PID_COOLANT_TEMP, 50) > 0){
      if(Handle_Negative_Response(rx_data, 8)){
          OLED_WriteString(0,&oled,2,0, "t: er   ");
      }else{
        //printf("TEMP %x %x %x %x %x %x %x %x\n",rx_data[0],rx_data[1],rx_data[2],rx_data[3],rx_data[4],rx_data[5],rx_data[6],rx_data[7]);
        float t = Parse_Coolant_Temperature(rx_data,8);
        OLED_WriteString(0,&oled,2,0, "t: %5.1f",t);  // 103.4
      }
    }else{ print("TEMP message not coming \n");}  

    //Отправляем запрос Check Engine
    MCP2515_Send_OBD_Request(CAN_OBD_REQUEST_ID, PID_DTC_STATUS); 
    if(MCP2515_Read_Message_Polling(rx_data, PID_DTC_STATUS, 50) > 0){
      if(Handle_Negative_Response(rx_data, 8)){
          OLED_WriteString(0,&oled,3,0, "check: er");
      }else{
        //printf("DTC %x %x %x %x %x %x %x %x\n",rx_data[0],rx_data[1],rx_data[2],rx_data[3],rx_data[4],rx_data[5],rx_data[6],rx_data[7]);
        DTC_Status dt = Parse_DTC_Status(rx_data,8);
        OLED_WriteString(0,&oled,3,0, "check: %2d",dt.mil_status);
      }
    }else{ print("DTC message not coming \n");}

    //memset(rx_data,0,8);
    OLED_WriteString(1,&oled,0,0, "data_length: %3d",data_length);
    */
        osDelay(portMAX_DELAY);
    }
}
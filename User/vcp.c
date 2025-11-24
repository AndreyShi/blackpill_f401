#include "vcp.h"
#include "usbd_def.h"

char usb_com_open;
/**
 * @brief Set the control line state CAllBACK object
 * 
 * @param pbuf - параметры 
 * @param length - размер параметров
 */
void set_control_line_state_CAllBACK(uint8_t* pbuf, uint16_t length){
    //биты DTR(Data Terminal Ready)  (wValue & 0x01) и RTS(Request To Send) (wValue & 0x02).
    //wValue=1 — Порт открыт (DTR).
    //wValue=2 — Ручное управление RTS (редко).
    //wValue=3 — Порт открыт с поддержкой RTS/CTS.
    //при length == 0 передается структура, при length != 0 передается массив
    #define DTR_BIT 0x01
    #define RTS_BIT 0x02
    if(length == 0){
      USBD_SetupReqTypedef* req = (USBD_SetupReqTypedef*)pbuf;
      //делаем по & потому что сначала придет 1(DTR) потом 3 (DTR + RTS)
      //можно конечно написать req->wValue == 1 || req->wValue == 3, а если
      //не только 1 и 3? вообщем вариант с & более универсальный
      if(req->wValue & DTR_BIT)
          { usb_com_open = 1;}
      else
          { usb_com_open = 0;}
    }
}
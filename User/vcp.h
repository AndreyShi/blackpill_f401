#ifndef VCP_H
#define VCP_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
void set_control_line_state_CAllBACK(uint8_t* pbuf, uint16_t length);

#ifdef __cplusplus
}
#endif
#endif
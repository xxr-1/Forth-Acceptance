#ifndef __TIME_H
#define __TIME_H

#include "zf_common_headfile.h"

extern uint32 time_count;

void Time_Init(void);
extern volatile unsigned char Time_sign;
#endif
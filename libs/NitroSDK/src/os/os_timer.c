#include "os_internal.h"

#pragma thumb on

u16 data_0212d178; // reserved timer flags

// Marks a hardware timer as reserved by the system
void func_02091dd0(u32 timerNo) {
    data_0212d178 |= 1 << timerNo;
}

#include "os_internal.h"

#pragma thumb on

u32 data_020a2b00 = 0xffffffff; // console type cache

// Returns whether running on an emulator
BOOL func_020913a4(void) {
    return FALSE;
}

// Returns the console type
u32 func_020913a8(void) {
    data_020a2b00 = 0x82000001;
    return data_020a2b00;
}

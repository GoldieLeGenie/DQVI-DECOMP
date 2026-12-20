#include "../sdk_internal.h"
#include "rtc_internal.h"

#pragma thumb on

static BOOL func_02010404(u32 command);

BOOL func_020103ec(void) {
    return func_02010404(0x12);
}

BOOL func_020103f8(void) {
    return func_02010404(0x27);
}

static BOOL func_02010404(u32 command) {
    if (PXI_SendWordByFifo(5, (command << 8) & 0x7F00, FALSE) < 0) {
        return FALSE;
    }
    return TRUE;
}

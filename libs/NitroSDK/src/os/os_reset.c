#include "../sdk_internal.h"

typedef struct UnkResetState {
    vu16 unk_00; // reset requested by ARM7
    u16 unk_02;  // initialized
} UnkResetState;

UnkResetState data_0212d1a0;

void func_0209201c(u32 tag, u32 data, BOOL err);

/* Installs the PXI reset-notification callback (tag 12). */
void func_02091fc8(void) {
    if (data_0212d1a0.unk_02) {
        return;
    }
    data_0212d1a0.unk_02 = TRUE;

    func_0209049c();
    while (!func_0209059c(12, 1)) {
    }
    func_02090550(12, func_0209201c);
}

void func_0209201c(u32 tag, u32 data, BOOL err) {
    if ((u16)((data & 0x7f00) >> 8) == 0x10) {
        data_0212d1a0.unk_00 = TRUE;
    } else {
        OS_Terminate();
    }
}

#include "../sdk_internal.h"

u32 data_0212d1a4;    // locked bank mask
u16 data_0212d1a8[9]; // lock id per bank

// clang-format off
asm u32 func_020920bc(register u32 value) {
    clz r0, r0
    bx lr
}
// clang-format on

#pragma thumb on

void func_020920c4(void) {
    s32 i;

    data_0212d1a4 = 0;
    for (i = 0; i < 9; i++) {
        data_0212d1a8[i] = 0;
    }
}

/* Releases every bank of `bank` held by `lockID`. */
void func_020920e4(u32 bank, u16 lockID) {
    u32 mask;
    u32 enabled = OS_DisableIRQ();

    mask = bank & data_0212d1a4 & 0x1ff;

    while (TRUE) {
        s32 i = 31 - func_020920bc(mask);
        if (i < 0) {
            break;
        }
        mask &= ~(1 << i);
        if (data_0212d1a8[i] == lockID) {
            data_0212d1a8[i] = 0;
            data_0212d1a4 &= ~(1 << i);
        }
    }
    OS_RestoreIRQ(enabled);
}

#pragma thumb off

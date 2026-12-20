#include "../sdk_internal.h"

#pragma thumb on

void OS_Terminate(void) {
    while (TRUE) {
        OS_DisableIRQ();
        func_020921e8();
    }
}

#pragma thumb off

// clang-format off
asm void func_020921e8(void) {
    mov r0, #0
    mcr p15, 0, r0, c7, c0, 4
    bx lr
}
// clang-format on

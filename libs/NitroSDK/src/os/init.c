#include <nitro/reg.h>
#include <nitro/card.h>

// clang-format off
static asm void func_02091728(void) {
    mov     r12, #0x4000000
    ldr     r1, [r12, #0x208]
    str     r12, [r12, #0x208]
loop:
    ldrh    r0, [r12, #0x6]
    cmp     r0, #0x0
    bne     loop
    str     r1, [r12, #0x208]
    bx      lr
}
// clang-format on

#pragma thumb on

void OS_InitAllSystems(void) {
    OS_RegionsInit();
    func_0209049c();
    func_02090a00();
    OS_ExtendedRegionInit();
    OS_InitIRQQueue();
    func_020909d4();
    func_02091be0();
    func_0200ffa8();
    OS_VAlarmSystemInit();
    func_020920c4();
    OS_InitThread();
    func_02091fc8();
    func_02008f64();
    CARD_Init();
    func_020115f8();
    func_02091728();
}

#pragma thumb off

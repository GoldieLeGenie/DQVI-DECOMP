#include <nitro/types.h>

#pragma thumb on

extern void func_0200f190(u32 cnt);
extern void func_0200f3bc(u32 dmaNo);

/* MI module init: gives all shared WRAM to ARM7 and stops DMA 0. */
void func_0200ffa8(void) {
    func_0200f190(3);
    func_0200f3bc(0);
}

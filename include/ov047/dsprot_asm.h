#ifndef OV047_DSPROT_ASM_H
#define OV047_DSPROT_ASM_H

#include "nitro/types.h"

// DS Protect (ov047) hand-written asm that has no C equivalent.
//
// Trampoline of an encrypted function: loads the dispatcher address from its own parameter block (pc-relative,
// obfuscated with `orr ip, pc, pc` and a 0x1000 bias), points ip at the block and jumps through the stack.
// Block: [0] lr save, [1] DSProt_BSS + 0x1000 + key, [2] function + 0x1000, [3] DSProt_BSS + 0x1000 + size of the
// encrypted part, [4] sl save, [5] func_ov047_0218d7a8 (dispatcher) + 0x1000.
// key and size are given with the 0x1000 bias included.
#define DSPROT_TRAMPOLINE(name, key, func, size) \
    asm void name(void) {                        \
        orr ip, pc, pc;                          \
        ands ip, ip, ip;                         \
        moveq ip, #0;                            \
        addne ip, ip, #0x1c;                     \
        ldr ip, [ip, #0x14];                     \
        sub ip, ip, #0x1000;                     \
        stmdb sp!, {ip};                         \
        orr ip, pc, pc;                          \
        ldmia sp!, {pc};                         \
        dcd DSProt_BSS + 1;                      \
        dcd DSProt_BSS + key;                    \
        dcd func + 0x1000;                       \
        dcd DSProt_BSS + size;                   \
        dcd 0;                                   \
        dcd func_ov047_0218d7a8 + 0x1000;        \
    }

// Static initializer: `orr r0, pc, #0` gives the address of the inline table that follows the three instructions,
// then func_ov047_0218d4e0 scrambles each (function + 0x1000, DSProt_BSS + 0x1000 + size) pair and clears the
// initializer's own code. Used as `asm void __sinit_x(void) { DSPROT_SINIT_HEAD; dcd ...; dcd 0; dcd 0 }`.
#define DSPROT_SINIT_HEAD     \
    orr r0, pc, #0;           \
    adds r0, r0, #4;          \
    bne func_ov047_0218d4e0

// .ctor entry of an asm static initializer.
#pragma define_section dsprot_ctor ".ctor" ".ctor" ".ctor" RW
#define DSPROT_CTOR(name, sinit) __declspec(section "dsprot_ctor") void (*const name)(void) = sinit

extern char DSProt_BSS[];
void func_ov047_0218d4e0(u32* table);
void func_ov047_0218d7a8(void);

#endif

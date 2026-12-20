// DS Protect runtime (ov047): call dispatcher of the encrypted functions and the static initializer that scrambles
// the code-encryption functions themselves. Both are hand-written asm with no C equivalent:
// - func_ov047_0218d7a8 takes its parameter block in ip (set by the trampolines), saves sl/lr in it and calls
//   the decrypted function through a register with the caller's r0-r3 restored.
// - __sinit_ov047_0218d7f8 gets its table address with `orr r0, pc, #0` and holds the table inline.
#include "ov047/dsprot.h"
#include "ov047/dsprot_asm.h"

u8* func_ov047_0218d610(u32 key, u32 func, u32 size);
u32 func_ov047_0218d6d0(u32 key, u32 func, u32 size);

/* ip = parameter block of the trampoline: [0] lr save, [1] key, [2] function + 0x1000, [3] size, [4] sl save */
asm void func_ov047_0218d7a8(void) {
    stmdb sp!, {r0, r1, r2, r3}
    str r10, [ip, #0x10]
    mov r10, ip
    str lr, [r10]
    ldmib r10, {r0, r1, r2}
    bl func_ov047_0218d610
    mov ip, r0
    ldmia sp!, {r0, r1, r2, r3}
    blx ip
    stmdb sp!, {r4}
    mov r4, r0
    ldmib r10, {r0, r1, r2}
    bl func_ov047_0218d6d0
    str r0, [r10, #4]
    mov r0, r4
    ldmia sp!, {r4}
    ldr lr, [r10]
    str sp, [r10]
    ldr r10, [r10, #0x10]
    bx lr
}

asm void __sinit_ov047_0218d7f8(void) {
    DSPROT_SINIT_HEAD
    dcd func_ov047_0218d6d0 + 0x1000
    dcd DSProt_BSS + 0x10d0
    dcd func_ov047_0218d610 + 0x1000
    dcd DSProt_BSS + 0x10bc
    dcd func_ov047_0218d7a8 + 0x1000
    dcd DSProt_BSS + 0x1050
    dcd 0
    dcd 0
}

DSPROT_CTOR(DSProt_Ctor_0218d7f8, __sinit_ov047_0218d7f8);

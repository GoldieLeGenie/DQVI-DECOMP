// DS Protect runtime (ov047): trampolines of DSProt_RunChecks0-5 (called from main Global.cpp/TownPart.cpp) and their initializer,
// plus the 0x18-byte .rodata block that the initializer table points at (role unknown).
// Hand-written asm (no C equivalent): see include/ov047/dsprot_asm.h.
#include "ov047/dsprot_asm.h"

extern const u32 data_ov047_0218e5d0[6];

extern char DSProt_RunChecks0[];
extern char DSProt_RunChecks1[];
extern char DSProt_RunChecks2[];
extern char DSProt_RunChecks3[];
extern char DSProt_RunChecks4[];
extern char DSProt_RunChecks5[];

DSPROT_TRAMPOLINE(func_ov047_0218cd60, 0x18a82, DSProt_RunChecks0, 0x108c)

DSPROT_TRAMPOLINE(func_ov047_0218cd9c, 0x18b42, DSProt_RunChecks1, 0x108c)

DSPROT_TRAMPOLINE(func_ov047_0218cdd8, 0x18c02, DSProt_RunChecks2, 0x108c)

DSPROT_TRAMPOLINE(func_ov047_0218ce14, 0x18cc2, DSProt_RunChecks3, 0x108c)

DSPROT_TRAMPOLINE(func_ov047_0218ce50, 0x18d82, DSProt_RunChecks4, 0x1080)

DSPROT_TRAMPOLINE(func_ov047_0218ce8c, 0x18e22, DSProt_RunChecks5, 0x1080)

asm void __sinit_ov047_0218cec8(void) {
    DSPROT_SINIT_HEAD
    dcd func_ov047_0218cd60 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218cd9c + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218cdd8 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218ce14 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218ce50 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218ce8c + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd 0
    dcd 0
    dcd data_ov047_0218e5d0 + 0x1000
}

DSPROT_CTOR(DSProt_Ctor_0218cec8, __sinit_ov047_0218cec8);

const u32 data_ov047_0218e5d0[6] = {
    0xe2ed720b, 0xef69d1b1, 0x2ec32a41, 0x1aa3e665, 0xe9e1c153, 0xe49e8d9c
};

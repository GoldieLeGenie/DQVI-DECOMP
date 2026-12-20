// DS Protect runtime (ov047): trampolines of DSProt_CheckStub0-3 and their initializer.
// Hand-written asm (no C equivalent): see include/ov047/dsprot_asm.h.
#include "ov047/dsprot_asm.h"

extern char DSProt_CheckStub0[];
extern char DSProt_CheckStub1[];
extern char DSProt_CheckStub2[];
extern char DSProt_CheckStub3[];

DSPROT_TRAMPOLINE(func_ov047_0218d380, 0x190ac, DSProt_CheckStub0, 0x1110)

DSPROT_TRAMPOLINE(func_ov047_0218d3bc, 0x191dc, DSProt_CheckStub1, 0x1110)

DSPROT_TRAMPOLINE(func_ov047_0218d3f8, 0x1930c, DSProt_CheckStub2, 0x1110)

DSPROT_TRAMPOLINE(func_ov047_0218d434, 0x1943c, DSProt_CheckStub3, 0x1110)

asm void __sinit_ov047_0218d470(void) {
    DSPROT_SINIT_HEAD
    dcd func_ov047_0218d380 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218d3bc + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218d3f8 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218d434 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd 0
    dcd 0
}

DSPROT_CTOR(DSProt_Ctor_0218d470, __sinit_ov047_0218d470);

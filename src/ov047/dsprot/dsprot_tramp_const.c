// DS Protect runtime (ov047): trampolines of DSProt_Magic0/1 and the initializer of the overlay's trampolines.
// Hand-written asm (no C equivalent): see include/ov047/dsprot_asm.h.
#include "ov047/dsprot_asm.h"

extern char DSProt_Magic0[];
extern char DSProt_Magic1[];
extern char func_ov047_0218d9b4[];
extern char func_ov047_0218d9f0[];
extern char func_ov047_0218dac0[];
extern char func_ov047_0218dfc4[];
extern char func_ov047_0218e000[];

DSPROT_TRAMPOLINE(func_ov047_0218e054, 0x9785, DSProt_Magic0, 0x1008)

DSPROT_TRAMPOLINE(func_ov047_0218e090, 0x9795, DSProt_Magic1, 0x1008)

asm void __sinit_ov047_0218e0cc(void) {
    DSPROT_SINIT_HEAD
    dcd func_ov047_0218dfc4 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218e000 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218d9b4 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218d9f0 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218dac0 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218e054 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd func_ov047_0218e090 + 0x1000
    dcd DSProt_BSS + 0x1024
    dcd 0
    dcd 0
}

DSPROT_CTOR(DSProt_Ctor_0218e0cc, __sinit_ov047_0218e0cc);

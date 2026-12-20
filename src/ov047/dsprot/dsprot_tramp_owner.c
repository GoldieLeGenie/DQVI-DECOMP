// DS Protect runtime (ov047): trampolines of DSProt_CheckEmulator0/1.
// Hand-written asm (no C equivalent): see include/ov047/dsprot_asm.h.
#include "ov047/dsprot_asm.h"

extern char DSProt_CheckEmulator0[];
extern char DSProt_CheckEmulator1[];

DSPROT_TRAMPOLINE(func_ov047_0218d9b4, 0x8d65, DSProt_CheckEmulator0, 0x10ac)

DSPROT_TRAMPOLINE(func_ov047_0218d9f0, 0x8e45, DSProt_CheckEmulator1, 0x10ac)

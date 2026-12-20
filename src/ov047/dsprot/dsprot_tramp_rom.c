// DS Protect runtime (ov047): trampolines of DSProt_CheckRomCrc0/1.
// Hand-written asm (no C equivalent): see include/ov047/dsprot_asm.h.
#include "ov047/dsprot_asm.h"

extern char DSProt_CheckRomCrc0[];
extern char DSProt_CheckRomCrc1[];

DSPROT_TRAMPOLINE(func_ov047_0218dfc4, 0x9145, DSProt_CheckRomCrc0, 0x123c)

DSPROT_TRAMPOLINE(func_ov047_0218e000, 0x93e5, DSProt_CheckRomCrc1, 0x123c)

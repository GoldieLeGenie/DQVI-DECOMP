// DS Protect runtime (ov047): trampoline of DSProt_Crc32.
// Hand-written asm (no C equivalent): see include/ov047/dsprot_asm.h.
#include "ov047/dsprot_asm.h"

extern char DSProt_Crc32[];

DSPROT_TRAMPOLINE(func_ov047_0218dac0, 0x9025, DSProt_Crc32, 0x1090)

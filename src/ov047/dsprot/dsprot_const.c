// DS Protect runtime (ov047): test functions that only return their magic value.
#include "ov047/dsprot.h"

u32 DSProt_Magic0(void) {
    return 0xaa65;
}

u32 DSProt_Magic1(void) {
    return 0xa99f;
}

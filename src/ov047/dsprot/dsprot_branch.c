// DS Protect runtime (ov047): kind of an ARM instruction word (branches are relocated when code is decrypted).
#include "ov047/dsprot.h"

/* 1: blx, 2: bl, 3: b, 0: not a branch */
int DSProt_GetBranchType(u32 insn) {
    u32 top = (insn >> 24) & 0xff;

    if ((top & 0xe) == 0xa) {
        if ((top & 0xf0) == 0xf0) {
            return 1;
        }
        return (top & 1) ? 2 : 3;
    }
    return 0;
}

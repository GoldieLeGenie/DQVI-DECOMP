// DS Protect runtime (ov047): initializer of the RC4 code-encryption functions.
// Hand-written asm (no C equivalent): see include/ov047/dsprot_asm.h.
#include "ov047/dsprot_asm.h"

extern char DSProt_DecryptCode[];
extern char DSProt_EncryptCode[];
extern char DSProt_MakeInverseTable[];
extern char DSProt_Rc4DecryptCode[];
extern char DSProt_Rc4EncryptCode[];
extern char DSProt_Rc4Init[];
extern char DSProt_Rc4NextByte[];

asm void __sinit_ov047_0218e584(void) {
    DSPROT_SINIT_HEAD
    dcd DSProt_Rc4Init + 0x1000
    dcd DSProt_BSS + 0x1084
    dcd DSProt_MakeInverseTable + 0x1000
    dcd DSProt_BSS + 0x1030
    dcd DSProt_Rc4DecryptCode + 0x1000
    dcd DSProt_BSS + 0x1118
    dcd DSProt_Rc4EncryptCode + 0x1000
    dcd DSProt_BSS + 0x1184
    dcd DSProt_DecryptCode + 0x1000
    dcd DSProt_BSS + 0x1058
    dcd DSProt_EncryptCode + 0x1000
    dcd DSProt_BSS + 0x1058
    dcd DSProt_Rc4NextByte + 0x1000
    dcd DSProt_BSS + 0x1058
    dcd 0
    dcd 0
}

DSPROT_CTOR(DSProt_Ctor_0218e584, __sinit_ov047_0218e584);

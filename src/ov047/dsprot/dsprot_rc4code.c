// DS Protect runtime (ov047): decryption/encryption of a block of code with a 16-byte RC4 key.
#include "ov047/dsprot.h"

int DSProt_DecryptCode(const u8* key, u8* src, u8* dst, u32 size) {
    UnkDSProtRc4 ctx;

    DSProt_Rc4Init(&ctx, key, 16);
    return -(DSProt_Rc4DecryptCode(&ctx, (u32)src, (u32)dst, size) == -1);
}

int DSProt_EncryptCode(const u8* key, u8* src, u8* dst, u32 size) {
    UnkDSProtRc4 ctx;

    DSProt_Rc4Init(&ctx, key, 16);
    return -(DSProt_Rc4EncryptCode(&ctx, src, dst, size) == -1);
}

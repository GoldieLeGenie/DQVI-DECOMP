// DS Protect runtime (ov047): RC4 variant used to decrypt/encrypt the protected functions.
// Branch instructions are not encrypted: their offset is moved by 0x402 words instead.
#include "ov047/dsprot.h"

u8 DSProt_Rc4NextByte(UnkDSProtRc4* ctx) {
    u32 i = (ctx->i + 1 + ctx->key) & 0xff;
    u8 ti = ctx->s[i];
    u32 j = (ctx->key + (ti + ctx->j)) & 0xff;
    u8 tj = ctx->s[j];

    ctx->i = i;
    ctx->j = j;
    ctx->s[j] = ti;
    ctx->s[i] = tj;
    return ctx->s[(ti + tj) & 0xff];
}

int DSProt_MakeInverseTable(u8* table) {
    u32* p = (u32*)table;
    u32 v = 0x03020100;
    u32* end = p + 64;

    do {
        *p++ = v ^ 0xffffffff;
        v += 0x04040404;
    } while (p < end);
    return 0;
}

// DS Protect runtime (ov047): RC4 key schedule of the code decryption.
#include "ov047/dsprot.h"

void DSProt_Rc4Init(UnkDSProtRc4* ctx, const u8* key, u32 keySize) {
    u32* p;
    int i;
    u32 j;
    u32 k;
    u32 v;

    k = 0;
    ctx->key = 0xaa;
    ctx->i = k;
    ctx->j = k;
    j = k;
    v = 0x03020100;
    p = (u32*)ctx->s;
    do {
        *p++ = v;
        v += 0x04040404;
    } while (p < (u32*)(ctx->s + 256));
    for (i = 255; i >= 0; i--) {
        u8 t = ctx->s[i];
        u8 u;
        j = (t + (j + key[k])) & 0xff;
        k++;
        u = ctx->s[j];
        ctx->s[j] = t;
        ctx->s[i] = u;
        if (k >= keySize) {
            k = 0;
        }
    }
}

// DS Protect runtime (ov047): RC4 decryption of a block of code (DSProt_Rc4DecryptCode, 0x0218e234).
// src/dst are addresses (u32): with u8* the loop index and d swap registers. Case 1/2 copies the word to dst and
// reads it back from there (a plain `*p = w` schedules the first store too early).
#include "ov047/dsprot.h"

int DSProt_Rc4DecryptCode(UnkDSProtRc4* ctx, u32 src, u32 dst, u32 size) {
    u8 table[256];
    u32 k;

    if (size & 3) {
        return -1;
    }
    DSProt_MakeInverseTable(table);
    for (k = 0; k < size; k += 4) {
        u8* s = (u8*)(src + k);
        u8* d;
        switch (DSProt_GetBranchType(*(u32*)(src + k))) {
        case 1:
        case 2: {
            u32 w;
            u32 op;
            *(u32*)(dst + k) = *(u32*)s;
            w = *(u32*)(dst + k);
            op = (w & 0xff000000) ^ 0x01000000;
            ctx->key += op >> 24;
            *(u32*)(dst + k) = op | (((w & 0xffffff) + 0x402) & 0xffffff);
            break;
        }
        case 3:
            *(u32*)(src + k) ^= 0x01000000;
        default:
            ctx->key = s[0] ^ DSProt_Rc4NextByte(ctx);
            d = (u8*)(dst + k);
            d[0] = ctx->key;
            ctx->key = s[1] ^ DSProt_Rc4NextByte(ctx);
            d[1] = ctx->key;
            d[2] = table[s[2]];
            d[3] = s[3];
            ctx->key = ctx->key * d[2] - d[3];
            break;
        }
    }
    return 0;
}

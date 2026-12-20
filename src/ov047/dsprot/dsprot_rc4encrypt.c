// DS Protect runtime (ov047): RC4 encryption of a block of code (DSProt_Rc4EncryptCode, 0x0218e34c).
// RC4_DecryptInstructions in the DS Protect 1.28 decompilation (github.com/taxicat1/dsprot). Branch words (BLX imm,
// B) get their link bit flipped and their offset moved; other words go through RC4 (bytes 0-1) and the inverse table
// (byte 2), byte 3 is kept, and a BL also flips the link bit of the source word.
// Register allocation: k must be `unsigned long` and the word read through q; byte 3 and the final xor go through
// src + k (any other mix swaps the k/q registers).
#include "ov047/dsprot.h"

static inline void DSProt_Rc4CodeByte(UnkDSProtRc4* ctx, u8* src, u8* dst) {
    int b;
    b = DSProt_Rc4NextByte(ctx) ^ *src;
    ctx->key = *src;
    *dst = b;
}

int DSProt_Rc4EncryptCode(UnkDSProtRc4* ctx, u8* src, u8* dst, u32 size) {
    u8 table[256];
    unsigned long k;
    u32 w;
    u8* q;

    if (size & 3) {
        return -1;
    }
    DSProt_MakeInverseTable(table);
    for (k = 0; k < size; k += 4) {
        q = src + k;
        w = *(u32*)q;
        switch (DSProt_GetBranchType(w)) {
        case 1:
        case 3: {
            u32 op;
            u32 arg;
            u32* p = (u32*)(dst + k);
            ctx->key += w >> 24;
            op = (w & 0xff000000) ^ 0x01000000;
            arg = ((w & 0xffffff) - 0x402) & 0xffffff;
            *p = op | arg;
            break;
        }
        case 2:
            DSProt_Rc4CodeByte(ctx, q, dst + k);
            DSProt_Rc4CodeByte(ctx, q + 1, dst + k + 1);
            ctx->key = ctx->key * q[2] - q[3];
            dst[k + 2] = table[q[2]];
            dst[k + 3] = src[k + 3];
            *(u32*)(src + k) ^= 0x01000000;
            break;
        default:
            DSProt_Rc4CodeByte(ctx, q, dst + k);
            DSProt_Rc4CodeByte(ctx, q + 1, dst + k + 1);
            ctx->key = ctx->key * q[2] - q[3];
            dst[k + 2] = table[q[2]];
            dst[k + 3] = src[k + 3];
            break;
        }
    }
    return 0;
}

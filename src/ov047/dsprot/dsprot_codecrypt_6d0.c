// DS Protect runtime (ov047): re-encryption of a protected function after the call (0218d6d0, called by the
// dispatcher func_ov047_0218d7a8). Same shape as 0218d610 (dsprot_codecrypt.c); split out so it can be merged there.
// Hand-written asm: DSPROT_FLUSH_CACHE (mcr p15 cache maintenance, no C equivalent).
#include "ov047/dsprot.h"

extern char DSProt_BSS[];

int DSProt_DecryptCode(const u8* key, u8* src, u8* dst, u32 size);
int DSProt_EncryptCode(const u8* key, u8* src, u8* dst, u32 size);

#define ROTL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

/* DC_FlushAll + IC_InvalidateAll + DC_WaitWriteBufferEmpty, inlined. */
#define DSPROT_FLUSH_CACHE()                    \
    asm {                                       \
        mov ip, #0;                             \
        mov r1, #0;                             \
    @1: mov r0, #0;                             \
    @2: orr r2, r1, r0;                         \
        mcr p15, 0, ip, c7, c10, 4;             \
        mcr p15, 0, r2, c7, c14, 2;             \
        add r0, r0, #0x20;                      \
        cmp r0, #0x400;                         \
        blt @2;                                 \
        add r1, r1, #0x40000000;                \
        cmp r1, #0;                             \
        bne @1;                                 \
        mov r0, #0;                             \
        mcr p15, 0, r0, c7, c5, 0;              \
        mcr p15, 0, ip, c7, c10, 4;             \
    }

u32 func_ov047_0218d6d0(u32 key, u32 func, u32 size) {
    u32 k[4];
    u32 p;

    p = func;
    p -= 0x1000;
    size -= (u32)DSProt_BSS + 0x1000;
    key -= (u32)DSProt_BSS + 0x1000;
    key += func & 0xffff;
    k[0] = key ^ size;
    k[1] = size ^ ROTL(key, 8);
    k[2] = size ^ ROTL(key, 16);
    k[3] = size ^ ROTL(key, 24);
    DSProt_DecryptCode((u8*)k, (u8*)p, (u8*)p, size);
    DSPROT_FLUSH_CACHE();
    return key + ((u32)DSProt_BSS + 0x1000);
}

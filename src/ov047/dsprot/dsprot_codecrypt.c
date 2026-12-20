// DS Protect runtime (ov047): run-time code encryption. The static initializers hand func_ov047_0218d4e0 a table of
// (function + 0x1000, DSProt_BSS + 0x1000 + size) pairs to scramble at startup; the trampolines call
// func_ov047_0218d7a8 (dsprot_dispatch.c), which decrypts the target (0218d610), runs it and encrypts it again
// (0218d6d0, still a gap: build/wip/dsprot_codecrypt_6d0.c).
// Hand-written asm in this file (no C equivalent): DSPROT_FLUSH_CACHE, mcr p15 cache maintenance (clean+invalidate
// the data cache, invalidate the instruction cache, drain the write buffer).
#include "ov047/dsprot.h"

extern char DSProt_BSS[];   /* defined at the end of the file */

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

void func_ov047_0218d4e0(u32* table) {
    u32* p;
    u32* end;
    u32 key;
    u32 insn;
    u32* code;

    code = table - 3;   /* the three instructions of the static initializer */
    code[2] = 0;
    code[1] = 0;
    code[0] = 0;
    do {
        p = (u32*)(table[0] - 0x1000);
        end = p + ((table[1] - (u32)DSProt_BSS - 0x1000) >> 2);
        key = 0xf0b9a2ea;
        for (; p < end; p++) {
            switch (DSProt_GetBranchType(*p)) {
            case 1:
            case 3:
                insn = ((*p & 0xffffff) - 0x402) & 0xffffff;     /* branch offset - 0x402 words */
                insn = ((*p & 0xff000000) ^ 0x1000000) | insn;     /* bl <-> b / blx h bit */
                *p = insn;
                key = (key ^ (insn >> 24)) & 0xffffff;
                break;
            case 2:
                *p ^= 0x1000000;
            default:
                insn = *p ^ key;
                *p = insn;
                key = (key ^ insn ^ (insn >> 8)) & 0xffffff;
                break;
            }
        }
        DSPROT_FLUSH_CACHE();
        table[0] = table[1] = 0;
        table += 2;
    } while (table[0] != 0);
}

u8* func_ov047_0218d610(u32 key, u32 func, u32 size) {
    u32 k[4];

    key -= (u32)DSProt_BSS + 0x1000;
    size -= (u32)DSProt_BSS + 0x1000;
    k[0] = key ^ size;
    k[1] = size ^ ROTL(key, 8);
    k[2] = size ^ ROTL(key, 16);
    k[3] = size ^ ROTL(key, 24);
    func -= 0x1000;
    DSProt_EncryptCode((u8*)k, (u8*)func, (u8*)func, size);
    DSPROT_FLUSH_CACHE();
    return (u8*)func;
}

/* Anchor of the obfuscated pointers and sizes of the DS Protect tables (the whole .bss of the overlay). */
char DSProt_BSS[0x20];

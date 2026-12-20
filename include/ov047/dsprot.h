#ifndef OV047_DSPROT_H
#define OV047_DSPROT_H

// DS Protect runtime (ov047). The C functions are mixed with hand-written obfuscated trampolines
// (func_ov047_0218cd60.., 0218d380.., 0218d9b4/9f0, 0218dac0, 0218dfc4/e000/e054/e090) that decrypt and
// run them; those and the static initializers are asm bodies (include/ov047/dsprot_asm.h, dsprot_tramp_*.c).

#include "nitro/types.h"

typedef u32 (*UnkDSProtCheck)(void);
typedef u32 (*UnkDSProtCallback)(u32);

typedef struct {
    u32 key;   // 0x00 running value added to the indices
    u32 i;     // 0x04
    u32 j;     // 0x08
    u8 s[256]; // 0x0c
} UnkDSProtRc4;

int DSProt_GetBranchType(u32 insn);
u32 func_ov047_0218dac0(const void* data, u32 size); // trampoline of the CRC-32 DSProt_Crc32
void DSProt_Rc4Init(UnkDSProtRc4* ctx, const u8* key, u32 keySize);
u8 DSProt_Rc4NextByte(UnkDSProtRc4* ctx);
int DSProt_MakeInverseTable(u8* table);
int DSProt_Rc4DecryptCode(UnkDSProtRc4* ctx, u32 src, u32 dst, u32 size); // src/dst: addresses (u32)
int DSProt_Rc4EncryptCode(UnkDSProtRc4* ctx, u8* src, u8* dst, u32 size);

#endif

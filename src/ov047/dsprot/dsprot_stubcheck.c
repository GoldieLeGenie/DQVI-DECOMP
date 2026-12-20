// DS Protect runtime (ov047): integrity checks of the trampoline stubs (their first four instructions).
#include "ov047/dsprot.h"

extern char func_ov047_0218d9b4[];
extern char func_ov047_0218d9f0[];
extern char func_ov047_0218dfc4[];
extern char func_ov047_0218e000[];

u32 DSProt_CheckStub0(void) {
    const u8* code = (const u8*)((u32)(func_ov047_0218d9b4 + 0x1000) - 0x2000) + 0x1000;

    if (code[0] != 0x0f) return 0xb177;
    if (code[1] != 0xc0) return 0xb177;
    if (code[2] != 0x8f) return 0xb177;
    if (code[3] != 0xe1) return 0xb177;
    if (code[4] != 0x0c) return 0xb177;
    if (code[5] != 0xc0) return 0xb177;
    if (code[6] != 0x1c) return 0xb177;
    if (code[7] != 0xe0) return 0xb177;
    if (code[8] != 0x00) return 0xb177;
    if (code[9] != 0xc0) return 0xb177;
    if (code[10] != 0xa0) return 0xb177;
    if (code[11] != 0x03) return 0xb177;
    if (code[12] != 0x1c) return 0xb177;
    if (code[13] != 0xc0) return 0xb177;
    if (code[14] != 0x8c) return 0xb177;
    if (code[15] != 0x12) return 0xb177;
    return 0xaa65;
}

u32 DSProt_CheckStub1(void) {
    const u8* code = (const u8*)((u32)(func_ov047_0218d9f0 + 0x1000) - 0x2000) + 0x1000;

    if (code[0] != 0x0f) return 0xaa65;
    if (code[1] != 0xc0) return 0xaa65;
    if (code[2] != 0x8f) return 0xaa65;
    if (code[3] != 0xe1) return 0xaa65;
    if (code[4] != 0x0c) return 0xaa65;
    if (code[5] != 0xc0) return 0xaa65;
    if (code[6] != 0x1c) return 0xaa65;
    if (code[7] != 0xe0) return 0xaa65;
    if (code[8] != 0x00) return 0xaa65;
    if (code[9] != 0xc0) return 0xaa65;
    if (code[10] != 0xa0) return 0xaa65;
    if (code[11] != 0x03) return 0xaa65;
    if (code[12] != 0x1c) return 0xaa65;
    if (code[13] != 0xc0) return 0xaa65;
    if (code[14] != 0x8c) return 0xaa65;
    if (code[15] != 0x12) return 0xaa65;
    return 0xb177;
}

u32 DSProt_CheckStub2(void) {
    const u8* code = (const u8*)((u32)(func_ov047_0218dfc4 + 0x1000) - 0x2000) + 0x1000;

    if (code[0] != 0x0f) return 0xb177;
    if (code[1] != 0xc0) return 0xb177;
    if (code[2] != 0x8f) return 0xb177;
    if (code[3] != 0xe1) return 0xb177;
    if (code[4] != 0x0c) return 0xb177;
    if (code[5] != 0xc0) return 0xb177;
    if (code[6] != 0x1c) return 0xb177;
    if (code[7] != 0xe0) return 0xb177;
    if (code[8] != 0x00) return 0xb177;
    if (code[9] != 0xc0) return 0xb177;
    if (code[10] != 0xa0) return 0xb177;
    if (code[11] != 0x03) return 0xb177;
    if (code[12] != 0x1c) return 0xb177;
    if (code[13] != 0xc0) return 0xb177;
    if (code[14] != 0x8c) return 0xb177;
    if (code[15] != 0x12) return 0xb177;
    return 0xaa65;
}

u32 DSProt_CheckStub3(void) {
    const u8* code = (const u8*)((u32)(func_ov047_0218e000 + 0x1000) - 0x2000) + 0x1000;

    if (code[0] != 0x0f) return 0xaa65;
    if (code[1] != 0xc0) return 0xaa65;
    if (code[2] != 0x8f) return 0xaa65;
    if (code[3] != 0xe1) return 0xaa65;
    if (code[4] != 0x0c) return 0xaa65;
    if (code[5] != 0xc0) return 0xaa65;
    if (code[6] != 0x1c) return 0xaa65;
    if (code[7] != 0xe0) return 0xaa65;
    if (code[8] != 0x00) return 0xaa65;
    if (code[9] != 0xc0) return 0xaa65;
    if (code[10] != 0xa0) return 0xaa65;
    if (code[11] != 0x03) return 0xaa65;
    if (code[12] != 0x1c) return 0xaa65;
    if (code[13] != 0xc0) return 0xaa65;
    if (code[14] != 0x8c) return 0xaa65;
    if (code[15] != 0x12) return 0xaa65;
    return 0xb177;
}

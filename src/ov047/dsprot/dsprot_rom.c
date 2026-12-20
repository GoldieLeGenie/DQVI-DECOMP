// DS Protect runtime (ov047): reads the same ROM blocks through the card registers and through the SDK
// and compares their CRCs (a flash cart or a patched loader gives different data).
// DS Protect builds this code without constant/copy propagation and without loop-invariant motion
// (the pragmas below): its register addresses are computed at run time from variables (1 << 26, 0x204 - 5).
#include "nitro/types.h"
#include "nitro/card.h"
#include "ov047/dsprot.h"

s32 OS_GetLockID(void);
void OS_ReleaseLockID(u16 lockId);

#define REG_EXMEMCNT (*(vu16*)0x04000204)
#define REG_CARD_CMD ((vu8*)0x040001a8)

static void DSProt_LockRom0(u16 lockId);
static void DSProt_ReadRom0();
static void DSProt_UnlockRom0(u16 lockId);
static void DSProt_LockRom1(u16 lockId);
static void DSProt_ReadRom1();
static void DSProt_UnlockRom1(u16 lockId);

/* Reads 3 blocks of 0x200 bytes from ROM offset 0x1000 with card command 0xb7 (registers at base 0x04000000:
   0x1a1 MCNT, 0x1a4 CNT, 0x1a8 command, 0x100010 data, 0x4000 SCFG_A9ROM, ROM control word of the header
   copy at 0x027ffe60/0x02fffe60), then the same blocks + 0x7000 through CARDi_ReadRom; returns ng * mul when a card
   block differs from the first SDK block or the SDK blocks are all equal, ok * mul otherwise. */
#define DSPROT_CHECK_ROM_CRC(name, lockRom, readRom, unlockRom, ng, ok, mul)                                       \
    u32 name(void) {                                                                                               \
        u32 buffer[0x80];                                                                                          \
        u32 crc[7];                                                                                                \
        u8 command[8];                                                                                             \
        u16 lockId;                                                                                                \
        u32 offset;                                                                                                \
        int block;                                                                                                 \
        int i;                                                                                                     \
        u32 one;                                                                                                   \
        u32 five;                                                                                                  \
        u32 base;                                                                                                  \
        u32 result;                                                                                                \
        u8* bufp;                                                                                                  \
                                                                                                                   \
        offset = 0x1000;                                                                                           \
        lockId = (u16)OS_GetLockID();                                                                              \
        lockRom(lockId);                                                                                           \
        bufp = (u8*)buffer;                                                                                        \
        block = 0;                                                                                                 \
        do {                                                                                                       \
            u16 exmemcnt;                                                                                          \
            u32 ctrl;                                                                                              \
            int pos;                                                                                               \
            u32 address;                                                                                           \
            u8* p;                                                                                                 \
            u32 cmd;                                                                                               \
            u8 op;                                                                                                 \
                                                                                                                   \
            one = 1;                                                                                               \
            exmemcnt = REG_EXMEMCNT;                                                                               \
            REG_EXMEMCNT = REG_EXMEMCNT & ~0x800;                                                                  \
            base = one << 26;                                                                                      \
            five = 5;                                                                                              \
            ctrl = (*(vu32*)((((((*(vu8*)(base + 0x4000)) & 1) + 5) << 18) - 13) << 5) & ~0x07000000) |           \
                   0xa1000000;                                                                                     \
            pos = -(int)(offset & (0x204 - five));                                                                 \
            while (*(vu32*)(base + 0x1a4) & 0x80000000) {                                                          \
            }                                                                                                      \
            *(vu8*)(base + 0x1a1) = 0x80;                                                                          \
            p = command;                                                                                           \
            i = 0;                                                                                                 \
            do {                                                                                                   \
                *p++ = REG_CARD_CMD[i];                                                                            \
            } while (++i < 8);                                                                                     \
            for (address = offset + pos; pos < 0x200; address += 0x200) {                                          \
                op = 0xb7;                                                                                         \
                cmd = 0x04000000;                                                                                  \
                *(vu8*)(cmd + 0x1a8) = op;                                                                         \
                *(vu8*)(cmd + 0x1a9) = address >> 24;                                                              \
                *(vu8*)(cmd + 0x1aa) = address >> 16;                                                              \
                *(vu8*)(cmd + 0x1ab) = address >> 8;                                                               \
                *(vu8*)(cmd + 0x1ac) = address;                                                                    \
                *(vu8*)(cmd + 0x1ad) = 0;                                                                          \
                *(vu8*)(cmd + 0x1ae) = 0;                                                                          \
                *(vu8*)(cmd + 0x1af) = 0;                                                                          \
                *(vu32*)(base + 0x1a4) = ctrl;                                                                     \
                do {                                                                                               \
                    if (*(vu32*)(base + 0x1a4) & 0x800000) {                                                       \
                        u32 data = *(vu32*)(base + 0x100010);                                                      \
                        if (pos >= 0 && pos < 0x200) {                                                             \
                            *(u32*)(bufp + pos) = data;                                                            \
                        }                                                                                          \
                        pos += 4;                                                                                  \
                    }                                                                                              \
                } while (*(vu32*)(base + 0x1a4) & 0x80000000);                                                     \
            }                                                                                                      \
            p = command;                                                                                           \
            i = 0;                                                                                                 \
            do {                                                                                                   \
                REG_CARD_CMD[i] = *p++;                                                                            \
            } while (++i < 8);                                                                                     \
            *(vu16*)(base + 0x204) = exmemcnt;                                                                     \
            crc[block] = func_ov047_0218dac0(buffer, 0x200);                                                       \
            readRom((u32)-1, offset + 0x7000, buffer, 0x200, NULL, NULL, FALSE);                                   \
            crc[block + 3] = func_ov047_0218dac0(buffer, 0x200);                                                   \
            block++;                                                                                               \
            offset += 0x200;                                                                                       \
        } while (block < 3);                                                                                       \
        unlockRom(lockId);                                                                                         \
        OS_ReleaseLockID(lockId);                                                                                  \
        i = 0;                                                                                                     \
        do {                                                                                                       \
            if (crc[3] != crc[i]) {                                                                                \
                result = ng;                                                                                       \
                goto end;                                                                                          \
            }                                                                                                      \
        } while (++i < 3);                                                                                         \
        if (crc[3] == crc[4] && crc[3] == crc[5]) {                                                                \
            result = ng;                                                                                           \
        } else {                                                                                                   \
            result = ok;                                                                                           \
        }                                                                                                          \
    end:                                                                                                           \
        i = 0;                                                                                                     \
        do {                                                                                                       \
            buffer[i] = i;                                                                                         \
        } while (++i < 0x80);                                                                                      \
        return result * mul;                                                                                       \
    }

/* veneers: tail calls through a function pointer (ldr ip, =func; bx ip) */
#define DSPROT_ROM_VENEERS(lockRom, readRom, unlockRom)                                                            \
    static void lockRom(u16 lockId) {                                                                              \
        ((void (*)(u16))CARD_LockRom)(lockId);                                                                     \
    }                                                                                                              \
    static void readRom(u32 dma, const void* src, void* dst, u32 len) {                                            \
        ((void (*)(u32, const void*, void*, u32))CARDi_ReadRom)(dma, src, dst, len);                               \
    }                                                                                                              \
    static void unlockRom(u16 lockId) {                                                                            \
        ((void (*)(u16))CARD_UnlockRom)(lockId);                                                                   \
    }

#pragma opt_propagation off
#pragma opt_loop_invariants off
DSPROT_CHECK_ROM_CRC(DSProt_CheckRomCrc0, DSProt_LockRom0, DSProt_ReadRom0, DSProt_UnlockRom0, 0xfb, 0xf1, 0xb3)
#pragma opt_propagation reset
#pragma opt_loop_invariants reset

DSPROT_ROM_VENEERS(DSProt_LockRom0, DSProt_ReadRom0, DSProt_UnlockRom0)

#pragma opt_propagation off
#pragma opt_loop_invariants off
DSPROT_CHECK_ROM_CRC(DSProt_CheckRomCrc1, DSProt_LockRom1, DSProt_ReadRom1, DSProt_UnlockRom1, 0xf1, 0xfb, 0xbf)
#pragma opt_propagation reset
#pragma opt_loop_invariants reset

DSPROT_ROM_VENEERS(DSProt_LockRom1, DSProt_ReadRom1, DSProt_UnlockRom1)

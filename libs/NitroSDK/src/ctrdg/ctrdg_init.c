// Cartridge initialization (AGB header read, pull-out handling). A unit of its own: its .bss starts at the
// 32-byte aligned data_020a3980 (the function-local static of func_02008fdc) and it reaches data_020a396c
// through its own symbol, unlike ctrdg_common.c.
#include "ctrdg_internal.h"

#pragma thumb on

#define REG_EXMEMCNT (*(vu16*)0x04000204)
#define REG_IME      (*(vu16*)0x04000208)
#define REG_POSTFLG  (*(vu16*)0x04000300)

#define CTRDG_AGB_ROM ((u8*)0x08000000)

UnkCtrdgState     data_020a3984;
UnkCtrdgAgbHeader data_020a39a0 ATTRIBUTE_ALIGN(32); /* copy of the AGB cartridge header */
UnkCtrdgThread    data_020a3a60;                     /* cartridge task thread */

void func_02008f64(void) {
    if (data_020a3984.unk_04) {
        return;
    }
    data_020a3984.unk_04 = TRUE;

    func_02008d4c();
    data_020a3984.unk_08 = FALSE;
    func_0209049c();
    while (!func_0209059c(13, TRUE)) {
    }
    func_02090550(13, func_0200912c);
    func_02008fdc();
    func_02090550(13, NULL);
    func_02090550(13, func_02009148);
    data_020a3984.unk_14 = NULL;
    func_0200919c(&data_020a3a60);
    func_02090550(17, func_02009190);
    func_02008f2c(FALSE);
}

/* Reads the AGB cartridge header and hands it to the ARM7. */
void func_02008fdc(void) {
    static BOOL data_020a3980; /* module info initialized */

    if (data_020a3980) {
        return;
    }
    data_020a3980 = TRUE;
    if (!(REG_POSTFLG & 1)) {
        return;
    }

    {
        const u32      irq = func_0209094c(0x40000);
        const u16      ime = REG_IME;
        UnkCtrdgLock   lock;
        UnkCtrdgCycles cycles;
        s32            phi;

        REG_IME = 1;
        func_02008ea8(data_020a396c.unk_02, &lock);
        phi = (REG_EXMEMCNT & 0x8000) >> 15;
        func_02008e4c(&cycles);
        REG_EXMEMCNT &= ~0x8000;
        DC_InvalidateRange((u8*)&data_020a39a0 + 0x80, 0x40);
        func_0200f24c(1, CTRDG_AGB_ROM + 0x80, (u8*)&data_020a39a0 + 0x80, 0x40);
        REG_EXMEMCNT = (u16)((REG_EXMEMCNT & ~0x8000) | (phi << 15));
        func_02008e80(&cycles);
        func_02008ee4(data_020a396c.unk_02, &lock);

        if (*(u8*)0x027FFF9B != 0 || *(u8*)0x027FFF9A == 0) {
            int                i;
            UnkCtrdgAgbHeader* hdr  = &data_020a39a0;
            UnkCtrdgInfo*      info = CTRDG_INFO;

            info->unk_00 = hdr->unk_be;
            for (i = 0; i < 3; i++) {
                info->unk_02[i] = hdr->unk_b5[i];
            }
            info->unk_06 = hdr->unk_b0;
            info->unk_08 = hdr->unk_ac;

            *(u8*)0x027FFF9B = func_02008da0() ? 1 : 0;
            *(u8*)0x027FFF9A = 1;
        }

        MI_CpuCopyU32((const u32*)0xFFFF0020, (u32*)data_020a39a0.unk_04, 0x9C);
        DC_PurgeAll();
        func_02008efc(((((u32)&data_020a39a0 - 0x02000000) >> 5) << 6) | 1);
        while (data_020a396c.unk_00 != 1) {
            WaitByLoop(1);
        }
        {
            u16 dummy = REG_IME;
            REG_IME   = ime;
        }
        func_0209094c(irq);
    }
}

void func_0200912c(u32 tag, u32 data, BOOL err) {
    if ((data & 0x3F) == 1) {
        data_020a396c.unk_00 = 1;
    } else {
        OS_Terminate();
    }
}

void func_02009148(u32 tag, u32 data, BOOL err) {
    if ((data & 0x3F) == 17) {
        if (!data_020a3984.unk_08) {
            BOOL terminate = FALSE;
            if (data_020a3984.unk_14 != NULL) {
                terminate = data_020a3984.unk_14();
            }
            if (terminate) {
                func_02009180();
            }
            data_020a3984.unk_08 = TRUE;
        }
    } else {
        OS_Terminate();
    }
}

void func_02009180(void) {
    func_02008efc(2);
    OS_Terminate();
}

void func_02009190(u32 tag, u32 data, BOOL err) {
    data_020a3984.unk_00 = 0;
}

#include "gx_internal.h"

/* data_020a4034 (0x20 bytes): texture / texture palette / clear image load state */
typedef struct {
    /* 0x00 */ s32 clearImageBank;
    /* 0x04 */ u32 texStartAddr;
    /* 0x08 */ u32 texPlttStartAddr;
    /* 0x0c */ s32 texPlttBank;
    /* 0x10 */ u32 clearImageAddr;
    /* 0x14 */ s32 texBank;
    /* 0x18 */ u32 texStartAddr2;
    /* 0x1c */ u32 texSize1;
} UnkGxLoad3dState;
UnkGxLoad3dState data_020a4034;

/* texture palette start address per bank combination (in 4KB units) */
const u16 data_02099600[8] = {0x0000, 0x6880, 0x6890, 0x6880, 0x6894, 0x0000, 0x6890, 0x6880};

/* per texture bank combination: start address, second block address and first block size (in 4KB units) */
const u16 data_0208df40[16][3] = {
    {0x0000, 0x0000, 0x00}, {0x6800, 0x0000, 0x00}, {0x6820, 0x0000, 0x00}, {0x6800, 0x0000, 0x00},
    {0x6840, 0x0000, 0x00}, {0x6800, 0x6840, 0x20}, {0x6820, 0x0000, 0x00}, {0x6800, 0x0000, 0x00},
    {0x6860, 0x0000, 0x00}, {0x6800, 0x6860, 0x20}, {0x6820, 0x6860, 0x20}, {0x6800, 0x6860, 0x40},
    {0x6840, 0x0000, 0x00}, {0x6800, 0x6840, 0x20}, {0x6820, 0x0000, 0x00}, {0x6800, 0x0000, 0x00},
};

void MI_CpuCopyU32(const void *src, void *dest, u32 size);
void func_0200f1fc(u32 dmaNo, const void *src, void *dest, u32 size);
void func_0200f318(u32 dmaNo, const void *src, void *dest, u32 size, void (*callback)(void *), void *arg);

s32 GX_ResetBankForTex(void);
s32 GX_ResetBankForTexPltt(void);
s32 GX_ResetBankForClearImage(void);
void GX_SetBankForTex(s32 tex);
void GX_SetBankForTexPltt(s32 texPltt);
void GX_SetBankForClearImage(s32 clearImage);

static inline void UnkGxCopy32(u32 dmaNo, const void *src, void *dest, u32 size) {
    if (dmaNo != -1 && size > 0x30) {
        func_0200f1fc(dmaNo, src, dest, size);
    } else {
        MI_CpuCopyU32(src, dest, size);
    }
}

static inline void UnkGxCopy32Async(u32 dmaNo, const void *src, void *dest, u32 size) {
    if (dmaNo != -1) {
        func_0200f318(dmaNo, src, dest, size, NULL, NULL);
    } else {
        MI_CpuCopyU32(src, dest, size);
    }
}

static inline void UnkGxWaitDma(u32 dmaNo) {
    if (dmaNo != -1) {
        func_0200f378(dmaNo);
    }
}

#pragma thumb on
void func_0200eb58(void) {
    s32 bank = GX_ResetBankForTex();
    data_020a4034.texBank       = bank;
    data_020a4034.texStartAddr  = data_0208df40[bank][0] << 12;
    data_020a4034.texStartAddr2 = data_0208df40[bank][1] << 12;
    data_020a4034.texSize1      = data_0208df40[bank][2] << 12;
}

void func_0200eb90(const void *src, u32 destSlotAddr, u32 size) {
    void *dest;

    if (data_020a4034.texStartAddr2 == 0) {
        dest = (void *)(data_020a4034.texStartAddr + destSlotAddr);
    } else if (destSlotAddr + size < data_020a4034.texSize1) {
        dest = (void *)(data_020a4034.texStartAddr + destSlotAddr);
    } else if (destSlotAddr >= data_020a4034.texSize1) {
        dest = (void *)(data_020a4034.texStartAddr2 + destSlotAddr - data_020a4034.texSize1);
    } else {
        void *dest2 = (void *)data_020a4034.texStartAddr2;
        u32 size1   = data_020a4034.texSize1 - destSlotAddr;
        UnkGxCopy32(GXi_DmaId, src, (void *)(data_020a4034.texStartAddr + destSlotAddr), size1);
        UnkGxCopy32Async(GXi_DmaId, (u8 *)src + size1, dest2, size - size1);
        return;
    }
    UnkGxCopy32Async(GXi_DmaId, src, dest, size);
}

void func_0200ec50(void) {
    UnkGxWaitDma(GXi_DmaId);
    GX_SetBankForTex(data_020a4034.texBank);
    data_020a4034.texSize1      = 0;
    data_020a4034.texStartAddr2 = 0;
    data_020a4034.texStartAddr  = 0;
    data_020a4034.texBank       = 0;
}

void func_0200ec80(void) {
    s32 bank = GX_ResetBankForTexPltt();
    data_020a4034.texPlttBank      = bank;
    data_020a4034.texPlttStartAddr = data_02099600[bank >> 4] << 12;
}

void func_0200eca0(const void *src, u32 destSlotAddr, u32 size) {
    UnkGxCopy32Async(GXi_DmaId, src, (void *)(data_020a4034.texPlttStartAddr + destSlotAddr), size);
}

void func_0200ece4(void) {
    UnkGxWaitDma(GXi_DmaId);
    GX_SetBankForTexPltt(data_020a4034.texPlttBank);
    data_020a4034.texPlttBank      = 0;
    data_020a4034.texPlttStartAddr = 0;
}

void func_0200ed10(void) {
    data_020a4034.clearImageBank = GX_ResetBankForClearImage();

    switch (data_020a4034.clearImageBank) {
    case 0x02:
    case 0x03:
        data_020a4034.clearImageAddr = 0x6800000;
        break;
    case 0x08:
    case 0x0c:
        data_020a4034.clearImageAddr = 0x6840000;
        break;
    case 0x01:
        data_020a4034.clearImageAddr = 0x67e0000;
        break;
    case 0x04:
        data_020a4034.clearImageAddr = 0x6820000;
        break;
    default:
        break;
    }
}

void func_0200ed70(const void *src, u32 size) {
    UnkGxCopy32Async(GXi_DmaId, src, (void *)data_020a4034.clearImageAddr, size);
}

void func_0200edb0(const void *src, u32 size) {
    UnkGxCopy32Async(GXi_DmaId, src, (void *)(data_020a4034.clearImageAddr + 0x20000), size);
}

void func_0200edf4(void) {
    UnkGxWaitDma(GXi_DmaId);
    GX_SetBankForClearImage(data_020a4034.clearImageBank);
    data_020a4034.clearImageBank = 0;
    data_020a4034.clearImageAddr = 0;
}

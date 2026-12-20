#include "gx_internal.h"

#pragma thumb on

/* data_020a4018 (0x1c bytes): extended palette load state */
typedef struct {
    /* 0x00 */ s32 subBgExtPltt;
    /* 0x04 */ u32 objExtPlttAddr;
    /* 0x08 */ s32 objExtPltt;
    /* 0x0c */ u32 bgExtPlttOffset;
    /* 0x10 */ u32 bgExtPlttAddr;
    /* 0x14 */ s32 bgExtPltt;
    /* 0x18 */ s32 subObjExtPltt;
} UnkGxExtPlttState;
UnkGxExtPlttState data_020a4018;

void MI_CpuCopyU16(const void *src, void *dest, u32 size);
void MI_CpuCopyU32(const void *src, void *dest, u32 size);
void func_0200f1fc(u32 dmaNo, const void *src, void *dest, u32 size);
void func_0200f24c(u32 dmaNo, const void *src, void *dest, u32 size);
void func_0200f318(u32 dmaNo, const void *src, void *dest, u32 size, void (*callback)(void *), void *arg);

s32 GX_ResetBankForBgExtPltt(void);
s32 GX_ResetBankForOBJExtPltt(void);
s32 GX_ResetBankForSubBgExtPltt(void);
s32 GX_ResetBankForSubObjExtPltt(void);
void GX_SetBankForBgExtPltt(s32 bgExtPltt);
void GX_SetBankForObjExtPltt(s32 objExtPltt);
void GX_SetBankForSubBgExtPltt(s32 subBgExtPltt);
void GX_SetBankForSubObjExtPltt(s32 subObjExtPltt);

void *func_0200d98c(void);
void *func_0200d9b8(void);
void *func_0200d9d4(void);
void *func_0200da00(void);
void *func_0200da1c(void);
void *func_0200daa0(void);
void *func_0200db04(void);
void *func_0200db88(void);
void *func_0200dbec(void);
void *func_0200dc14(void);
void *func_0200dc2c(void);
void *func_0200dc54(void);
void *func_0200dc6c(void);
void *func_0200dca8(void);
void *func_0200dcd4(void);
void *func_0200dd14(void);

/* Copy with DMA when a DMA channel is set and the size is large enough, else with the CPU */
static inline void UnkGxCopy16(u32 dmaNo, const void *src, void *dest, u32 size) {
    if (dmaNo != -1 && size > 0x1c) {
        func_0200f24c(dmaNo, src, dest, size);
    } else {
        MI_CpuCopyU16(src, dest, size);
    }
}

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

static inline void *UnkGetObjCharPtr(void) {
    return (void *)0x6400000;
}

static inline void *UnkGetSubObjCharPtr(void) {
    return (void *)0x6600000;
}

void GX_LoadBGPltt(const void *src, u32 offset, u32 size) {
    UnkGxCopy16(GXi_DmaId, src, (void *)(0x5000000 + offset), size);
}

void GXS_LoadBGPltt(const void *src, u32 offset, u32 size) {
    UnkGxCopy16(GXi_DmaId, src, (void *)(0x5000400 + offset), size);
}

void GX_LoadOBJPltt(const void *src, u32 offset, u32 size) {
    UnkGxCopy16(GXi_DmaId, src, (void *)(0x5000200 + offset), size);
}

void GXS_LoadOBJPltt(const void *src, u32 offset, u32 size) {
    UnkGxCopy16(GXi_DmaId, src, (void *)(0x5000600 + offset), size);
}

void GX_LoadOAM(const void *src, u32 offset, u32 size) {
    UnkGxCopy32(GXi_DmaId, src, (void *)(0x7000000 + offset), size);
}

void GXS_LoadOAM(const void *src, u32 offset, u32 size) {
    UnkGxCopy32(GXi_DmaId, src, (void *)(0x7000400 + offset), size);
}

/* OBJ character data */
void func_0200e4b8(const void *src, u32 offset, u32 size) {
    u8 *base = (u8 *)UnkGetObjCharPtr();
    UnkGxCopy32(GXi_DmaId, src, base + offset, size);
}

void func_0200e4f0(const void *src, u32 offset, u32 size) {
    u8 *base = (u8 *)UnkGetSubObjCharPtr();
    UnkGxCopy32(GXi_DmaId, src, base + offset, size);
}

/* BG screen data */
void func_0200e528(const void *src, u32 offset, u32 size) {
    void *dest = func_0200d98c();
    UnkGxCopy16(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e564(const void *src, u32 offset, u32 size) {
    void *dest = func_0200d9b8();
    UnkGxCopy16(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e5a0(const void *src, u32 offset, u32 size) {
    void *dest = func_0200d9d4();
    UnkGxCopy16(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e5dc(const void *src, u32 offset, u32 size) {
    void *dest = func_0200da00();
    UnkGxCopy16(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e618(const void *src, u32 offset, u32 size) {
    void *dest = func_0200da1c();
    UnkGxCopy16(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e654(const void *src, u32 offset, u32 size) {
    void *dest = func_0200daa0();
    UnkGxCopy16(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e690(const void *src, u32 offset, u32 size) {
    void *dest = func_0200db04();
    UnkGxCopy16(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e6cc(const void *src, u32 offset, u32 size) {
    void *dest = func_0200db88();
    UnkGxCopy16(GXi_DmaId, src, (u8 *)dest + offset, size);
}

/* BG character data */
void func_0200e708(const void *src, u32 offset, u32 size) {
    void *dest = func_0200dbec();
    UnkGxCopy32(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e744(const void *src, u32 offset, u32 size) {
    void *dest = func_0200dc14();
    UnkGxCopy32(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e780(const void *src, u32 offset, u32 size) {
    void *dest = func_0200dc2c();
    UnkGxCopy32(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e7bc(const void *src, u32 offset, u32 size) {
    void *dest = func_0200dc54();
    UnkGxCopy32(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e7f8(const void *src, u32 offset, u32 size) {
    void *dest = func_0200dc6c();
    UnkGxCopy32(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e834(const void *src, u32 offset, u32 size) {
    void *dest = func_0200dca8();
    UnkGxCopy32(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e870(const void *src, u32 offset, u32 size) {
    void *dest = func_0200dcd4();
    UnkGxCopy32(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void func_0200e8ac(const void *src, u32 offset, u32 size) {
    void *dest = func_0200dd14();
    UnkGxCopy32(GXi_DmaId, src, (u8 *)dest + offset, size);
}

void GX_BeginLoadBGExtPltt(void) {
    data_020a4018.bgExtPltt = GX_ResetBankForBgExtPltt();

    switch (data_020a4018.bgExtPltt) {
    case 0x00:
        break;
    case 0x10:
        data_020a4018.bgExtPlttAddr   = 0x6880000;
        data_020a4018.bgExtPlttOffset = 0;
        break;
    case 0x40:
        data_020a4018.bgExtPlttAddr   = 0x6894000;
        data_020a4018.bgExtPlttOffset = 0x4000;
        break;
    case 0x20:
    case 0x60:
        data_020a4018.bgExtPlttAddr   = 0x6890000;
        data_020a4018.bgExtPlttOffset = 0;
        break;
    default:
        break;
    }
}

void GX_LoadBGExtPltt(const void *src, u32 destSlotAddr, u32 size) {
    UnkGxCopy32Async(GXi_DmaId, src,
                     (void *)(data_020a4018.bgExtPlttAddr + destSlotAddr - data_020a4018.bgExtPlttOffset), size);
}

void GX_EndLoadBGExtPltt(void) {
    if (GXi_DmaId != -1) {
        func_0200f378(GXi_DmaId);
    }
    GX_SetBankForBgExtPltt(data_020a4018.bgExtPltt);
    data_020a4018.bgExtPltt       = 0;
    data_020a4018.bgExtPlttAddr   = 0;
    data_020a4018.bgExtPlttOffset = 0;
}

void GX_BeginLoadOBJExtPltt(void) {
    data_020a4018.objExtPltt = GX_ResetBankForOBJExtPltt();

    switch (data_020a4018.objExtPltt) {
    case 0x00:
        break;
    case 0x20:
        data_020a4018.objExtPlttAddr = 0x6890000;
        break;
    case 0x40:
        data_020a4018.objExtPlttAddr = 0x6894000;
        break;
    }
}

void GX_LoadOBJExtPltt(const void *src, u32 destSlotAddr, u32 size) {
    UnkGxCopy32Async(GXi_DmaId, src, (void *)(data_020a4018.objExtPlttAddr + destSlotAddr), size);
}

void GX_EndLoadOBJExtPltt(void) {
    if (GXi_DmaId != -1) {
        func_0200f378(GXi_DmaId);
    }
    GX_SetBankForObjExtPltt(data_020a4018.objExtPltt);
    data_020a4018.objExtPltt     = 0;
    data_020a4018.objExtPlttAddr = 0;
}

void GXS_BeginLoadBGExtPltt(void) {
    data_020a4018.subBgExtPltt = GX_ResetBankForSubBgExtPltt();
}

void GXS_LoadBGExtPltt(const void *src, u32 destSlotAddr, u32 size) {
    UnkGxCopy32Async(GXi_DmaId, src, (void *)(0x6898000 + destSlotAddr), size);
}

void GXS_EndLoadBGExtPltt(void) {
    if (GXi_DmaId != -1) {
        func_0200f378(GXi_DmaId);
    }
    GX_SetBankForSubBgExtPltt(data_020a4018.subBgExtPltt);
    data_020a4018.subBgExtPltt = 0;
}

void GXS_BeginLoadOBJExtPltt(void) {
    data_020a4018.subObjExtPltt = GX_ResetBankForSubObjExtPltt();
}

void GXS_LoadOBJExtPltt(const void *src, u32 destSlotAddr, u32 size) {
    UnkGxCopy32Async(GXi_DmaId, src, (void *)(0x68a0000 + destSlotAddr), size);
}

void GXS_EndLoadOBJExtPltt(void) {
    if (GXi_DmaId != -1) {
        func_0200f378(GXi_DmaId);
    }
    GX_SetBankForSubObjExtPltt(data_020a4018.subObjExtPltt);
    data_020a4018.subObjExtPltt = 0;
}

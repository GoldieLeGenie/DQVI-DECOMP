#include "gx_internal.h"

static u16 sIsDispOn = TRUE;
u32 GXi_DmaId = 3;

u16 GXi_VRamLockId; /* GX lock id */
static u16 sDispMode; /* saved display mode */

#pragma thumb on

void GX_Init(void) {
    REG_POWER_CNT |= 0x8000;
    REG_POWER_CNT = (REG_POWER_CNT & ~0x20e) | 0x20e;
    REG_POWER_CNT |= 1;
    func_0200cecc();

    while (GXi_VRamLockId == 0) {
        s32 lockId = OS_GetLockID();
        if (lockId == -3) {
            OS_Terminate();
        }
        GXi_VRamLockId = lockId;
    }

    REG_DISPSTAT = 0;
    REG_DISPCNT  = 0;

    if (GXi_DmaId != -1) {
        func_0200f19c(GXi_DmaId, (void *)&REG_BG0CNT, 0, 0x60);
        REG_MASTER_BRIGHT = 0;
        func_0200f19c(GXi_DmaId, (void *)&REG_DISPCNT_SUB, 0, 0x70);
    } else {
        func_0200f74c(0, (void *)&REG_BG0CNT, 0x60);
        REG_MASTER_BRIGHT = 0;
        func_0200f74c(0, (void *)&REG_DISPCNT_SUB, 0x70);
    }

    REG_BG2PA     = 0x100;
    REG_BG2PD     = 0x100;
    REG_BG3PA     = 0x100;
    REG_BG3PD     = 0x100;
    REG_BG2PA_SUB = 0x100;
    REG_BG2PD_SUB = 0x100;
    REG_BG3PA_SUB = 0x100;
    REG_BG3PD_SUB = 0x100;
}

s32 GX_VBlankIntr(BOOL enable) {
    s32 prev = REG_DISPSTAT & 8;
    if (enable) {
        REG_DISPSTAT |= 8;
    } else {
        REG_DISPSTAT &= ~8;
    }
    return prev;
}

void GX_DispOff(void) {
    u32 cnt = REG_DISPCNT;
    sIsDispOn = FALSE;
    sDispMode = (cnt & 0x30000) >> 16;
    REG_DISPCNT = cnt & ~0x30000;
}

void GX_DispOn(void) {
    sIsDispOn = TRUE;
    if (sDispMode != 0) {
        REG_DISPCNT = (REG_DISPCNT & ~0x30000) | (sDispMode << 16);
    } else {
        REG_DISPCNT |= 0x10000;
    }
}

void GX_SetGraphicsMode(u32 dispMode, u32 bgMode, u32 bg0_2d3d) {
    u32 cnt = REG_DISPCNT;

    sDispMode = dispMode;
    if (!sIsDispOn) {
        dispMode = 0;
    }
    REG_DISPCNT = (cnt & ~0xf000f) | (dispMode << 16) | bgMode | (bg0_2d3d << 3);
    if (sDispMode == 0) {
        sIsDispOn = FALSE;
    }
}

void GXS_SetGraphicsMode(u32 bgMode) {
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~7) | bgMode;
}

void GXx_SetMasterBrightness_(vu16 *reg, s32 brightness) {
    if (brightness == 0) {
        *reg = 0;
    } else if (brightness > 0) {
        *reg = brightness | 0x4000;
    } else {
        *reg = -brightness | 0x8000;
    }
}

u32 GX_SetDefaultDMA(u32 dmaNo) {
    u32 prev = GXi_DmaId;
    u32 e;
    if (prev != -1) {
        func_0200f378(prev);
    }
    e = OS_DisableIRQ();
    GXi_DmaId = dmaNo;
    OS_RestoreIRQ(e);
    return prev;
}

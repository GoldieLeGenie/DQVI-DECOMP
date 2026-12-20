#include "gx_internal.h"

UnkGxVramState data_020a3ffc;

void func_020920e4(u16 bank, u16 lockId);

/* Initialize the VRAM bank allocation state and the VRAM control registers */
#pragma thumb on
void func_0200cecc(void) {
    data_020a3ffc.lcdc          = 0;
    data_020a3ffc.bg            = 0;
    data_020a3ffc.obj           = 0;
    data_020a3ffc.arm7          = 0;
    data_020a3ffc.tex           = 0;
    data_020a3ffc.texPltt       = 0;
    data_020a3ffc.clearImage    = 0;
    data_020a3ffc.bgExtPltt     = 0;
    data_020a3ffc.objExtPltt    = 0;
    data_020a3ffc.subBg         = 0;
    data_020a3ffc.subObj        = 0;
    data_020a3ffc.subBgExtPltt  = 0;
    data_020a3ffc.subObjExtPltt = 0;

    REG_VRAM_CNT_ABCD = 0;
    REG_VRAM_CNT_E    = 0;
    REG_VRAM_CNT_F    = 0;
    REG_VRAM_CNT_G    = 0;
    REG_VRAM_CNT_HI   = 0;
}

void SetLCDC(u32 lcdc) {
    if (lcdc & 0x001) REG_VRAM_CNT_A = 0x80;
    if (lcdc & 0x002) REG_VRAM_CNT_B = 0x80;
    if (lcdc & 0x004) REG_VRAM_CNT_C = 0x80;
    if (lcdc & 0x008) REG_VRAM_CNT_D = 0x80;
    if (lcdc & 0x010) REG_VRAM_CNT_E = 0x80;
    if (lcdc & 0x020) REG_VRAM_CNT_F = 0x80;
    if (lcdc & 0x040) REG_VRAM_CNT_G = 0x80;
    if (lcdc & 0x080) REG_VRAM_CNT_H = 0x80;
    if (lcdc & 0x100) REG_VRAM_CNT_I = 0x80;
}

void GX_SetBankForBg(s32 bg) {
    data_020a3ffc.lcdc = ~bg & (data_020a3ffc.lcdc | data_020a3ffc.bg);
    data_020a3ffc.bg   = bg;

    switch (bg) {
    case 0x08:
        REG_VRAM_CNT_D = 0x81;
        break;
    case 0x0c:
        REG_VRAM_CNT_D = 0x89;
    case 0x04:
        REG_VRAM_CNT_C = 0x81;
        break;
    case 0x0e:
        REG_VRAM_CNT_D = 0x91;
    case 0x06:
        REG_VRAM_CNT_C = 0x89;
    case 0x02:
        REG_VRAM_CNT_B = 0x81;
        break;
    case 0x0f:
        REG_VRAM_CNT_D = 0x99;
    case 0x07:
        REG_VRAM_CNT_C = 0x91;
    case 0x03:
        REG_VRAM_CNT_B = 0x89;
    case 0x01:
        REG_VRAM_CNT_A = 0x81;
        break;
    case 0x0b:
        REG_VRAM_CNT_A = 0x81;
        REG_VRAM_CNT_B = 0x89;
        REG_VRAM_CNT_D = 0x91;
        break;
    case 0x0d:
        REG_VRAM_CNT_D = 0x91;
    case 0x05:
        REG_VRAM_CNT_A = 0x81;
        REG_VRAM_CNT_C = 0x89;
        break;
    case 0x09:
        REG_VRAM_CNT_A = 0x81;
        REG_VRAM_CNT_D = 0x89;
        break;
    case 0x0a:
        REG_VRAM_CNT_B = 0x81;
        REG_VRAM_CNT_D = 0x89;
        break;
    case 0x70:
        REG_VRAM_CNT_G = 0x99;
    case 0x30:
        REG_VRAM_CNT_F = 0x91;
    case 0x10:
        REG_VRAM_CNT_E = 0x81;
        break;
    case 0x50:
        REG_VRAM_CNT_G = 0x91;
        REG_VRAM_CNT_E = 0x81;
        break;
    case 0x60:
        REG_VRAM_CNT_G = 0x89;
    case 0x20:
        REG_VRAM_CNT_F = 0x81;
        break;
    case 0x40:
        REG_VRAM_CNT_G = 0x81;
        break;
    default:
        break;
    }
    SetLCDC(data_020a3ffc.lcdc);
}

/* Like GX_SetBankForBg, but with the E/F/G banks and the A-D banks given separately */
void func_0200d0f8(s32 efg, s32 abcd) {
    s32 bg = efg | abcd;
    data_020a3ffc.lcdc = ~bg & (data_020a3ffc.lcdc | data_020a3ffc.bg);
    data_020a3ffc.bg   = bg;

    switch (efg) {
    case 0x70:
        REG_VRAM_CNT_G = 0x99;
    case 0x30:
        REG_VRAM_CNT_F = 0x91;
    case 0x10:
        REG_VRAM_CNT_E = 0x81;
        break;
    case 0x50:
        REG_VRAM_CNT_G = 0x91;
        REG_VRAM_CNT_E = 0x81;
        break;
    case 0x60:
        REG_VRAM_CNT_G = 0x89;
    case 0x20:
        REG_VRAM_CNT_F = 0x81;
        break;
    case 0x40:
        REG_VRAM_CNT_G = 0x81;
        break;
    default:
        break;
    }

    switch (abcd) {
    case 0x08:
        REG_VRAM_CNT_D = 0x89;
        break;
    case 0x0c:
        REG_VRAM_CNT_D = 0x91;
    case 0x04:
        REG_VRAM_CNT_C = 0x89;
        break;
    case 0x0e:
        REG_VRAM_CNT_D = 0x99;
    case 0x06:
        REG_VRAM_CNT_C = 0x91;
    case 0x02:
        REG_VRAM_CNT_B = 0x89;
        break;
    case 0x07:
        REG_VRAM_CNT_C = 0x99;
    case 0x03:
        REG_VRAM_CNT_B = 0x91;
    case 0x01:
        REG_VRAM_CNT_A = 0x89;
        break;
    case 0x0b:
        REG_VRAM_CNT_A = 0x89;
        REG_VRAM_CNT_B = 0x91;
        REG_VRAM_CNT_D = 0x99;
        break;
    case 0x0d:
        REG_VRAM_CNT_D = 0x99;
    case 0x05:
        REG_VRAM_CNT_A = 0x89;
        REG_VRAM_CNT_C = 0x91;
        break;
    case 0x09:
        REG_VRAM_CNT_A = 0x89;
        REG_VRAM_CNT_D = 0x91;
        break;
    case 0x0a:
        REG_VRAM_CNT_B = 0x89;
        REG_VRAM_CNT_D = 0x91;
        break;
    default:
        break;
    }
    SetLCDC(data_020a3ffc.lcdc);
}

void func_0200d23c(s32 efg, s32 abcd) {
    func_0200d0f8(efg, abcd);
}

void GX_SetBankForObj(s32 obj) {
    data_020a3ffc.lcdc = ~obj & (data_020a3ffc.lcdc | data_020a3ffc.obj);
    data_020a3ffc.obj  = obj;

    switch (obj) {
    case 0x03:
        REG_VRAM_CNT_B = 0x8a;
    case 0x01:
        REG_VRAM_CNT_A = 0x82;
    case 0x00:
        break;
    case 0x02:
        REG_VRAM_CNT_B = 0x82;
        break;
    case 0x70:
        REG_VRAM_CNT_G = 0x9a;
    case 0x30:
        REG_VRAM_CNT_F = 0x92;
    case 0x10:
        REG_VRAM_CNT_E = 0x82;
        break;
    case 0x50:
        REG_VRAM_CNT_G = 0x92;
        REG_VRAM_CNT_E = 0x82;
        break;
    case 0x60:
        REG_VRAM_CNT_G = 0x8a;
    case 0x20:
        REG_VRAM_CNT_F = 0x82;
        break;
    case 0x40:
        REG_VRAM_CNT_G = 0x82;
        break;
    default:
        break;
    }
    SetLCDC(data_020a3ffc.lcdc);
}

void GX_SetBankForBgExtPltt(s32 bgExtPltt) {
    data_020a3ffc.lcdc      = ~bgExtPltt & (data_020a3ffc.lcdc | data_020a3ffc.bgExtPltt);
    data_020a3ffc.bgExtPltt = bgExtPltt;

    switch (bgExtPltt) {
    case 0x10:
        REG_DISPCNT |= 0x40000000;
        REG_VRAM_CNT_E = 0x84;
        break;
    case 0x40:
        REG_DISPCNT |= 0x40000000;
        REG_VRAM_CNT_G = 0x8c;
        break;
    case 0x60:
        REG_VRAM_CNT_G = 0x8c;
    case 0x20:
        REG_VRAM_CNT_F = 0x84;
        REG_DISPCNT |= 0x40000000;
        break;
    case 0x00:
        REG_DISPCNT &= ~0x40000000;
        break;
    default:
        break;
    }
    SetLCDC(data_020a3ffc.lcdc);
}

void GX_SetBankForObjExtPltt(s32 objExtPltt) {
    data_020a3ffc.lcdc       = ~objExtPltt & (data_020a3ffc.lcdc | data_020a3ffc.objExtPltt);
    data_020a3ffc.objExtPltt = objExtPltt;

    switch (objExtPltt) {
    case 0x20:
        REG_DISPCNT |= 0x80000000;
        REG_VRAM_CNT_F = 0x85;
        break;
    case 0x40:
        REG_DISPCNT |= 0x80000000;
        REG_VRAM_CNT_G = 0x85;
        break;
    case 0x00:
        REG_DISPCNT &= ~0x80000000;
        break;
    default:
        break;
    }
    SetLCDC(data_020a3ffc.lcdc);
}

void GX_SetBankForTex(s32 tex) {
    data_020a3ffc.lcdc = ~tex & (data_020a3ffc.lcdc | data_020a3ffc.tex);
    data_020a3ffc.tex  = tex;

    if (tex == 0) {
        REG_DISP3DCNT &= (u16)~(1 | 0x1000 | 0x2000);
    } else {
        REG_DISP3DCNT = (u16)((REG_DISP3DCNT & ~(0x1000 | 0x2000)) | 1);

        switch (tex) {
        case 0x05:
            REG_VRAM_CNT_A = 0x83;
            REG_VRAM_CNT_C = 0x8b;
            break;
        case 0x09:
            REG_VRAM_CNT_A = 0x83;
            REG_VRAM_CNT_D = 0x8b;
            break;
        case 0x0a:
            REG_VRAM_CNT_B = 0x83;
            REG_VRAM_CNT_D = 0x8b;
            break;
        case 0x0b:
            REG_VRAM_CNT_A = 0x83;
            REG_VRAM_CNT_B = 0x8b;
            REG_VRAM_CNT_D = 0x93;
            break;
        case 0x0d:
            REG_VRAM_CNT_A = 0x83;
            REG_VRAM_CNT_C = 0x8b;
            REG_VRAM_CNT_D = 0x93;
            break;
        case 0x08:
            REG_VRAM_CNT_D = 0x83;
            break;
        case 0x0c:
            REG_VRAM_CNT_D = 0x8b;
        case 0x04:
            REG_VRAM_CNT_C = 0x83;
            break;
        case 0x0e:
            REG_VRAM_CNT_D = 0x93;
        case 0x06:
            REG_VRAM_CNT_C = 0x8b;
        case 0x02:
            REG_VRAM_CNT_B = 0x83;
            break;
        case 0x0f:
            REG_VRAM_CNT_D = 0x9b;
        case 0x07:
            REG_VRAM_CNT_C = 0x93;
        case 0x03:
            REG_VRAM_CNT_B = 0x8b;
        case 0x01:
            REG_VRAM_CNT_A = 0x83;
            break;
        default:
            break;
        }
    }
    SetLCDC(data_020a3ffc.lcdc);
}

void GX_SetBankForTexPltt(s32 texPltt) {
    data_020a3ffc.lcdc    = ~texPltt & (data_020a3ffc.lcdc | data_020a3ffc.texPltt);
    data_020a3ffc.texPltt = texPltt;

    switch (texPltt) {
    case 0x60:
        REG_VRAM_CNT_G = 0x8b;
    case 0x20:
        REG_VRAM_CNT_F = 0x83;
        break;
    case 0x40:
        REG_VRAM_CNT_G = 0x83;
        break;
    case 0x70:
        REG_VRAM_CNT_G = 0x9b;
    case 0x30:
        REG_VRAM_CNT_F = 0x93;
    case 0x10:
        REG_VRAM_CNT_E = 0x83;
        break;
    case 0x00:
    default:
        break;
    }
    SetLCDC(data_020a3ffc.lcdc);
}

void GX_SetBankForClearImage(s32 clearImage) {
    data_020a3ffc.lcdc       = ~clearImage & (data_020a3ffc.lcdc | data_020a3ffc.clearImage);
    data_020a3ffc.clearImage = clearImage;

    switch (clearImage) {
    case 0x03:
        REG_VRAM_CNT_A = 0x93;
    case 0x02:
        REG_VRAM_CNT_B = 0x9b;
        REG_DISP3DCNT |= 0x4000;
        break;
    case 0x0c:
        REG_VRAM_CNT_C = 0x93;
    case 0x08:
        REG_VRAM_CNT_D = 0x9b;
        REG_DISP3DCNT |= 0x4000;
        break;
    case 0x00:
        REG_DISP3DCNT &= ~0x4000;
        break;
    case 0x01:
        REG_VRAM_CNT_A = 0x9b;
        REG_DISP3DCNT |= 0x4000;
        break;
    case 0x04:
        REG_VRAM_CNT_C = 0x9b;
        REG_DISP3DCNT |= 0x4000;
        break;
    default:
        break;
    }
    SetLCDC(data_020a3ffc.lcdc);
}

void GX_SetBankForLcdc(s32 lcdc) {
    data_020a3ffc.lcdc |= lcdc;
    SetLCDC(lcdc);
}

void GX_SetBankForSubBg(s32 subBg) {
    data_020a3ffc.lcdc  = ~subBg & (data_020a3ffc.lcdc | data_020a3ffc.subBg);
    data_020a3ffc.subBg = subBg;

    switch (subBg) {
    case 0x004:
        REG_VRAM_CNT_C = 0x84;
        break;
    case 0x180:
        REG_VRAM_CNT_I = 0x81;
    case 0x080:
        REG_VRAM_CNT_H = 0x81;
        break;
    case 0x000:
    default:
        break;
    }
    SetLCDC(data_020a3ffc.lcdc);
}

void GX_SetBankForSubObj(s32 subObj) {
    data_020a3ffc.lcdc   = ~subObj & (data_020a3ffc.lcdc | data_020a3ffc.subObj);
    data_020a3ffc.subObj = subObj;

    switch (subObj) {
    case 0x008:
        REG_VRAM_CNT_D = 0x84;
        break;
    case 0x100:
        REG_VRAM_CNT_I = 0x82;
        break;
    case 0x000:
    default:
        break;
    }
    SetLCDC(data_020a3ffc.lcdc);
}

void GX_SetBankForSubBgExtPltt(s32 subBgExtPltt) {
    data_020a3ffc.lcdc         = ~subBgExtPltt & (data_020a3ffc.lcdc | data_020a3ffc.subBgExtPltt);
    data_020a3ffc.subBgExtPltt = subBgExtPltt;

    switch (subBgExtPltt) {
    case 0x080:
        REG_DISPCNT_SUB |= 0x40000000;
        REG_VRAM_CNT_H = 0x82;
        break;
    case 0x000:
        REG_DISPCNT_SUB &= ~0x40000000;
        break;
    }
    SetLCDC(data_020a3ffc.lcdc);
}

void GX_SetBankForSubObjExtPltt(s32 subObjExtPltt) {
    data_020a3ffc.lcdc          = ~subObjExtPltt & (data_020a3ffc.lcdc | data_020a3ffc.subObjExtPltt);
    data_020a3ffc.subObjExtPltt = subObjExtPltt;

    switch (subObjExtPltt) {
    case 0x100:
        REG_DISPCNT_SUB |= 0x80000000;
        REG_VRAM_CNT_I = 0x83;
        break;
    case 0x000:
        REG_DISPCNT_SUB &= ~0x80000000;
        break;
    }
    SetLCDC(data_020a3ffc.lcdc);
}

s32 ResetBank(u16 *bank) {
    s32 vram = *bank;
    *bank = 0;
    data_020a3ffc.lcdc |= vram;
    SetLCDC(vram);
    return vram;
}

s32 GX_ResetBankForBg(void) {
    return ResetBank(&data_020a3ffc.bg);
}

s32 GX_ResetBankForObj(void) {
    return ResetBank(&data_020a3ffc.obj);
}

s32 GX_ResetBankForBgExtPltt(void) {
    REG_DISPCNT &= ~0x40000000;
    return ResetBank(&data_020a3ffc.bgExtPltt);
}

s32 GX_ResetBankForOBJExtPltt(void) {
    REG_DISPCNT &= ~0x80000000;
    return ResetBank(&data_020a3ffc.objExtPltt);
}

s32 GX_ResetBankForTex(void) {
    return ResetBank(&data_020a3ffc.tex);
}

s32 GX_ResetBankForTexPltt(void) {
    return ResetBank(&data_020a3ffc.texPltt);
}

s32 GX_ResetBankForClearImage(void) {
    return ResetBank(&data_020a3ffc.clearImage);
}

s32 GX_ResetBankForSubBg(void) {
    return ResetBank(&data_020a3ffc.subBg);
}

s32 GX_ResetBankForSubObj(void) {
    return ResetBank(&data_020a3ffc.subObj);
}

s32 GX_ResetBankForSubBgExtPltt(void) {
    REG_DISPCNT_SUB &= ~0x40000000;
    return ResetBank(&data_020a3ffc.subBgExtPltt);
}

s32 GX_ResetBankForSubObjExtPltt(void) {
    REG_DISPCNT_SUB &= ~0x80000000;
    return ResetBank(&data_020a3ffc.subObjExtPltt);
}

s32 DisableBank(u16 *bank) {
    s32 vram = *bank;
    *bank = 0;

    if (vram & 0x001) REG_VRAM_CNT_A = 0;
    if (vram & 0x002) REG_VRAM_CNT_B = 0;
    if (vram & 0x004) REG_VRAM_CNT_C = 0;
    if (vram & 0x008) REG_VRAM_CNT_D = 0;
    if (vram & 0x010) REG_VRAM_CNT_E = 0;
    if (vram & 0x020) REG_VRAM_CNT_F = 0;
    if (vram & 0x040) REG_VRAM_CNT_G = 0;
    if (vram & 0x080) REG_VRAM_CNT_H = 0;
    if (vram & 0x100) REG_VRAM_CNT_I = 0;
    func_020920e4((u16)vram, GXi_VRamLockId);
    return vram;
}

s32 GX_DisableBankForLcdc(void) {
    return DisableBank(&data_020a3ffc.lcdc);
}

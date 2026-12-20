#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/SystemText.hpp"
#include "nitro/gx.hpp"
#include "nitro/g2.hpp"

#define REG32(addr) (*(volatile unsigned int*)(addr))

dss::DisplayPluginStop dss::g_DISPLAYPLUGIN_STOP;
dss::DisplayPluginTextonly dss::g_DISPLAYPLUGIN_TEXTONLY;
dss::DisplayPluginDouble3d dss::g_DISPLAYPLUGIN_DOUBLE3D;
dss::DisplayPluginSingle3d dss::g_DISPLAYPLUGIN_SINGLE3D;
dss::DisplayPluginCapture dss::g_DISPLAYPLUGIN_CAPTURE;

// plugins by type_ (unreferenced, stripped by the linker; it sets the order of the plugins in .bss)
static dss::DisplayPlugin* const s_pluginTable[] = {
    &dss::g_DISPLAYPLUGIN_STOP, &dss::g_DISPLAYPLUGIN_CAPTURE, &dss::g_DISPLAYPLUGIN_SINGLE3D, &dss::g_DISPLAYPLUGIN_DOUBLE3D,
    &dss::g_DISPLAYPLUGIN_TEXTONLY,
};

// G2_SetOBJAttr of the NitroSDK (normal OBJ, the mosaic flag included)
static inline void setOBJAttr(GXOamAttr* oam, int x, int y, int priority, int mode, int mosaic, int effect, unsigned int shape,
                              int color, int charName, int cParam, int rsParam)
{
    *(unsigned int*)oam = (unsigned int)((y & 0xff) | (mode << 10) | (mosaic << 12) | effect | (color << 13) | shape | ((x & 0x1ff) << 16));
    ((unsigned short*)oam)[2] = (unsigned short)(charName | (priority << 10) | (cParam << 12));
}

THUMB void dss::DisplayPlugin::drawCaptureObjs(int chr, int mosaic)
{
    OamBuffer* oam = getOamBuffer(1);
    REG32(0x04001000) = (REG32(0x04001000) & ~0x60) | 0x20;
    for (int y = 0; y < 192; y += 64) {
        for (int x = 0; x < 256; x += 64) {
            setOBJAttr(oam->allocEntry(), x, y, 3, 3, mosaic, 0, 3u << 30, 0, chr + (y / 8) * 32 + x / 8, 15, 0);
        }
    }
}

THUMB void dss::DisplayPlugin::setupDisplayText(int textType, int screen1, int screen2, int bg0, int bg1, int iconEnabled, int palette)
{
    g_SystemText.loadChars(textType, screen1, screen2);
    if (palette) {
        g_SystemText.loadPalettes(textType, screen1, screen2);
    }
    setDisplayTextBgs(textType, screen1, screen2, bg0, bg1, iconEnabled);
    displayTextCounter_ = 2;
    *(volatile unsigned short*)0x04000008 &= ~0x40;
    *(volatile unsigned short*)0x04001008 &= ~0x40;
    *(volatile unsigned short*)0x0400000c &= ~0x40;
    *(volatile unsigned short*)0x0400100c &= ~0x40;
}

THUMB void dss::DisplayPlugin::updateDisplayText()
{
    if (displayTextCounter_ > 0) {
        displayTextCounter_--;
    }
}

THUMB void dss::DisplayPlugin::setDisplayText(int counter)
{
    displayTextCounter_ = counter;
}

THUMB void dss::DisplayPluginCapture::initialize()
{
    type_ = 1;
    setupDisplayText(2, 1, 5, 0, 4, 1, 0);
    displayTextCounter_ = 0;
    blur_ = 0;
    eva_ = 0;
    evb_ = 0;
}

THUMB void dss::DisplayPluginCapture::finalize()
{
    blur_ = 0;
    eva_ = 0;
    evb_ = 0;
    *(volatile unsigned short*)0x04000008 &= ~0x40;
}

THUMB void dss::DisplayPluginCapture::update(int frame)
{
    int plane = frame < 2 ? 0x1c : 0x1f;
    GX_SetDispSelect(0);
    GX_ResetBankForBg();
    GX_ResetBankForObj();
    GX_ResetBankForSubBg();
    GX_ResetBankForSubObj();
    func_0200d23c(0x10, 4);
    GX_SetBankForObj((GXVRam)0x20);
    GX_SetBankForSubBg((GXVRam)0x80);
    GX_SetBankForSubObj((GXVRam)8);
    GX_SetGraphicsMode((GXDisplayMode)1, (GXBGMode)5, (GX2D3D)0);
    if (displayTextCounter_ != 0) {
        GX_SetVisiblePlane(4);
    } else {
        GX_SetVisiblePlane(plane & 0x1f);
    }
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    GX_SetOBJVRamModeBmp(0x20);
    G2_SetBG0Control(0, 0, 0x1f, 2, 0);
    G2_SetBG1Control(0, 0, 0x1e, 2, 0);
    G2_SetBG2ControlDCBmp(1, 0, 8);
    G2_SetBG3Control256x16Pltt(1, 0, 0xf, 0);
    GXS_SetGraphicsMode(4);
    if (displayTextCounter_ != 0) {
        GXS_SetVisiblePlane(0x10);
    } else {
        GXS_SetVisiblePlane(plane & 0x13);
    }
    drawCaptureObjs(0, blur_);
    G2S_SetBG0Control(0, 0, 0xf, 0, 0);
    G2S_SetBG1Control(0, 0, 0xe, 0, 0);
    G2_SetBG0Priority(2);
    G2_SetBG1Priority(0);
    G2_SetBG2Priority(3);
    G2_SetBG3Priority(1);
    G2S_SetBG0Priority(1);
    G2S_SetBG1Priority(0);
    G2S_SetBG2Priority(0);
    G2S_SetBG3Priority(3);
    setDisplayBlendMode(3);
    GX_SetVisibleWnd(7);
    G2_SetWndOBJInsidePlane(0x1e, 1);
    G2_SetWndOutsidePlane(0x1f, 1);
    int x;
    int y;
    getCaptureOffset(&x, &y);
    MtxFx22 mtx;
    MTX_Identity22_(&mtx);
    func_0200dd44((volatile void*)0x04000030, &mtx, 128, 96, x, y);
    if (blur_) {
        *(volatile unsigned short*)0x0400000c |= 0x40;
    } else {
        *(volatile unsigned short*)0x0400000c &= ~0x40;
    }
    *(volatile unsigned char*)0x0400004c = eva_ | (evb_ << 4);
    *(volatile unsigned char*)0x0400104d = eva_ | (evb_ << 4);
}

THUMB void dss::DisplayPluginDouble3d::initialize()
{
    type_ = 3;
    setupDisplayText(3, 1, 5, 2, 6, 0, 1);
    blur_ = 0;
    eva_ = 0x10;
    evb_ = 0;
}

THUMB void dss::DisplayPluginDouble3d::finalize()
{
}

#pragma push
#pragma opt_propagation off
THUMB void dss::DisplayPluginDouble3d::update(int frame)
{
    int main = (frame & 1) == 0 ? 1 : 0;
    if (main) {
        GX_SetDispSelect(1);
    } else {
        GX_SetDispSelect(0);
    }
    GX_ResetBankForBg();
    GX_ResetBankForObj();
    GX_ResetBankForSubBg();
    GX_ResetBankForSubObj();
    GX_SetBankForBg((GXVRam)0x10);
    GX_SetBankForObj((GXVRam)0x20);
    if (main) {
        GX_SetBankForSubBg((GXVRam)4);
    } else {
        GX_SetBankForSubBg((GXVRam)0);
    }
    if (main) {
        GX_SetBankForSubObj((GXVRam)0);
    } else {
        GX_SetBankForSubObj((GXVRam)8);
    }
    if (main) {
        GX_SetBankForLcdc((GXVRam)8);
    } else {
        GX_SetBankForLcdc((GXVRam)4);
    }
    GXCaptureSrcB srcB;
    u32 dest;
    if (main) {
        srcB = 0;
        dest = 3;
        GX_SetCapture(3, 2, 0, srcB, dest, eva_, evb_);
    } else {
        srcB = 0;
        dest = 2;
        GX_SetCapture(3, 2, 0, srcB, dest, eva_, evb_);
    }
    if (main) {
        GX_SetGraphicsMode((GXDisplayMode)0xe, (GXBGMode)0, (GX2D3D)1);
    } else {
        GX_SetGraphicsMode((GXDisplayMode)0xa, (GXBGMode)0, (GX2D3D)1);
    }
    if (displayTextCounter_ != 0) {
        GX_SetVisiblePlane(1);
    } else {
        GX_SetVisiblePlane(0x17);
    }
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    GX_SetOBJVRamModeBmp(0x20);
    if (main) {
        G2_SetBG1Control(0, 0, 0xe, 0, 0);
        G2_SetBG2ControlText(0, 0, 0xf, 0);
    } else {
        G2_SetBG1Control(0, 0, 0x1e, 2, 0);
        G2_SetBG2ControlText(0, 0, 0x1f, 2);
    }
    if (main) {
        GXS_SetGraphicsMode(3);
        GXS_SetVisiblePlane(8);
        G2S_SetBG3ControlDCBmp(1, 0, 0);
    } else {
        GXS_SetGraphicsMode(3);
        GXS_SetVisiblePlane(0x10);
        drawCaptureObjs(0, 0);
    }
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(0);
    G2_SetBG2Priority(1);
    G2_SetBG3Priority(0);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(0);
    G2S_SetBG2Priority(1);
    G2S_SetBG3Priority(3);
    GX_SetVisibleWnd(7);
    G2_SetWndOBJInsidePlane(0x1b, 1);
    G2_SetWndOutsidePlane(0x1f, 1);
    setDisplayBlendMode(2);
}

#pragma pop

THUMB void dss::DisplayPluginDouble3d::ReqBlurMode(int blur)
{
    blur_ = blur;
}

THUMB void dss::DisplayPluginDouble3d::SetBlur(int eva, int evb)
{
    eva_ = eva;
    evb_ = evb;
}

THUMB void dss::DisplayPluginSingle3d::initialize()
{
    type_ = 2;
    setupDisplayText(2, 1, 5, 2, 6, 1, 1);
}

THUMB void dss::DisplayPluginSingle3d::finalize()
{
}

THUMB void dss::DisplayPluginSingle3d::update(int frame)
{
    GX_SetDispSelect(0);
    GX_ResetBankForBg();
    GX_ResetBankForObj();
    GX_ResetBankForSubBg();
    GX_ResetBankForSubObj();
    GX_SetBankForBg((GXVRam)0x10);
    GX_SetBankForObj((GXVRam)0x20);
    GX_SetBankForSubBg((GXVRam)0x80);
    GX_SetBankForSubObj((GXVRam)0x100);
    GX_SetGraphicsMode((GXDisplayMode)1, (GXBGMode)3, (GX2D3D)1);
    if (displayTextCounter_ != 0) {
        GX_SetVisiblePlane(1);
    } else {
        GX_SetVisiblePlane(0x1f);
    }
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    GX_SetOBJVRamModeBmp(0x20);
    G2_SetBG1Control(0, 0, 0x1e, 2, 0);
    G2_SetBG2ControlText(0, 0, 0x1f, 2);
    G2_SetBG3Control256x16Pltt(1, 0, 0xf, 0);
    GXS_SetGraphicsMode(0);
    GXS_SetVisiblePlane(0x16);
    G2S_SetBG1Control(0, 0, 0xf, 0, 0);
    G2S_SetBG2ControlText(0, 0, 0xe, 0);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(0);
    G2_SetBG2Priority(2);
    G2_SetBG3Priority(1);
    G2S_SetBG0Priority(1);
    G2S_SetBG1Priority(0);
    G2S_SetBG2Priority(0);
    G2S_SetBG3Priority(3);
    GX_SetVisibleWnd(7);
    G2_SetWndOBJInsidePlane(0x1b, 1);
    G2_SetWndOutsidePlane(0x1f, 1);
    int x;
    int y;
    getCaptureOffset(&x, &y);
    MtxFx22 mtx;
    MTX_Identity22_(&mtx);
    func_0200dd44((volatile void*)0x04000030, &mtx, 128, 96, x, y);
    setDisplayBlendMode(2);
}

THUMB void dss::DisplayPluginStop::initialize()
{
    type_ = 0;
    setupDisplayText(1, 1, 5, 2, 6, 0, 1);
}

THUMB void dss::DisplayPluginStop::finalize()
{
}

THUMB void dss::DisplayPluginStop::update(int frame)
{
}

THUMB void dss::DisplayPluginTextonly::initialize()
{
    type_ = 4;
    setupDisplayText(2, 1, 5, 2, 6, 0, 1);
}

THUMB void dss::DisplayPluginTextonly::finalize()
{
}

THUMB void dss::DisplayPluginTextonly::update(int frame)
{
    GX_SetDispSelect(0);
    GX_ResetBankForBg();
    GX_ResetBankForObj();
    GX_ResetBankForSubBg();
    GX_ResetBankForSubObj();
    GX_SetBankForBg((GXVRam)0x10);
    GX_SetBankForObj((GXVRam)0x20);
    GX_SetBankForSubBg((GXVRam)0x80);
    GX_SetBankForSubObj((GXVRam)0x100);
    GX_SetGraphicsMode((GXDisplayMode)1, (GXBGMode)0, (GX2D3D)1);
    GX_SetVisiblePlane(0x16);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    GX_SetOBJVRamModeBmp(0x20);
    G2_SetBG1Control(0, 0, 0x1e, 2, 0);
    G2_SetBG2ControlText(0, 0, 0x1f, 2);
    GXS_SetGraphicsMode(3);
    GXS_SetVisiblePlane(0x16);
    G2S_SetBG1Control(0, 0, 0xe, 0, 0);
    G2S_SetBG2ControlText(0, 0, 0xf, 0);
    G2S_SetBG3ControlDCBmp(1, 0, 0);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(0);
    G2_SetBG2Priority(2);
    G2_SetBG3Priority(1);
    G2S_SetBG0Priority(1);
    G2S_SetBG1Priority(0);
    G2S_SetBG2Priority(0);
    G2S_SetBG3Priority(3);
    GX_SetVisibleWnd(7);
    G2_SetWndOBJInsidePlane(0x1b, 1);
    G2_SetWndOutsidePlane(0x1f, 1);
    setDisplayBlendMode(2);
}

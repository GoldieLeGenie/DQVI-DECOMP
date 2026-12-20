#include "main/part/CasinoPart.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/global/Global.hpp"
#include "nitro/gx.h"
#include "ov012/casino/CasinoSystem.hpp"

casino::CasinoPart g_CasinoPart;

THUMB void casino::CasinoPart::initialize()
{
    GX_ResetBankForObj();
    GX_ResetBankForBg();
    GX_ResetBankForTex();
    GX_ResetBankForSubObj();
    GX_ResetBankForSubBg();
    GX_SetBankForTex(GX_VRAM_AB);
    g_VramTransferManager.initVramManagers(0x40000, 0x4000);
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_DOUBLE3D);
    getTick();
    loadOverlay((int)&OVERLAY_8_ID);
    ov008_entry();
    loadWindowOverlay(4, 0);
    CasinoSystem::getSingleton()->initialize();
    g_Global.fadeIn(30);
}

THUMB void casino::CasinoPart::terminate()
{
    dss::g_Pad.setMaskL(0);
    CasinoSystem::getSingleton()->terminate();
    unloadOverlay((int)&OVERLAY_8_ID);
    unloadWindowOverlay();
    g_VramTransferManager.onPartTerminate();
}

THUMB void casino::CasinoPart::onExecutePart()
{
    CasinoSystem::getSingleton()->execute();
}

THUMB void casino::CasinoPart::onDrawPart()
{
    CasinoSystem::getSingleton()->draw();
}

THUMB void casino::CasinoPart::onWindowPart()
{
}

THUMB void casino::CasinoPart::onDebugPart()
{
}

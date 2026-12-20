#include "main/part/BattlePart.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/global/Global.hpp"
#include "ov000/btl/BattleSystem.hpp"

btl::BattlePart g_BattlePart;

THUMB void btl::BattlePart::initialize()
{
    setupVram(0x80000, 0x4000);
    loadOverlay((int)&OVERLAY_0_ID);
    ov000_entry();
    loadMaterielMenuOverlay(5);
    loadWindowOverlay(2, 0);
    ov010_entry();
    gPartOverlaySlot.unload();
    BattleSystem::getSingleton()->initialize();
    g_Global.fadeIn(30);
    dss::g_Pad.setMaskL(0);
}

THUMB void btl::BattlePart::terminate()
{
    dss::g_Pad.setMaskL(0);
    BattleSystem::getSingleton()->terminate();
    unloadWindowOverlay();
    unloadOverlay((int)&OVERLAY_0_ID);
    g_VramTransferManager.onPartTerminate();
}

THUMB void btl::BattlePart::onExecutePart()
{
    BattleSystem::getSingleton()->execute();
}

THUMB void btl::BattlePart::onDrawPart()
{
    BattleSystem::getSingleton()->draw();
}

THUMB void btl::BattlePart::onWindowPart()
{
}

THUMB void btl::BattlePart::onDebugPart()
{
}

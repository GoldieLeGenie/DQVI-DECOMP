#include "main/part/MenuPart.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/global/Global.hpp"
#include "main/part/LogoSystem.hpp"

MenuPart g_MenuPart;

THUMB void MenuPart::initialize()
{
    setupVramDouble3D(0x40000, 0x4000);
    loadOverlay((int)&OVERLAY_3_ID);
    ov003_entry();
    LogoSystem::getSingleton()->initialize();
    g_Global.fadeInBlack(60);
}

THUMB void MenuPart::terminate()
{
    LogoSystem::getSingleton()->terminate();
    unloadOverlay((int)&OVERLAY_3_ID);
    g_VramTransferManager.onPartTerminate();
}

THUMB void MenuPart::onExecutePart()
{
    LogoSystem::getSingleton()->execute();
}

THUMB void MenuPart::onDrawPart()
{
    LogoSystem::getSingleton()->draw();
}

THUMB void MenuPart::onWindowPart()
{
}

THUMB void MenuPart::onDebugPart()
{
}

#include "main/part/BookPart.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/global/Global.hpp"
#include "ov006/book/BookSystem.hpp"

book::BookPart g_BookPart;

THUMB void book::BookPart::initialize()
{
    setupVramDouble3D(0x40000, 0x4000);
    getTick();
    loadOverlay((int)&OVERLAY_6_ID);
    ov006_entry();
    BookSystem::getSingleton()->initialize();
    g_Global.fadeIn(30);
}

THUMB void book::BookPart::terminate()
{
    dss::g_Pad.setMaskL(0);
    BookSystem::getSingleton()->terminate();
    unloadWindowOverlay();
    unloadOverlay((int)&OVERLAY_6_ID);
    g_VramTransferManager.onPartTerminate();
}

THUMB void book::BookPart::onExecutePart()
{
    BookSystem::getSingleton()->execute();
}

THUMB void book::BookPart::onDrawPart()
{
    BookSystem::getSingleton()->draw();
}

THUMB void book::BookPart::onWindowPart()
{
}

THUMB void book::BookPart::onDebugPart()
{
}

#include "main/part/CurlingPart.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/global/Global.hpp"
#include "nitro/gx.h"
#include "ov002/curling/CurlingSystem.hpp"
#include <nitro/os/interrupt.h>

curling::CurlingPart g_CurlingPart;

THUMB void curling::CurlingPart::initialize()
{
    setupVramDouble3D(0x40000, 0x4000);
    setBackgroundGradientEnable(0);
    loadOverlay((int)&OVERLAY_2_ID);
    ov002_entry();
    CurlingSystem::getSingleton()->initialize();
    g_Global.fadeIn(30);
}

THUMB void curling::CurlingPart::terminate()
{
    CurlingSystem::getSingleton()->terminate();
    unloadOverlay((int)&OVERLAY_2_ID);
    dss::g_Pad.setMaskL(0);
    g_VramTransferManager.onPartTerminate();
}

THUMB void curling::CurlingPart::onExecutePart()
{
    CurlingSystem::getSingleton()->execute();
}

THUMB void curling::CurlingPart::onDrawPart()
{
    CurlingSystem::getSingleton()->draw();
}

THUMB void curling::CurlingPart::onWindowPart()
{
}

THUMB void curling::CurlingPart::onDebugPart()
{
}

THUMB void curling::CurlingPart::onSwapBuffersPart()
{
    BOOL enable = OS_DisableIME();
    REG_GFX_FIFO_SWAP_BUFFERS = 3;
    OS_RestoreIME(enable);
}

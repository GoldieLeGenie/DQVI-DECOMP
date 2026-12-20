#include "main/part/FieldPart.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/global/Global.hpp"
#include "main/sound/SoundPlayer.hpp"
#include "nitro/gx.h"
#include "nitro/os.hpp"
#include "ov005/fld/FieldSystem.hpp"
#include "ov005/fld/FieldWindowSystem.hpp"
#include <nitro/os/interrupt.h>

fld::FieldPart g_FieldPart;

THUMB void fld::FieldPart::initialize()
{
    if (g_SoundPlayer.isStrmPlaying()) {
        OS_SetThreadPriority(func_0201c83c(), 10);
    }
    setupVramDouble3D(0x40000, 0x4000);
    setBackgroundGradientEnable(0);
    loadOverlay((int)&OVERLAY_4_ID);
    loadWindowOverlay(1, 0);
    FieldSystem::getSingleton()->initialize();
    FieldWindowSystem::getSingleton()->initialize();
    if (g_SoundPlayer.isStrmPlaying()) {
        OS_SetThreadPriority(func_0201c83c(), 20);
    }
    g_Global.fadeIn(30);
}

THUMB void fld::FieldPart::terminate()
{
    FieldWindowSystem::getSingleton()->terminate();
    FieldSystem::getSingleton()->terminate();
    unloadWindowOverlay();
    unloadOverlay((int)&OVERLAY_4_ID);
    dss::g_Pad.setMaskL(0);
    g_VramTransferManager.onPartTerminate();
}

THUMB void fld::FieldPart::onExecutePart()
{
    FieldSystem::getSingleton()->execute();
    FieldWindowSystem::getSingleton()->execute();
}

THUMB void fld::FieldPart::onDrawPart()
{
    FieldSystem::getSingleton()->draw();
    FieldWindowSystem::getSingleton()->draw();
}

THUMB void fld::FieldPart::onWindowPart()
{
}

THUMB void fld::FieldPart::onDebugPart()
{
}

THUMB void fld::FieldPart::onSwapBuffersPart()
{
    BOOL enable = OS_DisableIME();
    REG_GFX_FIFO_SWAP_BUFFERS = 1;
    OS_RestoreIME(enable);
}

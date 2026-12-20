#pragma thumb on
#include "main/part/CeremonyPart.hpp"
#include "main/ceremony/CeremonySystem.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/global/Global.hpp"
#include "main/sound/SoundPlayer.hpp"
#include "nitro/gx.h"
#include <nitro/os/interrupt.h>
#include "nitro/os.hpp"


ceremony::CeremonyPart g_CeremonyPart;

void ceremony::CeremonyPart::initialize()
{
    int strm = 0;
    if (g_SoundPlayer.isStrmPlaying()) {
        OS_SetThreadPriority(func_0201c83c(), 10);
        strm = 1;
    }
    setupVramDouble3D(0x40000, 0x4000);
    setBackgroundGradientEnable(0);
    if (strm) {
        loadOverlayByChunks((int)&OVERLAY_3_ID);
    } else {
        loadOverlay((int)&OVERLAY_3_ID);
    }
    ov003_entry();
    loadWindowOverlay(4, 1);
    CeremonySystem::getSingleton()->initialize();
    if (strm) {
        OS_SetThreadPriority(func_0201c83c(), 20);
    }
    g_Global.fadeIn(30);
}

void ceremony::CeremonyPart::terminate()
{
    CeremonySystem::getSingleton()->terminate();
    unloadOverlay((int)&OVERLAY_3_ID);
    dss::g_Pad.setMaskL(0);
    g_VramTransferManager.onPartTerminate();
}

void ceremony::CeremonyPart::onExecutePart()
{
    CeremonySystem::getSingleton()->execute();
}

void ceremony::CeremonyPart::onDrawPart()
{
    CeremonySystem::getSingleton()->draw();
}

void ceremony::CeremonyPart::onWindowPart()
{
}

void ceremony::CeremonyPart::onDebugPart()
{
}

void ceremony::CeremonyPart::onSwapBuffersPart()
{
    BOOL enable = OS_DisableIME();
    REG_GFX_FIFO_SWAP_BUFFERS = 1;
    OS_RestoreIME(enable);
}

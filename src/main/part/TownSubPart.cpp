#include "main/part/TownSubPart.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/global/Global.hpp"
#include "main/sound/NnsSound.hpp"
#include "main/sound/SoundPlayer.hpp"
#include "nitro/gx.h"
#include "nitro/os.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include <nitro/os/interrupt.h>

static unsigned int s_minFreeSize = 0x100000;
TownSubPart g_TownSubPart;

THUMB void TownSubPart::initialize()
{
    int strm = 0;
    if (g_SoundPlayer.isStrmPlaying()) {
        OS_SetThreadPriority(func_0201c83c(), 10);
        strm = 1;
    }
    setupVramDouble3D(0x40000, 0x4000);
    g_NnsSound.update();
    getTick();
    if (strm) {
        loadOverlayByChunks((int)&OVERLAY_1_ID);
    } else {
        loadOverlay((int)&OVERLAY_1_ID);
    }
    loadWindowOverlay(1, 0);
    getTick();
    twn::TownSubSystem::getSingleton()->initialize();
    twn::TownWindowSystem::getSingleton().initialize();
    if (strm) {
        OS_SetThreadPriority(func_0201c83c(), 20);
    }
    g_Global.fadeIn(33);
    if (getAppHeapTotalFreeSize(&g_MainHeap) < s_minFreeSize) {
        s_minFreeSize = getAppHeapTotalFreeSize(&g_MainHeap);
    }
    swapMode_ = 0;
}

THUMB void TownSubPart::terminate()
{
    twn::TownWindowSystem::getSingleton().terminate();
    twn::TownSubSystem::getSingleton()->terminate();
    getTick();
    gPartOverlaySlot.unload();
    unloadWindowOverlay();
    unloadOverlay((int)&OVERLAY_1_ID);
    g_VramTransferManager.onPartTerminate();
}

THUMB void TownSubPart::onExecutePart()
{
    twn::TownSubSystem::getSingleton()->execute();
}

THUMB void TownSubPart::onDrawPart()
{
    twn::TownSubSystem::getSingleton()->draw();
}

THUMB void TownSubPart::onWindowPart()
{
}

THUMB void TownSubPart::onDebugPart()
{
    twn::TownSubSystem::getSingleton()->debug();
}

THUMB void TownSubPart::onSwapBuffersPart()
{
    BOOL enable = OS_DisableIME();
    if (swapMode_) {
        REG_GFX_FIFO_SWAP_BUFFERS = 1;
    } else {
        REG_GFX_FIFO_SWAP_BUFFERS = 3;
    }
    OS_RestoreIME(enable);
}

#include "main/part/TownPart.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/global/Global.hpp"
#include "main/sound/NnsSound.hpp"
#include "main/sound/SoundPlayer.hpp"
#include "main/text/TextAPI.hpp"
#include "nitro/gx.h"
#include "nitro/os.hpp"
#include "ov000/btl/BattleActorManager.hpp"
#include "ov001/town/TownSystem.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include <nitro/os/interrupt.h>

extern "C" {
    // DQ VI: DS Protect (ov047) checks; each runs the callback through the given runner and returns ~callback on detection
    unsigned int func_ov047_0218cd9c(unsigned int (*runner)(void (*)()), void (*callback)(), int arg);
    unsigned int func_ov047_0218cdd8(unsigned int (*runner)(void (*)()), void (*callback)(), int arg);
    unsigned int func_ov047_0218ce50(unsigned int (*runner)(void (*)()), void (*callback)(), int arg);
    void startProtectFailedFade(Global* global);
}

static unsigned int runCallback(void (*callback)());
static void onProtectFailed();
static void initializeTown();

static unsigned int s_minFreeSize = 0x100000;
twn::TownPart g_TownPart;

THUMB static unsigned int runCallback(void (*callback)())
{
    if (callback) {
        callback();
    }
    return ~(unsigned int)callback;
}

THUMB void twn::TownPart::initialize()
{
    char message[0x400];
    char name[0x80];
    int strm = 0;
    if (g_SoundPlayer.isStrmPlaying()) {
        OS_SetThreadPriority(func_0201c83c(), 10);
        strm = 1;
        TextAPI::getMessage(message, 0x400, name, 0x80, 0x17f22);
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
    if (g_Global.areaNo_ == 4 || g_Global.areaNo_ == 5 || g_Global.areaNo_ == 0x26) {
        int id = (int)&OVERLAY_47_ID;
        loadOverlay(id);
        func_ov047_0218cd9c(runCallback, initializeTown, 0);
        unsigned int failed = ~(unsigned int)onProtectFailed;
        bool detected = func_ov047_0218cdd8(runCallback, onProtectFailed, 0) == failed;
        if (detected) {
            onProtectFailed();
        }
        detected = func_ov047_0218ce50(runCallback, onProtectFailed, 0) == failed;
        if (detected) {
            onProtectFailed();
        }
        unloadOverlay(id);
    } else {
        initializeTown();
    }
    if (strm) {
        OS_SetThreadPriority(func_0201c83c(), 20);
    }
    if (getAppHeapTotalFreeSize(&g_MainHeap) < s_minFreeSize) {
        s_minFreeSize = getAppHeapTotalFreeSize(&g_MainHeap);
    }
    swapMode_ = 0;
}

THUMB void twn::TownPart::terminate()
{
    if (g_SoundPlayer.isStrmPlaying()) {
        OS_SetThreadPriority(func_0201c83c(), 10);
    }
    twn::TownWindowSystem::getSingleton().terminate();
    twn::TownSystem::getSingleton().terminate();
    getTick();
    gPartOverlaySlot.unload();
    unloadWindowOverlay();
    unloadOverlay((int)&OVERLAY_1_ID);
    g_VramTransferManager.onPartTerminate();
}

THUMB void twn::TownPart::onExecutePart()
{
    twn::TownSystem::getSingleton().execute();
}

THUMB void twn::TownPart::onDrawPart()
{
    twn::TownSystem::getSingleton().draw();
}

THUMB void twn::TownPart::onWindowPart()
{
}

THUMB void twn::TownPart::onDebugPart()
{
    twn::TownSystem::getSingleton().debug();
}

THUMB void twn::TownPart::onSwapBuffersPart()
{
    BOOL enable = OS_DisableIME();
    if (swapMode_) {
        REG_GFX_FIFO_SWAP_BUFFERS = 1;
    } else {
        REG_GFX_FIFO_SWAP_BUFFERS = 3;
    }
    OS_RestoreIME(enable);
}

THUMB static void onProtectFailed()
{
    btl::BattleActorManager::getSingleton()->execEndOfBattle();
}

THUMB static void initializeTown()
{
    twn::TownSystem::getSingleton().initialize();
    twn::TownWindowSystem::getSingleton().initialize();
    startProtectFailedFade(&g_Global);
    g_Global.fadeIn(33);
}

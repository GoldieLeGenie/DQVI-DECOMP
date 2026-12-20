#include "main/global/GlobalGamePart.hpp"
#include "main/global/Global.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/Fog.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/SleepControl.hpp"
#include "main/dss/VramRequest.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/sound/NnsSound.hpp"
#include "main/text/TextAPI.hpp"
#include "nitro/gx.h"
#include "nitro/g3.hpp"
#include "nitro/os.hpp"
#include <nitro/os/interrupt.h>

extern "C" {
    void func_0200df40(void);
    void func_0200e010(void);
    void func_020163e4(void);
    void projectMapPoints(void);
    void initMenuSystem(void);
    void setupMenuSystem(void);
    void terminateMenuSystem(void);
    void updateMenuSystem(void);
    void executeMenuSystem(void);
    void drawMenuSystem(void);
}


static void callDebugStub();
static void updatePolygonOverflow();
static void updateRenderedLines();

int g_GamePartSetupState = 2;
// definition order found by search (it gives the .bss layout)
static int s_unk00;
static int s_textureSize;
static unsigned int s_swapLine;
static long long s_taskTick;
static int s_unk24;
static unsigned int s_drawLine;
static unsigned int s_lineLog[2][16];
static unsigned int s_frameEndLine;
static unsigned int s_renderedLines;
static void (*s_callback)();
static int s_overflowCount;
static unsigned int s_endLine;
static int s_waitCount;
args::GamePart g_BaseGamePart;
static unsigned int s_tickLog[2][16];
static int s_polygonOverflow;

THUMB void args::GamePart::vf00()
{
    s_taskTick = getTick();
    initMenuSystem();
    TextAPI::Init();
    g_VramTransferManager.vblankTransfer_ = 1;
    setupVramDouble3D(0x40000, 0x4000);
    dss::g_Pad.setInputWait(15);
    initialize();
    g_VramTransferManager.vblankTransfer_ = 0;
    callDebugStub();
    g_NnsSound.update();
    setupMenuSystem();
    TextAPI::start();
    s_taskTick = getTick() - s_taskTick;
    s_overflowCount = 0;
    s_waitCount = 0;
}

THUMB void args::GamePart::initialize()
{
}

THUMB void args::GamePart::vf04()
{
    s_taskTick = getTick();
    g_DebugConsole.clear();
    terminateMenuSystem();
    TextAPI::terminate();
    g_NnsSound.update();
    terminate();
    callDebugStub();
    g_NnsSound.update();
    s_taskTick = getTick() - s_taskTick;
}

THUMB void args::GamePart::terminate()
{
}

THUMB void args::GamePart::vf08()
{
    func_0200df40();
    func_0200e010();
    dss::g_Pad.update();
    clearOamBuffers();
    updateMenuSystem();
    TextAPI::update();
}

THUMB void args::GamePart::vf10()
{
    updateSleep();
    s_waitCount++;
    if (GX_GetVCount() > 180) {
        while (GX_GetVCount() > 180) {
        }
        s_waitCount = 0;
    }
    s_swapLine = GX_GetVCount();
    drawMenuSystem();
    TextAPI::draw();
    func_020163e4();
    onSwapBuffersPart();
    projectMapPoints();
    updateFog();
    s_drawLine = GX_GetVCount();
    OS_Wait();
    updatePolygonOverflow();
    updateRenderedLines();
    updateScreenCapture();
    s_textureSize = g_VramTransferManager.texSize_;
    g_VramTransferManager.doTransfers();
    s_frameEndLine = GX_GetVCount();
    if (REG_GFX_VTX_RAM_COUNT == 0) {
        updateDisplay();
        flushVramRequests();
    }
    g_GlobalGamePartManager.drawParts();
    s_endLine = GX_GetVCount();
}

THUMB void args::GamePart::vf0c()
{
    int index = (getDisplayFrame() & 1) ? 0 : 1;
    s_tickLog[index][0] = getTick();
    s_lineLog[index][0] = GX_GetVCount();
    executeMenuSystem();
    TextAPI::execute();
    if (canExecutePart()) {
        onExecutePart();
        callDebugStub();
    }
    s_tickLog[index][1] = getTick();
    s_lineLog[index][1] = GX_GetVCount();
    onDrawPart();
    s_tickLog[index][2] = getTick();
    s_lineLog[index][2] = GX_GetVCount();
    setupOrtho2DFine();
    g_GlobalSpriteFade.sprite_[0].draw();
    g_GlobalSpriteFade.sprite_[1].draw();
    onWindowPart();
    s_tickLog[index][3] = getTick();
    s_lineLog[index][3] = GX_GetVCount();
    onDebugPart();
    s_tickLog[index][4] = getTick();
    s_lineLog[index][4] = GX_GetVCount();
    g_GlobalGamePartManager.updateParts();
    g_NnsSound.update();
    s_tickLog[index][5] = getTick();
    s_lineLog[index][5] = GX_GetVCount();
    if (s_callback) {
        s_callback();
    }
    while (REG_GFX_STATUS & 0x8000000) {
    }
    s_tickLog[index][6] = getTick();
    s_lineLog[index][6] = GX_GetVCount();
    s_tickLog[index][7] = getTick();
    s_lineLog[index][7] = GX_GetVCount();
    s_tickLog[index][8] = getTick();
    s_lineLog[index][8] = GX_GetVCount();
}

THUMB void args::GamePart::onExecutePart()
{
}

THUMB void args::GamePart::onDrawPart()
{
}

THUMB void args::GamePart::onWindowPart()
{
}

THUMB void args::GamePart::onDebugPart()
{
}

THUMB static void callDebugStub()
{
    updateDebugHook();
}

THUMB static void updatePolygonOverflow()
{
    s_overflowCount++;
    if (REG_DISP3DCNT & 0x1000) {
        s_overflowCount = 0;
        REG_DISP3DCNT |= 0x1000;
        s_polygonOverflow = 1;
    } else {
        s_polygonOverflow = 0;
    }
}

THUMB static void updateRenderedLines()
{
    s_renderedLines = REG_RDLINES_COUNT;
}

THUMB int args::GamePart::canExecutePart()
{
    return MenuManager::isExtraMenu() == 0;
}

THUMB void args::GamePart::onSwapBuffersPart()
{
    BOOL enable = OS_DisableIME();
    REG_GFX_FIFO_SWAP_BUFFERS = 3;
    OS_RestoreIME(enable);
}

THUMB void setFrameCallback(void (*callback)())
{
    s_callback = callback;
}

// DQ VI: VRAM banks A-D for the textures, one 3D screen
THUMB void args::GamePart::setupVram(int texSize, int plttSize)
{
    GX_ResetBankForObj();
    GX_ResetBankForBg();
    GX_ResetBankForTex();
    GX_ResetBankForSubObj();
    GX_ResetBankForSubBg();
    GX_SetBankForTex((GXVRam)(GX_VRAM_AB | GX_VRAM_CD));
    g_VramTransferManager.initVramManagers(texSize, plttSize);
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_SINGLE3D);
}

// DQ VI: VRAM banks A-B for the textures, 3D on both screens
THUMB void args::GamePart::setupVramDouble3D(int texSize, int plttSize)
{
    GX_ResetBankForObj();
    GX_ResetBankForBg();
    GX_ResetBankForTex();
    GX_ResetBankForSubObj();
    GX_ResetBankForSubBg();
    GX_SetBankForTex(GX_VRAM_AB);
    g_VramTransferManager.initVramManagers(texSize, plttSize);
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_DOUBLE3D);
}

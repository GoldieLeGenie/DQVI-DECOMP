#include "ov004/fld/FieldSystem.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/SingleLinkControl.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/status/StageInfo.hpp"
#include "ov004/fld/FieldCollMapManager.hpp"
#include "ov004/fld/FieldStage.hpp"
#include "ov004/fld/FieldSymbolManager.hpp"

extern "C" {
    // DQ VI: DS Protect (ov047) checks; each runs the callback through the given runner and returns ~callback on detection
    unsigned int func_ov047_0218cd60(unsigned int (*runner)(void (*)()), void (*callback)(), int arg);
    unsigned int func_ov047_0218cdd8(unsigned int (*runner)(void (*)()), void (*callback)(), int arg);
    unsigned int func_ov047_0218ce50(unsigned int (*runner)(void (*)()), void (*callback)(), int arg);
}

#pragma thumb on

static unsigned int runCallback(void (*callback)());
static void onProtectFailed();

static unsigned int runCallback(void (*callback)())
{
    if (callback) {
        callback();
    }
    return ~(unsigned int)callback;
}

fld::FieldSystemStage::FieldSystemStage()
{
}

fld::FieldSystemStage::~FieldSystemStage()
{
}

void fld::FieldSystemStage::initialize()
{

    loadOverlay((int)&OVERLAY_47_ID);
    unsigned int failed = ~(unsigned int)onProtectFailed;
    bool detected = func_ov047_0218cd60(runCallback, onProtectFailed, 0) == failed;
    if (detected) {
        onProtectFailed();
    }
    detected = func_ov047_0218cdd8(runCallback, onProtectFailed, 0) == failed;
    if (detected) {
        onProtectFailed();
    }
    detected = func_ov047_0218ce50(runCallback, onProtectFailed, 0) == failed;
    if (detected) {
        onProtectFailed();
    }
    unloadOverlay((int)&OVERLAY_47_ID);
    FieldStage::getSingleton()->initialize();
    cmn::g_BasicMapLink.setup();
    cmn::g_SingleLink.setSingleLink();
    FieldStage::getSingleton()->setFieldPaletteRate();
    FieldSymbolManager::getSingleton().initialize();
    FieldCollMapManager::getSingleton()->initialzie();
}

void fld::FieldSystemStage::terminate()
{
    FieldSymbolManager::getSingleton().terminate();
    FieldStage::getSingleton()->terminate();
    FieldCollMapManager::getSingleton()->terminate();
}

void fld::FieldSystemStage::execute()
{
    FieldStage::getSingleton()->execute();
}

void fld::FieldSystemStage::draw()
{
    FieldStage::getSingleton()->draw();
    FieldStage::getSingleton()->drawPlayer();
}

static void onProtectFailed()
{
    status::g_StageInfo.setFieldChange(4);
}

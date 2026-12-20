#pragma ipa file
#include "main/script/CmdPlayScreenEffect.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/GameSystemManager.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/fld/FldStage.hpp"
#include "main/global/Global.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/util/PartUtility.hpp"
#include "main/window/ScreenEffectManager.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageEffectManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownSystem.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldStage.hpp"
#include "ov004/fld/FieldSystem.hpp"

#pragma thumb on

struct PARAM_PLAY_SCREEN_EFFECT {
    unsigned int type;
};

struct PARAM_FADE_NULLIFY {
    unsigned int index;
};

extern "C" {
}

inline void CmdPlayScreenEffect::terminate()
{
}

void CmdPlayScreenEffect::initialize(char* scriptParam)
{
    PARAM_PLAY_SCREEN_EFFECT* param = (PARAM_PLAY_SCREEN_EFFECT*)scriptParam;
    type_ = param->type;
    switch (param->type) {
    case 0:
        window::gScreenEffect.effectStart(window::ScreenEffectManager::PLAY_BACK_BATTLE);
        break;
    case 1:
        window::gScreenEffect.effectStart(window::ScreenEffectManager::PLAY_BACK_EXTRA_MENU);
        break;
    }
    fadeStarted_ = false;
    ended_ = false;
}

void CmdPlayScreenEffect::execute()
{
    if (window::gScreenEffect.isEnd() && !fadeStarted_) {
        fadeStarted_ = true;
        g_Global.fadeOutBlack(30, true);
        return;
    }
    if (fadeStarted_ && !ended_ && fadeEffector.isFadeEnd()) {
        switch (type_) {
        case 0:
            reloadVRAM();
            g_Global.fadeInBlack(30);
            break;
        case 1:
            cmn::g_cmnPartyInfo.menuAction_ = 0xC;
            break;
        }
        dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(0x10, 0);
        ended_ = true;
    }
}

void CmdPlayScreenEffect::reloadVRAM()
{
    unloadWindowOverlay();
    loadWindowOverlay(1, 0);
    if (utl::PartUtility::isTownPart()) {
        TownCharacterManager::getSingleton()->requestCharacterReload();
        twn::TownPlayerManager::getSingleton().requestCharacterReload();
        BillboardCharacter::reloadShadowTexture();
        twn::TownStageManager::getSingleton()->stage_.resettingTexture();
        args::GameSystemManager::getSingleton();
        twn::TownSystemScreenEffect::setScreenEffectDrawExclusion(false);
        twn::TownStageEffectManager::getSingleton()->loadStage();
    } else if (utl::PartUtility::isFieldPart()) {
        fld::FieldStage::getSingleton()->fieldData.reload();
        fld::FieldPlayerManager::getSingleton().requestCharacterReload();
        fld::FieldSystem::getSingleton()->getImageMap().reload();
    }
}

int CmdPlayScreenEffect::isEnd()
{
    if (fadeStarted_ && ended_ && fadeEffector.isFadeEnd()) {
        return true;
    }
    return false;
}

// Like DQ V's ScriptCommandCommon: two weak vtables that the linker drops. They only take part in the ipa
// ordering of the six sleep Fix32 (with them the .data order matches the ROM).
struct ScriptCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam) {}
    virtual int isEnd() { return 0; }
};

struct ScriptCommandWeakVtable2 : ScriptCommand {
    virtual void initialize(char* scriptParam) {}
    virtual int isEnd() { return 1; }
};

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

void CmdPlayScreenEffect_weakVtable()
{
    ScriptCommandWeakVtable unused;
    ScriptCommandWeakVtable2 unused2;
}

// DQ VI (iOS cmdFadeNullify)
bool cmdFadeNullify(void* scriptParam)
{
    PARAM_FADE_NULLIFY* param = (PARAM_FADE_NULLIFY*)scriptParam;
    (&g_GlobalSpriteFade.mainEnable_)[param->index] = 0;
    return true;
}

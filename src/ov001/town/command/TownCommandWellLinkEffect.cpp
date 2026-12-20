#include "ov001/town/main/system/TownSystemCommand.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/town/TownCommandEncount.hpp"
#include "main/window/ScreenEffectManager.hpp"

#pragma thumb on

int twn::TownCommandWellLinkEffect::isExec()
{
    int exitIndex = TownStageManager::getSingleton()->getExitIndex();
    if (exitIndex != -1 && cmn::g_BasicMapLink.moveLink_ == 0 && (exitIndex & 0xffff0000) == 0x50000 &&
        (exitIndex & 0xffff) >= 0x64 && g_StageTemporary.idoLinkEnterFlag_ == 1) {
        TownPlayerManager::getSingleton().setLock(true);
        TownStageManager::getSingleton()->pause(1);
        SoundManager::playSe(0x451, 0);
        window::gScreenEffect.effectStart(window::ScreenEffectManager::PLAY_BACK_EXTRA_MENU);
        g_StageTemporary.exitSEEnable_ = 0;
        return true;
    }
    return false;
}

int twn::TownCommandWellLinkEffect::isEnd()
{
    if (window::gScreenEffect.isEnd()) {
        window::gScreenEffect.cleanUp();
        cmn::g_BasicMapLink.townPlayerMoveLink();
        cmn::g_cmnPartyInfo.menuAction_ = 0xc;
        return true;
    }
    return false;
}

void twn::TownCommandWellLinkEffect::exec()
{
    CommandObjectDefineTownSystem::setWellLinkEffect();
}

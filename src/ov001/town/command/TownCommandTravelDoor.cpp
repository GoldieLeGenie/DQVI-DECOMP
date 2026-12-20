#include "ov001/town/command/TownCommandTravelDoor.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/town/TownCommandEncount.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/window/ScreenEffectManager.hpp"

#pragma thumb on

twn::TownCommandTravelDoor::TownCommandTravelDoor()
{
    unused_04 = 0;
}

int twn::TownCommandTravelDoor::isExec()
{
    TownStageManager::getSingleton()->getExitIndex();
    if (cmn::g_cmnPartyInfo.menuAction_ == 0xc) {
        TownPlayerManager::getSingleton().setLock(true);
        BillboardCharacter::setAllCharaAnim(false);
        SoundManager::playSe(0x451, 0);
        window::gScreenEffect.effectStart(window::ScreenEffectManager::PLAY_BACK_EXTRA_MENU_BACK);
        cmn::g_cmnPartyInfo.menuAction_ = 0;
        effectEnd_ = false;
        return true;
    }
    return false;
}

int twn::TownCommandTravelDoor::isEnd()
{
    if (effectEnd_) {
        if (!MenuManager::isRequesting()) {
            return true;
        }
        return false;
    }
    if (window::gScreenEffect.isEnd()) {
        TownStageManager::getSingleton()->pause(0);
        TownPlayerManager::getSingleton().setLock(false);
        BillboardCharacter::setAllCharaAnim(true);
        window::gScreenEffect.cleanUp();
        effectEnd_ = true;
    }
    return false;
}

void twn::TownCommandTravelDoor::exec()
{
    CommandObjectDefineTownSystem::setTravelDoor();
}

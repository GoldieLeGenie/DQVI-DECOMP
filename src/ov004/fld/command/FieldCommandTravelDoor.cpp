#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/cmn/CommonParticleEmitter.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/window/ScreenEffectManager.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldStage.hpp"

fld::FieldCommandTravelDoor::FieldCommandTravelDoor()
{
    unused_04 = 0;
}

int fld::FieldCommandTravelDoor::isExec()
{
    if (cmn::g_cmnPartyInfo.menuAction_ == 0xc) {
        FieldPlayerManager::getSingleton().setLock(true);
        SoundManager::playSe(0x451, 0);
        window::gScreenEffect.effectStart((window::ScreenEffectManager::PLAY_BACK_EFFECT)7);
        cmn::g_cmnPartyInfo.menuAction_ = 0;
        return true;
    }
    return false;
}

int fld::FieldCommandTravelDoor::isEnd()
{
    if (effectEnd_ != 0) {
        if (MenuManager::isRequesting() == false) {
            return true;
        }
        return false;
    }
    if (window::gScreenEffect.isEnd()) {
        window::gScreenEffect.cleanUp();
        FieldPlayerManager::getSingleton().setLock(false);
        FieldStage::getSingleton()->fieldData.pause_ = 0;
        cmn::CommonParticleEmitter::getSingleton()->stop_ = 0;
        effectEnd_ = 1;
    }
    return false;
}

void fld::FieldCommandTravelDoor::exec()
{
    CommandObjectDefineFieldSystem::setTravelDoor();
}

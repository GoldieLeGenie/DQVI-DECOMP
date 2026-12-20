#include "ov001/town/player/TownActionKaifuku.hpp"
#include "ov001/town/riseup/TownRiseupManager.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/PartyStatus.hpp"

#pragma thumb on

void twn::TownActionKaifuku::setupAction()
{
    isActionEnd_ = 0;
    padInput_ = 1;
    counter_ = 0;
    dss::Fix32Vector3 pos = position_;
    pos.vy += 0x333;
    TownRiseupManager::getSingleton().setupSpriteFade(0x74, pos, 0x1e, 1);
    status::PartyStatusUtility::kaifukuyuka();
    SoundManager::playSe(0x1f5, 0);
}

void twn::TownActionKaifuku::execute()
{
    if (counter_ >= 0x1e) {
        padInput_ = 0;
        isActionEnd_ = 1;
    }
    counter_++;
}

#include "ov001/town/player/TownActionGimmick.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"

#pragma thumb on

namespace twn {
    // DQ VI (iOS twn::TownGimmickManager), layout not known yet
    struct TownGimmickManager {
        static TownGimmickManager& getSingleton();
        void execute();
        int isEnd();
    };
}

void twn::TownActionGimmick::setupAction()
{
    isActionEnd_ = 0;
    padInput_ = 1;
    g_TownPlayerActionInfo.gimmick_ = 0;
}

void twn::TownActionGimmick::execute()
{
    TownGimmickManager::getSingleton().execute();
    if (TownGimmickManager::getSingleton().isEnd() == 1) {
        padInput_ = 0;
        isActionEnd_ = 1;
        nextActionType_ = 0;
    }
}

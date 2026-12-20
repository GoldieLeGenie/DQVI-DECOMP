#include "ov001/town/player/gimmick/TownGimmickBase.hpp"
#include "ov001/town/TownStageManager.hpp"

#pragma thumb on

void twn::TownGimmickTrap::setAnimation(int uid, int index)
{
    TownStageManager::getSingleton()->setMapObjAnimRegist(uid, 1);
    TownStageManager::getSingleton()->setMapObjAnimRegist(uid, 2);
    TownStageManager::getSingleton()->startMapObjAnimRegist(uid);
}

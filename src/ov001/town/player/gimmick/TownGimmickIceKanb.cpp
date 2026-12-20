#pragma thumb on
#include "ov001/town/player/gimmick/TownGimmickBase.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/cmn/CommonActionMoveToTarget.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/StageTemporary.hpp"

void twn::TownGimmickIceKanb::putUp()
{
    if (g_StageTemporary.oneFloorGimmick_ == 1) {
        g_StageTemporary.roadIceKanbGimmikInfo(flag_, lastUid_);
    }
    g_StageTemporary.oneFloorGimmick_ = 1;
    putUp_ = 0;
    for (int uid = uidStart_; uid < uidEnd_; uid++) {
        int state = getStateNo(uid);
        if (state != 0 && state_[state - 1].check(4) == true) {
            setAnimation(uid, state - 1);
        }
    }
    putUp_ = 1;
    end_ = 0;
}

int twn::TownGimmickIceKanb::getStateNo(int uid)
{
    for (int i = 0; i < stateCount_; i++) {
        if (flag_.check(uid % 100 + i * 100) != true) {
            return i;
        }
    }
    return 0;
}

void twn::TownGimmickIceKanb::execute()
{
    cmn::gMoveToTarget.execute();
    if (cmn::gMoveToTarget.update() == 1) {
        g_TownPlayerActionInfo.fallRequest_ = 1;
        g_TownPlayerActionInfo.fallFromAction_ = 1;
        cmn::g_cmnPartyInfo.playFallSe_ = 0;
        end_ = 1;
    }
}

int twn::TownGimmickIceKanb::isEnd()
{
    return end_;
}

void twn::TownGimmickIceKanb::setAnimation(int uid, int index)
{
    switch (index) {
    case 0:
        TownStageManager::getSingleton()->setObjectDraw(uid, 2, 1);
        if (putUp_ == 1) {
            SoundManager::playSe(0x4a8, 0);
        }
        break;
    case 1: {
        end_ = 0;
        SoundManager::playSe(0x138, 0);
        TownStageManager::getSingleton()->setObjectDraw(uid, 3, 1);
        TownStageManager::getSingleton()->coll_.searchClear();
        dss::Fix32Vector3 pos = TownStageManager::getSingleton()->getMapUidPos(uid);
        cmn::gMoveToTarget.setAction(cmn::g_cmnPartyInfo.position_, pos, g_TownPlayerActionInfo.walkSpeed_, 0, 0, 1);
        g_TownPlayerActionInfo.clearActionInfo();
        g_TownPlayerActionInfo.doorAction_ = 0;
        break;
    }
    }
}

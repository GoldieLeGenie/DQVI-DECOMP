#pragma thumb on
#include "ov001/town/player/gimmick/TownGimmickBase.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/cmn/CommonActionMoveToTarget.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/sound/SoundManager.hpp"

void twn::TownGimmickSaint::putUp()
{
    TownGimmickBase::putUp();
    TownStageManager* stage = TownStageManager::getSingleton();
    for (int uid = uidStart_; uid <= uidEnd_; uid++) {
        int no = uid % 10;
        if (no == 0) {
            for (int i = 0; i < stateCount_; i++) {
                flag_.set(i % 100 + i * 100);
            }
        } else if (no != 9) {
            stage->stage_.setMapUidOnOff(uid, 1);
        }
    }
    for (int i = 0; i < 4; i++) {
        saintUid_[i] = 0;
    }
}

void twn::TownGimmickSaint::execute()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    switch (mode_) {
    case 0:
        cmn::gMoveToTarget.execute();
        if (cmn::gMoveToTarget.update() == 2) {
            stage->stage_.setMapUidOnOff(offUid_, 0);
            stage->stage_.setMapUidOnOff(onUid_, 1);
            mode_ = 1;
            counter_ = 0;
            SoundManager::playSe(0x139, 0);
        }
        break;
    case 1:
        counter_++;
        if (counter_ == 20) {
            mode_ = 2;
        }
        break;
    }
}

int twn::TownGimmickSaint::isEnd()
{
    if (mode_ == 2) {
        g_GlobalFlag.set(0x320);
        return 1;
    }
    return 0;
}

void twn::TownGimmickSaint::setAnimation(int uid, int index)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    offUid_ = index;
    onUid_ = index;
    if (onUid_ <= 0) {
        onUid_ = 9;
        for (int i = 0; i < 4; i++) {
            if (uid == saintUid_[i]) {
                onUid_--;
                break;
            }
        }
        if (onUid_ == 9) {
            for (int i = 0; i < 4; i++) {
                if (saintUid_[i] == 0) {
                    saintUid_[i] = uid;
                    break;
                }
            }
        }
    }
    switch (uid) {
    case 510:
        offUid_ += 511;
        onUid_ += 510;
        break;
    case 520:
        offUid_ += 521;
        onUid_ += 520;
        break;
    case 530:
        offUid_ += 531;
        onUid_ += 530;
        break;
    case 540:
        offUid_ += 541;
        onUid_ += 540;
        break;
    }
    mode_ = 0;
    g_TownPlayerActionInfo.gimmick_ = 1;
    dss::Fix32Vector3 pos;
    stage->stage_.collGetPolygonPos(stage->coll_.floorMapUidPolyNo_, &pos);
    cmn::gMoveToTarget.setAction(cmn::g_cmnPartyInfo.position_, pos, dss::Fix32(g_TownPlayerActionInfo.walkSpeed_) / 2, 0, 0, 2);
}

bool twn::TownGimmickSaint::isCompleat()
{
    if (getStateIndex(510) != 5) {
        return false;
    }
    if (getStateIndex(520) != 6) {
        return false;
    }
    if (getStateIndex(530) != 3) {
        return false;
    }
    if (getStateIndex(540) != 7) {
        return false;
    }
    if (mode_ == 2) {
        return true;
    }
    return false;
}

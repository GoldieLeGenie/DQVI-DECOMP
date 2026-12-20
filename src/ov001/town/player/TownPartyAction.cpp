#pragma ipa file
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageTemporary.hpp"

#pragma thumb on

inline int status::PartyStatusUtility::isSeparate()
{
    return separateFlag_;
}

inline const dss::Fix32Vector3& cmn::PartyMoveAction::getMemberPrevPos(int no)
{
    return partyData_[no].prevPosition;
}

inline void cmn::PartyMoveAction::setPartyState(PARTY_ACTION_STATE state)
{
    state_ = state;
}

inline cmn::PartyMoveAction::PARTY_ACTION_STATE cmn::PartyMoveAction::getPartyState()
{
    return state_;
}

inline int twn::TownStageManager::collSearchFloorPoly(dss::Fix32Vector3& point, dss::Fix32 height, dss::Fix32Vector3& retPos)
{
    return stage_.collSearchFloorPoly(point, height, retPos);
}

void twn::TownPartyAction::setup()
{
    if (g_StageTemporary.battleReturnFlag_ == 0 && cmn::g_cmnPartyInfo.prevLocation_ == 0 && status::PartyStatusUtility::isSeparate() == false) {
        initialize();
        setAllMemberPos(cmn::g_cmnPartyInfo.position_, cmn::g_cmnPartyInfo.dirIdx_);
        for (int i = 0; i < PARTY_MEMBER_MAX; i++) {
            partyAlphaFlag_[i] = START_ALPHA_CHANGE;
        }
    }
    setPartyState(MOVE_NORMAL);
    counter_ = 0;
}

void twn::TownPartyAction::cleanup()
{
}

void twn::TownPartyAction::execute()
{
}

int twn::TownPartyAction::getMemberCount()
{
    return partyDraw_->countReal_;
}

const dss::Fix32Vector3& twn::TownPartyAction::getMemberPos(int index)
{
    return partyData_[index].position;
}

short twn::TownPartyAction::getMemberDir(int index)
{
    return partyData_[index].direction;
}

void twn::TownPartyAction::setPosition(dss::Fix32Vector3& pos, short dir)
{
    switch (getPartyState()) {
    case MOVE_NORMAL:
        setNextArray(pos, dir);
        moveNormalUpdate();
        break;
    case MOVE_TO_FIRST:
        setNextArray(pos, dir);
        moveToFirstUpdate();
        break;
    case MOVE_TO_PARALLEL:
        moveParallelUpdate();
        break;
    case MOVE_TO_FORMATION:
    case SET_FORMATION:
        formationMoveUpdate();
        break;
    case MOVE_MEMBER_JUMP:
        jumpMoveUpdate();
        break;
    }
    if (changeAlpha_ == 1) {
        status::g_Party.setDisplayMode();
        int drawCount = partyDraw_->countReal_;
        bool endFlag = true;
        for (int i = 0; i < drawCount; i++) {
            if (!isEqualNextPos(i) && partyAlphaFlag_[i] == START_ALPHA_CHANGE) {
                partyAlphaFlag_[i] = ALPHA_CHANGING;
            }
            if (partyAlphaFlag_[i] == ALPHA_CHANGING) {
                partyDraw_->addAlpha(i, 4);
            }
            if (partyDraw_->partyDispAlpha_[i] == 0x1f) {
                partyAlphaFlag_[i] = ALPHA_CHANGE_END;
            }
            if (partyAlphaFlag_[i] != ALPHA_CHANGE_END) {
                endFlag = false;
            }
        }
        if (endFlag == true) {
            changeAlpha_ = 0;
        }
    }
}

void twn::TownPartyAction::setAllPotition(dss::Fix32Vector3& pos)
{
    setAllMemberPos(pos, cmn::g_cmnPartyInfo.dirIdx_);
}

bool twn::TownPartyAction::isEqualNextPos(int index)
{
    bool ret = false;
    if (index == 0 || index > PARTY_MEMBER_MAX) {
        return false;
    }
    if (getMemberPos(index) == getMemberPrevPos(index)) {
        ret = true;
    }
    return ret;
}

void twn::TownPartyAction::setMemberJump(int index)
{
    setPartyState(MOVE_MEMBER_JUMP);
    partyMove_[index].setJumpMove((dss::Fix32Vector3&)getMemberPos(index), (dss::Fix32Vector3&)getMemberPos(index), 0x10);
}

void twn::TownPartyAction::setFormation(dss::Fix32Vector3& dirVec, short dirIdx, dss::Fix32 speed)
{
    TownStageManager* stage;
    formation_ = 1;
    int count = partyDraw_->countReal_;
    dss::Fix32Vector3 start[8];
    for (int i = 1; i < count; i++) {
        start[i] = getMemberPos(i);
    }
    int index = top_;
    arrayCount_ = MOVE_ARRAY_MAX;
    dss::Fix32Vector3 pos1;
    dss::Fix32Vector3 pos2;
    stage = TownStageManager::getSingleton();
    for (int i = 0; i < MOVE_ARRAY_MAX; i++) {
        int rate = i % 8;
        if (rate == 0) {
            pos1 = cmn::g_cmnPartyInfo.position_ + dirVec * i;
            pos2 = pos1 + dirVec * 8;
            pos1.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
            pos2.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
            stage->collSearchFloorPoly(pos1, dss::Fix32(g_TownPlayerActionInfo.walkCollR_), pos1);
            stage->collSearchFloorPoly(pos2, dss::Fix32(g_TownPlayerActionInfo.walkCollR_), pos2);
            pos1.vy -= dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
            pos2.vy -= dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
        }
        posArray_[index] = (pos2 * rate + pos1 * (8 - rate)) / 8;
        dirArray_[index] = dirIdx;
        distArray_[index] = memberSpeed_;
        index--;
        if (index < 0) {
            index = MOVE_ARRAY_MAX - 1;
        }
    }
    moveNormalUpdate();
    if (speed != 0L) {
        dss::Fix32Vector3 end;
        for (int i = 1; i < count; i++) {
            end = getMemberPos(i);
            partyMove_[i].setActionMove(start[i], end);
            partyMove_[i].setMoveSpeed(speed);
            setMemberPos(i, start[i]);
        }
        setPartyState(MOVE_TO_FORMATION);
    } else {
        setPartyState(SET_FORMATION);
    }
}

void twn::TownPartyAction::formationMoveUpdate()
{
    if (getPartyState() == SET_FORMATION) {
        setPartyState(MOVE_NORMAL);
        return;
    }
    int ret;
    int count = partyDraw_->countReal_;
    dss::Fix32Vector3 nowPos;
    dss::Fix32Vector3 nextPos;
    ret = true;
    for (int i = 1; i < count; i++) {
        nowPos = getMemberPos(i);
        nextPos = nowPos;
        partyMove_[i].execMove(nextPos);
        {
            dss::Fix32Vector3 dir = nextPos - nowPos;
            short idx = getMemberDir(i);
            TownActionCalculate::getIdxByVec(idx, dir);
            setMemberPos(i, nextPos);
            setMemberDir(i, idx);
        }
        if (partyMove_[i].moveUpdate() == false) {
            ret = false;
        } else {
            setMemberDir(i, partyData_[0].direction);
        }
    }
    if (ret == true) {
        setPartyState(MOVE_NORMAL);
    }
}

int twn::TownPartyAction::isFormationEnd()
{
    return getPartyState() == MOVE_NORMAL;
}

bool twn::TownPartyAction::getMoveFirstFlag()
{
    return getPartyState() == MOVE_TO_FIRST;
}

void twn::TownPartyAction::setMoveFirstFlag(bool flag)
{
    if (status::PartyStatusUtility::isSeparate() == true) {
        return;
    }
    if (flag == true) {
        setPartyState(MOVE_TO_FIRST);
    } else {
        setPartyState(MOVE_NORMAL);
    }
}

void twn::TownPartyAction::jumpMoveUpdate()
{
    int ret;
    int count = partyDraw_->countReal_;
    dss::Fix32Vector3 nowPos;
    dss::Fix32Vector3 nextPos;
    ret = true;
    for (int i = 0; i < count; i++) {
        if (partyMove_[i].moveType_ == 4) {
            nowPos = getMemberPos(i);
            nextPos = nowPos;
            partyMove_[i].execMove(nextPos);
            {
                dss::Fix32Vector3 dir = nextPos - nowPos;
                short idx = getMemberDir(i);
                TownActionCalculate::getIdxByVec(idx, dir);
                setMemberPos(i, nextPos);
                setMemberDir(i, idx);
            }
            if (partyMove_[i].moveUpdate() == false) {
                ret = false;
            }
        }
    }
    if (ret == true) {
        setPartyState(MOVE_NORMAL);
    }
}

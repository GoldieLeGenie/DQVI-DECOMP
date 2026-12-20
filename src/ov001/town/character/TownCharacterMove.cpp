#include "ov001/town/character/TownCharacterMove.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "main/dss/RandomGenerator.hpp"

#pragma thumb on

inline int twn::TownStageManager::getCrossPolyNo(dss::Fix32Vector3& pos0, dss::Fix32Vector3& pos1, dss::Fix32* length, bool flag)
{
    return stage_.collCrossCheckPoly(pos0, pos1, length, flag);
}

inline int twn::TownStageManager::characoterColl(dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos, dss::Fix32 rad, dss::Fix32Vector3* retVec, int flag)
{
    return coll_.characterColl(oldPos, newPos, rad, retVec, flag);
}

void twn::TownCharacterMove::setMoveArea(dss::Fix32Vector3 min, dss::Fix32Vector3 max, int speed)
{
    moveCounter_ = DssRand::rand(0x50);
    endMoveFrame_ = 0;
    startPos_ = min;
    targetPos_ = max;
    moveVec_.set(0, 0, 0);
    speed_.value = speed;
}

bool twn::TownCharacterMove::execAreaMove(dss::Fix32Vector3& pos, dss::Fix32Vector3& newPos, short& dir, int collCheck, int stageColl, int playerCheck)
{
    dss::Fix32 speed = speed_;
    newPos = pos;
    moveCounter_++;
    if (moveCounter_ >= 0x50) {
        moveCounter_ = 0;
    }
    dss::Fix32 Len((fx32)0x2800);
    if (moveCounter_ == 0) {
        unsigned char param = DssRand::rand(4);
        short idx = TownActionCalculate::getIdxByParam(param);
        dir = idx;
        dir_ = idx;
        moveVec_ = TownActionCalculate::getParamVec(param);
        if (collCheck) {
            endMoveFrame_ = 0x23;
            dss::Fix32Vector3 add;
            int rParam = param - 1;
            if (rParam < 0) {
                rParam = 3;
            }
            add = TownActionCalculate::getParamVec(rParam);
            dss::Fix32Vector3 pos1 = pos + add * dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
            dss::Fix32Vector3 pos2 = pos1 + moveVec_ * (speed * 0x28 + dss::Fix32(g_TownPlayerActionInfo.walkPreCollR_));
            pos1.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
            pos2.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
            dss::Fix32 retLen = Len;
            dss::Fix32 tempLen = Len;
            checkMoveColl(pos1, pos2, retLen, tempLen, speed);
            rParam = param + 1;
            if (rParam > 3) {
                rParam = 0;
            }
            add = TownActionCalculate::getParamVec(rParam);
            pos1 = pos + add * dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
            pos2 = pos1 + moveVec_ * (speed * 0x28 + dss::Fix32(g_TownPlayerActionInfo.walkPreCollR_));
            pos1.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
            pos2.vy += pos1.vy;
            checkMoveColl(pos1, pos2, retLen, tempLen, speed);
            pos1 = pos;
            pos2 = pos1 + moveVec_ * (speed * 0x28 + dss::Fix32(g_TownPlayerActionInfo.walkPreCollR_));
            pos1.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
            pos2.vy = pos1.vy;
            checkMoveColl(pos1, pos2, retLen, tempLen, speed);
        }
        moveVec_ *= speed;
    }
    dir = dir_;
    if (moveCounter_ >= 0x23) {
        return false;
    }
    dss::Fix32Vector3 oldPos = pos;
    dss::Fix32Vector3 nextPos = oldPos + moveVec_;
    if (startPos_.vx > nextPos.vx || startPos_.vz > nextPos.vz || targetPos_.vx < nextPos.vx || targetPos_.vz < nextPos.vz) {
        return false;
    }
    if (collCheck && moveCounter_ >= endMoveFrame_) {
        return false;
    }
    if (playerCheck) {
        dss::Fix32Vector3 vec1 = TownPlayerManager::getSingleton().getPosition() - nextPos;
        if (vec1.lengthsq() < dss::Fix32(g_TownPlayerActionInfo.normalNpcCollR_)) {
            dss::Fix32Vector3 vec2 = moveVec_;
            dss::Fix32 dot = vec1 * vec2;
            if (dot > dss::Fix32(0L)) {
                return false;
            }
        }
    }
    if (stageColl) {
        TownStageManager::getSingleton()->characoterColl(oldPos, nextPos, g_TownPlayerActionInfo.walkCollR_, &nextPos, 2);
    }
    newPos = nextPos;
    return true;
}

void twn::TownCharacterMove::checkMoveColl(dss::Fix32Vector3& pos1, dss::Fix32Vector3& pos2, dss::Fix32& ret, dss::Fix32& min, dss::Fix32 speed)
{
    dss::Fix32 temp = ret;
    if (TownStageManager::getSingleton()->getCrossPolyNo(pos1, pos2, &temp, true) != -1 && temp < min) {
        min = temp;
        ret = temp;
        if (ret <= dss::Fix32(g_TownPlayerActionInfo.walkPreCollR_)) {
            endMoveFrame_ = 0;
        } else {
            dss::Fix32 frame = (ret - dss::Fix32(g_TownPlayerActionInfo.walkPreCollR_)) / speed;
            endMoveFrame_ = frame.value / 0x1000;
        }
    }
}

void twn::TownCharacterMove::setEndlessRot(short rot)
{
    rotIdx_.vy = rot;
}

void twn::TownCharacterMove::execEndlessRot(short& rot)
{
    rot += rotIdx_.vy;
}

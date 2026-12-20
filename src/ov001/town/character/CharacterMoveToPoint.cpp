#include "ov001/town/character/CharacterExecute.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownMoveReserve.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownSystem.hpp"
#include "ov001/town/TownUpAndDown.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"

#pragma thumb on

const dss::Fix32 twn::CharacterMoveToPoint::PLAYER_TO_CHARA_LENGTH = dss::Fix32(0.8f) * dss::Fix32(0.8f) + dss::Fix32(300);

// unreferenced (dead-stripped by the linker): gives mwcc's object list the ROM .data order
char unusedCharacterMoveToPoint[8];

inline twn::TownSystemScript& twn::TownSystem::getScriptSystem()
{
    return *(TownSystemScript*)((char*)this + 0x7F4);
}

inline int twn::TownStageManager::characterColl(dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos, dss::Fix32 radius, dss::Fix32Vector3* retPos, int type)
{
    return coll_.characterColl(oldPos, newPos, radius, retPos, type);
}

void twn::CharacterMoveToPoint::moveExecute(TownCharacterData* data)
{
    dss::Fix32Vector3 pos = data->newPos_;
    dss::Fix32Vector3 newPos = pos;
    data->move_.execMove(newPos);
    int type = 0;
    if (data->flag_.flag_ & 0x200000) {
        type |= 1;
    }
    if (data->flag_.flag_ & 0x400000) {
        type |= 2;
    }
    if ((type & 1) || (type & 2)) {
        TownStageManager::getSingleton()->characterColl(pos, newPos, g_TownPlayerActionInfo.walkCollR_, &newPos, type);
    }
    if (data->flag_.check(8) == false) {
        data->rotIdx_ = data->targetRotIdx_;
    }
    data->newPos_ = newPos;
}

void twn::CharacterMoveToPoint::moveUpdate(TownCharacterData* data)
{
    if (data->moveFlag_.check(0x80) == true) {
        return;
    }
    if (data->flag_.flag_ & 0x4000) {
        g_TownMoveReserve.entry_[data->moveReserveNo_].state = 2;
    }
    if (data->move_.moveUpdate() == true) {
        if (data->flag_.check(0x4000000) == true) {
            data->position_ = data->newPos_;
            setNextMoveToParty(data);
            setMoveToPoint(data);
        } else {
            data->moveFlag_.remove(1);
        }
        if (data->flag_.check(0x2000000) == true) {
            g_TownUpAndDown.move_[data->upAndDownNo_].move(data->newPos_);
        }
    }
}

bool twn::CharacterMoveToPoint::isMove(TownCharacterData* data)
{
    if (data->moveFlag_.check(1) == false) {
        return false;
    }
    if (isSyncroStop(data) == true) {
        return false;
    }
    unsigned int flag = data->flag_.flag_;
    if (flag & 2) {
        if (flag & 0x4000) {
            data->moveFlag_.set(0x100);
        }
        return false;
    }
    return true;
}

bool twn::CharacterMoveToPoint::isHitPlayer(TownCharacterData* data)
{
    TownPlayerManager& manager = TownPlayerManager::getSingleton();
    if (manager.charaColl_ == 0) {
        return false;
    }
    if (data->flag_.check(0x100000) == false) {
        return false;
    }
    dss::Fix32Vector3 vec = manager.getPosition() - data->newPos_;
    vec.vy = 0L;
    if (vec.lengthsq() >= dss::Fix32(g_TownPlayerActionInfo.normalNpcCollR_)) {
        return false;
    }
    dss::Fix32Vector3 move = data->newPos_ - data->position_;
    move.vy = 0L;
    move.normalize();
    vec.normalize();
    dss::Fix32 dot = vec * move;
    if (dot.value <= 0x165) {
        return false;
    }
    data->newPos_ = data->position_;
    data->moveFlag_.set(0x80);
    return true;
}

bool twn::CharacterMoveToPoint::isEnd(TownCharacterData* data)
{
    return !data->moveFlag_.check(1);
}

void twn::CharacterMoveToPoint::cleanup(TownCharacterData* data)
{
    data->moveFlag_.remove(1);
}

bool twn::CharacterMoveToPoint::isSyncroStop(TownCharacterData* data)
{
    if (TownSystem::getSingleton().getScriptSystem().isEventLock() == true) {
        return false;
    }
    if (data->flag_.check(0x4000) == false) {
        return false;
    }
    if (data->moveReserveNo_ == -1) {
        return false;
    }
    g_TownMoveReserve.entry_[data->moveReserveNo_].position = data->newPos_;
    if (g_TownMoveReserve.entry_[data->moveReserveNo_].state == 1) {
        data->moveFlag_.set(0x80);
        return true;
    }
    return false;
}

void twn::CharacterMoveToPoint::setMoveToParty(TownCharacterData* data)
{
    data->flag_.set(0x4000000);
    int next = 0;
    switch (data->script_.num[0]) {
    case 0:
        data->flag_.remove(0x4000000);
        break;
    case 1:
        data->script_.node[2] = data->script_.node[1];
        data->script_.node[1].vz = data->script_.node[0].vz;
        next = 1;
        break;
    case 2:
        data->script_.node[2] = data->script_.node[1];
        data->script_.node[1].vx = data->script_.node[0].vx;
        next = 1;
        break;
    default:
        data->flag_.remove(0x4000000);
        break;
    }
    if (next == 1) {
        dss::Fix32 len1 = (data->script_.node[1] - data->script_.node[0]).length();
        dss::Fix32 len2 = (data->script_.node[2] - data->script_.node[1]).length();
        int frame = data->script_.frame;
        data->script_.num[1] = (len2 / (len1 + len2)).value * frame / 4096;
        data->script_.frame = (len1 / (len1 + len2)).value * frame / 4096;
    }
}

void twn::CharacterMoveToPoint::setNextMoveToParty(TownCharacterData* data)
{
    data->script_.node[1] = data->script_.node[2];
    data->script_.node[0] = data->position_;
    data->script_.frame = data->script_.num[1];
    data->script_.counter = 0;
    data->flag_.remove(0x4000000);
}

void twn::CharacterMoveToPoint::setMoveToPoint(TownCharacterData* data)
{
    if (data->flag_.check(0x2000000) == true) {
        if (data->script_.num[3] != 0) {
            data->script_.node[1] += g_TownUpAndDown.move_[data->upAndDownNo_].origin_ - data->script_.node[0];
        }
        data->script_.node[0] = g_TownUpAndDown.move_[data->upAndDownNo_].origin_;
    }
    data->move_.setActionMove(data->script_.node[0], data->script_.node[1]);
    data->move_.setMoveFrame(data->script_.frame);
    short idx = data->dir_;
    dss::Fix32Vector3 vec = data->script_.node[1] - data->script_.node[0];
    TownActionCalculate::getIdxByVec(idx, vec);
    data->moveFlag_.set(1);
    data->targetRotIdx_ = idx;
}

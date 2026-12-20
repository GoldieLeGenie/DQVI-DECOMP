#include "ov001/town/character/CharacterExecute.hpp"
#include "ov001/town/character/TownCharacterBase.hpp"
#include "ov001/town/TownSystem.hpp"

#pragma thumb on

int twn::TownCharacterBase::areaCheck_;

inline twn::TownSystemScript& twn::TownSystem::getScriptSystem()
{
    return *(TownSystemScript*)((char*)this + 0x7F4);
}

void twn::CharacterMoveRandom::moveExecute(TownCharacterData* data)
{
    dss::Fix32Vector3 pos = data->newPos_;
    dss::Fix32Vector3 newPos = pos;
    short dir = data->rotIdx_;
    int collCheck = 0;
    int stageColl = 0;
    int playerCheck = 0;
    dss::Flag flag = data->flag_;
    if (flag.check(0x200000)) {
        collCheck = 1;
    }
    if (flag.check(0x400000)) {
        stageColl = 1;
    }
    if ((TownCharacterBase::areaCheck_ == 1 && flag.check(1) == true) || TownCharacterBase::areaCheck_ == 0) {
        playerCheck = 1;
    }
    if (data->move_.execAreaMove(pos, newPos, dir, collCheck, stageColl, playerCheck) == true) {
        data->newPos_ = newPos;
        if (!(data->flag_.flag_ & 8)) {
            data->rotIdx_ = dir;
        }
    } else if (data->flag_.flag_ & 0x800000) {
        data->moveFlag_.set(0x40);
    }
}

void twn::CharacterMoveRandom::moveUpdate(TownCharacterData* data)
{
}

bool twn::CharacterMoveRandom::isMove(TownCharacterData* data)
{
    if (TownSystem::getSingleton().getScriptSystem().isEventLock() == true) {
        return false;
    }
    return true;
}

bool twn::CharacterMoveRandom::isEnd(TownCharacterData* data)
{
    return false;
}

void twn::CharacterMoveRandom::cleanup(TownCharacterData* data)
{
}

void twn::CharacterMoveRandom::setMoveRandom(dss::Fix32Vector3 min, dss::Fix32Vector3 max, dss::Fix32 speed, TownCharacterData* data)
{
    data->move_.setMoveArea(min, max, speed.value);
}

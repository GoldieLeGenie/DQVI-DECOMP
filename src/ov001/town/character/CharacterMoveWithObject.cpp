#include "ov001/town/character/CharacterExecute.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownStageManager.hpp"

#pragma thumb on

void twn::CharacterMoveWithObject::moveExecute(TownCharacterData* data)
{
    dss::Fix32Vector3 pos = data->newPos_;
    dss::Fix32Vector3 objPos = TownStageManager::getSingleton()->getMapUidPos(data->mapUid_);
    objPos += data->objectOffset_;
    data->newPos_ = objPos;
    if (data->flag_.flag_ & 0x1000) {
        short idx = data->rotIdx_;
        dss::Fix32Vector3 vec = objPos - pos;
        TownActionCalculate::getIdxByVec(idx, vec);
        data->rotIdx_ = idx;
    } else if (data->flag_.flag_ & 0x2000) {
        data->rotIdx_ = TownStageManager::getSingleton()->getMapUidRot(data->mapUid_).vy.value;
    }
}

void twn::CharacterMoveWithObject::moveUpdate(TownCharacterData* data)
{
}

bool twn::CharacterMoveWithObject::isMove(TownCharacterData* data)
{
    return true;
}

bool twn::CharacterMoveWithObject::isEnd(TownCharacterData* data)
{
    return false;
}

void twn::CharacterMoveWithObject::cleanup(TownCharacterData* data)
{
    data->moveFlag_.remove(0x20);
}

void twn::CharacterMoveWithObject::setMoveWithObject(int uid, dss::Fix32Vector3& offset, int type, TownCharacterData* data)
{
    data->flag_.remove(0x1000);
    data->flag_.remove(0x2000);
    data->mapUid_ = uid;
    data->objectOffset_ = offset;
    data->moveFlag_.set(0x20);
    switch (type) {
    case 0:
        data->flag_.set(0x1000);
        break;
    case 1:
        data->flag_.set(0x2000);
        break;
    case 2:
        data->flag_.remove(0x1000);
        data->flag_.remove(0x2000);
        break;
    }
}

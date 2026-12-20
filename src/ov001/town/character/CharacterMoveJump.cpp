#include "ov001/town/character/CharacterExecute.hpp"

#pragma thumb on

void twn::CharacterMoveJump::moveExecute(TownCharacterData* data)
{
    dss::Fix32Vector3 pos = data->newPos_;
    data->move_.execMove(pos);
    data->newPos_ = pos;
}

void twn::CharacterMoveJump::moveUpdate(TownCharacterData* data)
{
    if (data->move_.moveUpdate() == true) {
        data->moveFlag_.remove(4);
        data->script_.isEnd = 1;
    }
}

bool twn::CharacterMoveJump::isMove(TownCharacterData* data)
{
    return true;
}

bool twn::CharacterMoveJump::isEnd(TownCharacterData* data)
{
    if (data->moveFlag_.flag_ & 4) {
        return false;
    }
    return true;
}

void twn::CharacterMoveJump::cleanup(TownCharacterData* data)
{
    data->moveFlag_.remove(4);
}

void twn::CharacterMoveJump::setJumpMove(dss::Fix32Vector3 target, int frame, TownCharacterData* data)
{
    data->moveFlag_.set(4);
    data->move_.setJumpMove(data->position_, target, frame);
    data->script_.isEnd = 0;
}

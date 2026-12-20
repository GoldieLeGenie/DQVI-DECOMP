#include "ov001/town/character/CharacterExecute.hpp"

#pragma thumb on

bool twn::CharacterMoveBase::isHitPlayer(TownCharacterData* data)
{
    return false;
}

void twn::CharacterMoveBase::settingToCharaColl(TownCharacterData* data, int type, dss::Fix32 len, int no)
{
    data->newPos_ = data->position_;
    data->moveFlag_.set(0x40);
    data->moveFlag_.set(0x80);
}

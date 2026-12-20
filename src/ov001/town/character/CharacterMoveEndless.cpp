#include "ov001/town/character/CharacterExecute.hpp"
#include "ov001/town/TownUpAndDown.hpp"

#pragma thumb on

void twn::CharacterMoveEndless::setup(TownCharacterData* data)
{
    data->flag_.set(0x2000000);
}

void twn::CharacterMoveEndless::execute(TownCharacterData* data)
{
    int add = 0;
    if ((data->moveFlag_.flag_ & 0x20) || (data->moveFlag_.flag_ & 1)) {
        add = 1;
    }
    dss::Fix32Vector3 pos = data->newPos_;
    if (data->upAndDownNo_ != -1) {
        pos = g_TownUpAndDown.move_[data->upAndDownNo_].execute(pos, add);
        if (g_TownUpAndDown.move_[data->upAndDownNo_].frame_ == 0) {
            data->upAndDownNo_ = -1;
            data->flag_.remove(0x2000000);
        }
    }
    data->newPos_ = pos;
}

bool twn::CharacterMoveEndless::isEnd(TownCharacterData* data)
{
    if (data->flag_.flag_ & 0x2000000) {
        return false;
    }
    return true;
}

void twn::CharacterMoveEndless::cleanup(TownCharacterData* data)
{
    data->flag_.remove(0x2000000);
    g_TownUpAndDown.move_[data->upAndDownNo_].initialize();
    data->upAndDownNo_ = -1;
}

void twn::CharacterMoveEndless::setUpAndDown(dss::Fix32Vector3& offset, int frame, TownCharacterData* data)
{
    data->flag_.set(0x2000000);
    dss::Fix32Vector3 pos = data->position_;
    offset = pos + offset;
    data->upAndDownNo_ = g_TownUpAndDown.add(pos, offset, frame);
}

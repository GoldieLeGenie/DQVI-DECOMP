#pragma ipa file
#include "ov001/town/character/CharacterExecute.hpp"

#pragma thumb on

void twn::CharacterRotNormal::setup(TownCharacterData* data)
{
    data->flag_.set(0x10);
}

void twn::CharacterRotNormal::execute(TownCharacterData* data)
{
    if (data->flag_.check(0x10) == true) {
        dss::Vector3<short> rot;
        rot.vy = data->rotIdx_;
        data->move_.execRot(rot);
        data->rotIdx_ = rot.vy;
        if (data->move_.rotUpdate() == true) {
            data->flag_.remove(0x10);
        }
    }
}

bool twn::CharacterRotNormal::isEnd(TownCharacterData* data)
{
    if (data->flag_.flag_ & 0x10) {
        return false;
    }
    return true;
}

void twn::CharacterRotNormal::cleanup(TownCharacterData* data)
{
    data->flag_.remove(0x10);
}

void twn::CharacterRotNormal::setRotFrame(int frame, short idx, int type, int flag, TownCharacterData* data)
{
    data->flag_.set(0x10);
    dss::Vector3<short> start(0, data->dir_, 0);
    if (type == 0) {
        idx = -idx;
    }
    dss::Vector3<short> add(0, idx, 0);
    data->move_.setSimpleRot(start, add, frame);
    if (flag == 1) {
        data->flag_.set(0x400);
    }
}

void twn::CharacterRotNormal::setSimpleRot(short idx, int frame, int type, TownCharacterData* data)
{
    data->flag_.set(0x10);
    dss::Vector3<short> start;
    dss::Vector3<short> target;
    start.set(0, 0, 0);
    target.set(0, 0, 0);
    start.vy = data->dir_;
    target.vy = idx;
    data->move_.setActionRot(start, target);
    data->move_.setRotFrame(frame, type);
}

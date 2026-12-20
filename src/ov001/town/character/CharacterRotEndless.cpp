#include "ov001/town/character/CharacterExecute.hpp"

#pragma thumb on

void twn::CharacterRotEndless::setup(TownCharacterData* data)
{
    data->flag_.set(0x1000000);
}

void twn::CharacterRotEndless::execute(TownCharacterData* data)
{
    short dir = data->rotIdx_;
    data->move_.execEndlessRot(dir);
    data->rotIdx_ = dir;
}

bool twn::CharacterRotEndless::isEnd(TownCharacterData* data)
{
    return false;
}

void twn::CharacterRotEndless::cleanup(TownCharacterData* data)
{
    data->flag_.remove(0x1000000);
}

void twn::CharacterRotEndless::setRotEndless(short speed, TownCharacterData* data)
{
    data->move_.setEndlessRot(speed);
    data->flag_.set(0x1000000);
}

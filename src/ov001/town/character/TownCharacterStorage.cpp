#pragma ipa file
#include "ov001/town/character/TownCharacterStorage.hpp"

#pragma thumb on

twn::TownCharacterStorage::TownCharacterStorage()
{
}

twn::TownCharacterStorage::~TownCharacterStorage()
{
}

void twn::TownCharacterStorage::initialize()
{
    characterCount_ = 0;
    monsterCount_ = 0;
    modelCount_ = 0;
}

void twn::TownCharacterStorage::terminate()
{
}

twn::TownCharacterDrawBase* twn::TownCharacterStorage::getContainer(int type)
{
    switch (type) {
    case STORAGE_CHARACTER_NORMAL:
        characterCount_++;
        for (int i = 0; i < CHARACTER_MAX; i++) {
            if (normal_[i].enable_ == 0) {
                return &normal_[i];
            }
        }
        break;
    case STORAGE_CHARACTER_SPRITE:
        monsterCount_++;
        for (int i = 0; i < SPRITE_MAX; i++) {
            if (monster_[i].enable_ == 0) {
                return &monster_[i];
            }
        }
        break;
    case STORAGE_CHARACTER_MODEL:
        modelCount_++;
        for (int i = 0; i < MODEL_MAX; i++) {
            if (model_[i].enable_ == 0) {
                return &model_[i];
            }
        }
        break;
    }
    return 0;
}

void twn::TownCharacterStorage::restoreContainer(int type)
{
    switch (type) {
    case STORAGE_CHARACTER_NORMAL:
        characterCount_--;
        break;
    case STORAGE_CHARACTER_SPRITE:
        monsterCount_--;
        break;
    case STORAGE_CHARACTER_MODEL:
        modelCount_--;
        break;
    }
}

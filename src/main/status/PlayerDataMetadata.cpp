#include "main/status/PlayerData.hpp"
#include "main/leveldata/CharacterInitData.hpp"
#include "main/text/TextHook.hpp"
#pragma always_inline off

inline dq6::level::CharacterInitData* dq6::level::CharacterInitData::getRecord(int index)
{
    return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline char dq6::level::CharacterInitData::getCharacter()
{
    return (byte_1 & 0x0e) >> 1;
}

THUMB int status::PlayerData::getCgIndex()
{
    return dq6::level::CharacterInitData::getRecord(kindIndex_)->CGNumber;
}

THUMB int status::PlayerData::getIconIndex()
{
    return dq6::level::CharacterInitData::getRecord(kindIndex_)->icon;
}

THUMB int status::PlayerData::getEquipAttrIndex()
{
    return dq6::level::CharacterInitData::getRecord(kindIndex_)->equipment;
}

THUMB int status::PlayerData::getCharacterKind()
{
    return dq6::level::CharacterInitData::getRecord(kindIndex_)->getCharacter();
}

THUMB unsigned char status::PlayerData::getLevelMax()
{
    return dq6::level::CharacterInitData::getRecord(kindIndex_)->mostLv;
}

THUMB unsigned short status::PlayerData::getActionMonsterIndex()
{
    return dq6::level::CharacterInitData::getRecord(kindIndex_)->actionMonsterID;
}

THUMB unsigned short status::PlayerData::getJob()
{
    return dq6::level::CharacterInitData::getRecord(kindIndex_)->job;
}

THUMB unsigned short status::PlayerData::getMonsterIndex()
{
    return dq6::level::CharacterInitData::getRecord(kindIndex_)->monsterID;
}

THUMB unsigned short status::PlayerData::getSexId()
{
    int sex = UserExtractWordHook::getPlayerSex(index_);
    if (sex == 0) return 0x10f;
    if (sex == 1) return 0x110;
    return 0x10f;
}

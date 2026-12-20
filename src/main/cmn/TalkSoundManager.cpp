#include "main/cmn/TalkSoundManager.hpp"
#include "main/leveldata/CharaData.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/PartyStatus.hpp"
#include "ov001/town/TownCharacterManager.hpp"

#pragma thumb on

inline unsigned short dq6::level::CharaData::getIndex()
{
    return index;
}

inline dq6::level::CharaData* dq6::level::CharaData::getRecord(int index)
{
    return (CharaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline int status::HaveStatus::getPlayerIndex() const
{
    return playerIndex_;
}

inline unsigned int ExcelBinaryData::getRecordCount()
{
    return record_;
}

inline unsigned int dq6::level::CharaData::getArraySize()
{
    return binary_.getRecordCount();
}

inline twn::TownCharacterBase& TownCharacterManager::getCharacterData(int index)
{
    return *(twn::TownCharacterBase*)((char*)this + 4 + index * 0x108);
}

inline bool TownCharacterManager::checkVoice(int index)
{
    return getCharacterData(index).checkVoice();
}

inline int TownCharacterManager::getVoice(int index)
{
    return getCharacterData(index).getVoice();
}

inline int dq6::level::CharaData::getVoice()
{
    return (voiceFlag & 6) >> 1;
}

cmn::TalkSoundManager cmn::g_talkSound;

void cmn::TalkSoundManager::setup()
{
    index_ = 0;
    orderDataCount_ = 0;
    charaNo_ = 0;
    for (int i = 0; i < MESSAGE_COUNT; i++) {
        orderSound_[i] = 0x39;
    }
}

void cmn::TalkSoundManager::setVoice(int charaNo)
{
    charaNo_ = charaNo;
}

void cmn::TalkSoundManager::setMessageSound(int count, int character)
{
    int sound[MESSAGE_COUNT];

    ui_MsgSndSet(getDefaultMessageSound());
    if (orderDataCount_ > 0) {
        for (int i = 0; i < count; i++) {
            int order = getOrderMessageSound();
            if (order != 0x39) {
                sound[i] = order;
            } else {
                sound[i] = 0x39;
                ui_MsgSndSet(sound);
                return;
            }
        }
        sound[count] = 0x39;
        ui_MsgSndSet(sound);
    } else if (character != -1) {
        if (TownCharacterManager::getSingleton()->checkVoice(character) == true) {
            ui_MsgSndSet(TownCharacterManager::getSingleton()->getVoice(character));
        }
    }
}

int cmn::TalkSoundManager::getOrderMessageSound()
{
    int sound = 0x39;
    if (index_ < orderDataCount_) {
        sound = orderSound_[index_];
        index_++;
        if (index_ >= orderDataCount_) {
            index_ = 0;
            orderDataCount_ = 0;
        }
    }
    return sound;
}

int cmn::TalkSoundManager::getDefaultMessageSound()
{
    int sound = 0x30;
    int count = dq6::level::CharaData::getArraySize();
    for (int i = 0; i < count; i++) {
        dq6::level::CharaData* data = dq6::level::CharaData::getRecord(i);
        if (charaNo_ == data->getIndex()) {
            switch (data->getVoice()) {
            case 1:
                sound = 0x31;
                break;
            case 2:
                sound = 0x32;
                break;
            case 3:
                sound = 0x33;
                break;
            }
            break;
        }
    }
    return sound;
}

void cmn::TalkSoundManager::setOrderMessage(int sound)
{
    orderSound_[orderDataCount_] = sound;
    orderDataCount_++;
}

int cmn::TalkSoundManager::getCharacterVoice(int character)
{
    int charaNo = charaNo_;
    charaNo_ = TownCharacterManager::getSingleton()->getCharaIndex(character);
    int sound = getDefaultMessageSound();
    charaNo_ = charaNo;
    return sound;
}

int cmn::TalkSoundManager::getPlayerVoice(int index)
{
    status::g_Party.setDisplayMode();
    int charaNo = charaNo_;
    charaNo_ = index;
    int sound = getDefaultMessageSound();
    charaNo_ = charaNo;
    return sound;
}

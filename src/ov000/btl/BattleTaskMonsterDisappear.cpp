#pragma ipa file
#include "ov000/btl/BattleTaskMonsterDisappear.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/btl/Encount.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

btl::BattleTaskMonsterDisappear btl::g_BattleTaskMonsterDisappear;

inline int btl::Encount::getMonsterIndex(int group) { return monsterIndex_[group]; }
inline int btl::Encount::getMonsterCount(int group) { return monsterCount_[group]; }

void btl::BattleTaskMonsterDisappear00::initialize()
{
    int type = 0;
    int first = 0;
    for (int i = 0; i < 4; i++) {
        int monster = Encount::getSingleton()->getMonsterIndex(i);
        int count = Encount::getSingleton()->getMonsterCount(i);
        if (count != 0) {
            if (i == 0) {
                if (count == 1) {
                    type = 0;
                    TextAPI::setMACRO0(0xd, 0x60000000, monster);
                    first = monster;
                } else {
                    type = 1;
                    TextAPI::setMACRO0(0xd, 0x60000000, monster);
                    first = monster;
                }
            }
            if (i > 0) {
                if (first != monster) {
                    type = 2;
                    TextAPI::setMACRO0(0xd, 0x60000000, monster);
                } else {
                    type = 1;
                    TextAPI::setMACRO0(0xd, 0x60000000, monster);
                }
            }
        }
    }
    int message;
    switch (type) {
    case 0:
        message = 0xc3931;
        break;
    case 1:
        message = 0xc3933;
        break;
    case 2:
        TextAPI::setMACRO0(0xd, 0x60000000, 0x100);
        message = 0xc3935;
        break;
    default:
        TextAPI::setMACRO0(0xd, 0x60000000, 0x100);
        message = 0xc3935;
        break;
    }
    BattleAutoFeed::setCursor();
    BattleMessage::setMessageBattleEnd(message, 0, 0, 0, true);
    BattleAutoFeed::setMessageSend();
    if (nextMessage_ == 0) {
        BattleAutoFeed::setDisableCursor(true);
    } else {
        BattleAutoFeed::setDisableCursor(false);
    }
}

int btl::BattleTaskMonsterDisappear00::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleTaskMonsterDisappear::initialize_user()
{
    resister(0, &task00_);
    task00_.nextMessage_ = nextMessage_;
}

void btl::BattleTaskMonsterDisappear::terminate_user()
{
}

int btl::BattleTaskMonsterDisappear::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

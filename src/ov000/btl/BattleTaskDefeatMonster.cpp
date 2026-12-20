#pragma ipa file
#include "ov000/btl/BattleTaskVictory.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/btl/Encount.hpp"
#include "main/status/DeadMonsterCollection.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

inline int btl::Encount::getMonsterIndex(int group) { return monsterIndex_[group]; }

void btl::BattleTaskVictory00::initialize()
{
    int message = 0;
    if ((status::DeadMonsterCollection::getSingleton()->callMonsterInfo_ & 0xffff0000) == 0x40000) {
        TextAPI::setMACRO0(0xd, 0x60000000, status::DeadMonsterCollection::getSingleton()->callMonsterInfo_ & 0xffff);
        message = 0xc392b;
    } else if ((status::DeadMonsterCollection::getSingleton()->callMonsterInfo_ & 0xffff0000) == 0x10000) {
        TextAPI::setMACRO0(0xd, 0x60000000, status::DeadMonsterCollection::getSingleton()->callMonsterInfo_ & 0xffff);
        message = 0xc392d;
    } else if ((status::DeadMonsterCollection::getSingleton()->callMonsterInfo_ & 0xffff0000) == 0x20000) {
        TextAPI::setMACRO0(0xd, 0x60000000, 0x100);
        message = 0xc392f;
    }
    bool boss = false;
    for (int i = 0; i < 4; i++) {
        if (Encount::getSingleton()->getMonsterIndex(i) == 0xee) {
            boss = true;
        }
        if (Encount::getSingleton()->getMonsterIndex(i) == 0xef) {
            boss = true;
        }
        if (Encount::getSingleton()->getMonsterIndex(i) == 0xf0) {
            boss = true;
        }
        if (Encount::getSingleton()->getMonsterIndex(i) == 0xf1) {
            boss = true;
        }
        if (Encount::getSingleton()->getMonsterIndex(i) == 0xf2) {
            boss = true;
        }
        if (Encount::getSingleton()->getMonsterIndex(i) == 0xf3) {
            boss = true;
        }
    }
    if (boss) {
        TextAPI::setMACRO0(0xd, 0x60000000, 0xee);
        message = 0xc392b;
    }
    BattleMessage::setMessageBattleEnd(message, 0, 0, 0, true);
    BattleAutoFeed::setMessageSend();
    if (nextMessage_ == 0) {
        BattleAutoFeed::setDisableCursor(true);
    } else {
        BattleAutoFeed::setDisableCursor(false);
    }
}

int btl::BattleTaskVictory00::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleTaskDefeatMonster::initialize_user()
{
    resister(0, &victory00_);
    victory00_.nextMessage_ = nextMessage_;
}

void btl::BattleTaskDefeatMonster::terminate_user()
{
}

int btl::BattleTaskDefeatMonster::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

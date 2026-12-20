#pragma ipa file
#include "ov000/btl/BattleTaskEncount.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/btl/Encount.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

inline int btl::Encount::getMonsterIndex(int group) { return monsterIndex_[group]; }
inline int btl::Encount::getMonsterCount(int group) { return monsterCount_[group]; }

btl::BattleTaskEncount btl::g_BattleTaskEncount;

void btl::BattleTaskEncount00::initialize()
{
    Encount* encount = Encount::getSingleton();
    BattleMessage::openEncountMessage();
    for (int i = 0; i < 4; i++) {
        int index = Encount::getSingleton()->getMonsterIndex(i);
        int count = Encount::getSingleton()->getMonsterCount(i);
        if (count != 0) {
            TextAPI::setMACRO0(0xd, 0x60000000, index);
            if (count == 1) {
                BattleMessage::addEncountMessage(0xc38ea);
            } else {
                BattleMessage::addEncountMessage(0xc38ee);
            }
        }
    }
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setMessage();
    BattleAutoFeed::setEncountMessage();
}

int btl::BattleTaskEncount00::isEnd()
{
    if (BattleAutoFeed::isEndEncountMessage()) {
        return true;
    }
    return false;
}

void btl::BattleTaskEncount::initialize_user()
{
    resister(0, &encount00_);
}

void btl::BattleTaskEncount::terminate_user()
{
}

int btl::BattleTaskEncount::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

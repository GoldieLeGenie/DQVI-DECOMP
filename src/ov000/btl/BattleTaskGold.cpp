#pragma ipa file
#pragma thumb on
#include "ov000/btl/BattleTaskGold.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PartyStatusJobUtility.hpp"
#include "main/text/TextAPI.hpp"

btl::BattleTaskGold btl::g_BattleTaskGold;

void btl::BattleTaskGold00::initialize()
{
    int gold = status::g_Party.getBattleGold();
    if (gold != 0) {
        TextAPI::setMACRO0(0x32, 0xf0000000, gold);
        BattleMessage::setMessageBattleEnd(0xc3954, 0, 0, 0, true);
        BattleAutoFeed::setMessageSend();
        if (status::g_Monster.getDropItem() == 0) {
            BattleAutoFeed::setDisableCursor(true);
        }
    }
    if (nextMessage_ == 0) {
        BattleAutoFeed::setDisableCursor(true);
    } else {
        BattleAutoFeed::setDisableCursor(false);
    }
}

int btl::BattleTaskGold00::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleTaskGold01::initialize()
{
    if (gold_ != 0) {
        TextAPI::setMACRO0(0x10a, 0xf0000000, gold_);
        TextAPI::setMACRO0(0x12, 0x50000000, player_);
        BattleMessage::setMessageBattleEnd(0xc3957, 0, 0, 0, true);
        BattleAutoFeed::setMessageSend();
        if (status::g_Monster.getDropItem() == 0) {
            BattleAutoFeed::setDisableCursor(true);
        }
    }
    if (nextMessage_ == 0) {
        BattleAutoFeed::setDisableCursor(true);
    } else {
        BattleAutoFeed::setDisableCursor(false);
    }
}

int btl::BattleTaskGold01::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleTaskGold::initialize_user()
{
    status::g_Party.reflectBattleGold();
    int index = 0;
    resister(index, &gold00_);
    gold00_.nextMessage_ = 1;
    index++;
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    int last = 0;
    for (int i = 0; i < count; i++) {
        int gold = status::PartyStatusJobUtility::getJobGold(i, status::g_Party.getBattleGold());
        if (gold != 0) {
            status::g_Party.addGold(gold);
            resister(index, &gold01_[i]);
            gold01_[i].nextMessage_ = 1;
            gold01_[i].gold_ = gold;
            index++;
            gold01_[i].player_ = status::g_Party.getPlayerIndex(i);
            last = i;
        }
    }
    gold01_[last].nextMessage_ = 0;
    if (index == 1) {
        gold00_.nextMessage_ = nextMessage_;
    } else {
        gold01_[index - 2].nextMessage_ = nextMessage_;
    }
}

void btl::BattleTaskGold::terminate_user()
{
    status::g_Party.battleGold_ = 0;
}

int btl::BattleTaskGold::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

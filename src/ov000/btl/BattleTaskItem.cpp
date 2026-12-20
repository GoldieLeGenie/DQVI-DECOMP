#pragma ipa file
#pragma thumb on
#include "ov000/btl/BattleTaskVictory.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/text/TextAPI.hpp"

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline int status::HaveStatus::getPlayerIndex() const { return playerIndex_; }
inline int status::HaveStatusInfo::getPlayerIndex() const { return haveStatus_.getPlayerIndex(); }

void btl::BattleExecItem00::initialize()
{
    TextAPI::setMACRO0(0x12, 0x60000000, monster_);
    TextAPI::setMACRO0(0xa, 0x40000000, item_);
    BattleMessage::setMessageBattleEnd(0xc395a, 0, 0, 0, true);
    BattleAutoFeed::setMessageSend();
    int book = status::g_BattleResult.getMonsterBookIndex(monster_);
    if (book != -1) {
        status::g_BattleResult.addMonsterItemCount(book);
    }
}

int btl::BattleExecItem00::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleExecItem01::initialize()
{
    status::PlayerStatus& leader = status::g_Party.getPlayerStatus(status::PartyStatusUtility::getLeaderIndex());
    BattleMessage::setMessageBattleEnd(0xc395c, 0, 0, 0, true);
    BattleAutoFeed::setMessageSend();
    SoundManager::playSe(0x13a, 0);
}

int btl::BattleExecItem01::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleExecItem02::initialize()
{
    TextAPI::setMACRO0(0xa, 0x40000000, item_);
    BattleMessage::setMessageBattleEnd(0xc395e, 0, 0, 0, true);
    BattleAutoFeed::setMessageSend();
    if (item_ == 0xed && status::g_Story.isMedalFlag()) {
        BattleAutoFeed::setDisableCursor(true);
    }
}

int btl::BattleExecItem02::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleExecItem03::initialize()
{
    if (item_ == 0xed) {
        status::g_Party.addPlayerMedalCoin(1);
        if (!status::g_Story.isMedalFlag()) {
            BattleMessage::setMessageBattleEnd(0xc396a, 0, 0, 0, true);
        }
        status::g_Story.setMedalFlag(true);
        BattleAutoFeed::setMessageSend();
        if (nextMessage_ == 0) {
            BattleAutoFeed::setDisableLastCursor(true);
        } else {
            BattleAutoFeed::setDisableLastCursor(false);
        }
        return;
    }
    int player = status::PartyStatusUtility::giveItem(item_);
    if (player != -1) {
        TextAPI::setMACRO0(0x12, 0x50000000, status::g_Party.getPlayerStatus(player).getHaveStatusInfo().getPlayerIndex());
        TextAPI::setMACRO0(0xa, 0x40000000, item_);
        BattleMessage::setMessageBattleEnd(0xc3961, 0, 0, 0, true);
    } else {
        TextAPI::setMACRO0(0xa, 0x40000000, item_);
        BattleMessage::setMessageBattleEnd(0xc3964, 0, 0, 0, true);
    }
    BattleAutoFeed::setMessageSend();
    if (nextMessage_ == 0) {
        BattleAutoFeed::setDisableCursor(true);
    } else {
        BattleAutoFeed::setDisableCursor(false);
    }
}

int btl::BattleExecItem03::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleTaskItem::initialize_user()
{
    int item = status::g_Monster.getDropItem();
    if (item != 0) {
        resister(0, &item00_);
        item00_.monster_ = status::g_Monster.getDropItemMonster();
        item00_.item_ = item;
        resister(1, &item01_);
        resister(2, &item02_);
        item02_.item_ = item;
        resister(3, &item03_);
        item03_.item_ = item;
    }
    item03_.nextMessage_ = nextMessage_;
}

void btl::BattleTaskItem::terminate_user()
{
}

int btl::BattleTaskItem::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

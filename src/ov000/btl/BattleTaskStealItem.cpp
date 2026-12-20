#pragma ipa file
#include "ov000/btl/BattleTaskStealItem.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PartyStatusJobUtility.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline int status::HaveStatus::getPlayerIndex() const { return playerIndex_; }
inline int status::HaveStatusInfo::getPlayerIndex() const { return haveStatus_.getPlayerIndex(); }

void btl::BattleExecStealItem::initialize()
{
    TextAPI::setMACRO0(0x12, 0x50000000, playerIndex_);
    TextAPI::setMACRO0(0xa, 0x40000000, itemIndex_);
    BattleMessage::setMessageBattleEnd(0xc3967, 0, 0, 0, true);
    BattleAutoFeed::setMessageSend();
    int book = status::g_BattleResult.getMonsterBookIndex(status::PartyStatusJobUtility::getJobStealMonsterIndex());
    if (book != -1) {
        status::g_BattleResult.addMonsterItemCount(book);
    }
    if (nextMessage_ == 0) {
        BattleAutoFeed::setDisableCursor(true);
    } else {
        BattleAutoFeed::setDisableCursor(false);
    }
}

int btl::BattleExecStealItem::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleExecStealItem01::initialize()
{
    if (itemIndex_ == 0xed) {
        status::g_Party.addPlayerMedalCoin(1);
        if (!status::g_Story.isMedalFlag()) {
            BattleMessage::setMessageBattleEnd(0xc396a, 0, 0, 0, true);
        }
        status::g_Story.setMedalFlag(true);
        BattleAutoFeed::setMessageSend();
    } else {
        int player = status::PartyStatusUtility::giveItemToPlayer(itemIndex_, playerIndex_);
        if (player == -1) {
            TextAPI::setMACRO0(0xa, 0x40000000, itemIndex_);
            BattleMessage::setMessageBattleEnd(0xc3964, 0, 0, 0, true);
        } else {
            TextAPI::setMACRO0(0x12, 0x50000000, status::g_Party.getPlayerStatus(player).getHaveStatusInfo().getPlayerIndex());
            TextAPI::setMACRO0(0xa, 0x40000000, itemIndex_);
            BattleMessage::setMessageBattleEnd(0xc3961, 0, 0, 0, true);
        }
        BattleAutoFeed::setMessageSend();
    }
    if (nextMessage_ == 0) {
        BattleAutoFeed::setDisableCursor(true);
    } else {
        BattleAutoFeed::setDisableCursor(false);
    }
}

int btl::BattleExecStealItem01::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleTaskStealItem::initialize_user()
{
    if (status::PartyStatusJobUtility::isJobSteal()) {
        resister(0, &exec_);
        exec_.nextMessage_ = nextMessage_;
        int item = status::PartyStatusJobUtility::getJobStealItemIndex();
        exec_.itemIndex_ = item;
        int player = status::PartyStatusJobUtility::getJobStealPlayerIndex();
        exec_.playerIndex_ = player;
        exec_.nextMessage_ = 1;
        resister(1, &exec01_);
        exec01_.nextMessage_ = nextMessage_;
        exec01_.itemIndex_ = item;
        exec01_.playerIndex_ = player;
    }
}

void btl::BattleTaskStealItem::terminate_user()
{
}

int btl::BattleTaskStealItem::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

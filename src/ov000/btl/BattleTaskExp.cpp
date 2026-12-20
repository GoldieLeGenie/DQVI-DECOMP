#pragma ipa file
#include "ov000/btl/BattleTaskExp.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

btl::BattleTaskExp btl::g_BattleTaskExp;

void btl::BattleTaskGetExp::initialize()
{
    TextAPI::setMACRO0(0x2f, 0xf0000000, status::g_Party.getBattleExp());
    BattleMessage::setMessageBattleEnd(0xc393d, 0, 0, 0, true);
    BattleAutoFeed::setMessageSend();
    if (nextMessage_ == 0) {
        BattleAutoFeed::setDisableCursor(true);
    } else {
        BattleAutoFeed::setDisableCursor(false);
    }
}

int btl::BattleTaskGetExp::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleTaskExp::initialize_user()
{
    resister(0, &getExp_);
    getExp_.nextMessage_ = nextMessage_;
}

void btl::BattleTaskExp::terminate_user()
{
    status::g_Party.battleExp_ = 0;
}

int btl::BattleTaskExp::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

#pragma ipa file
#include "ov000/btl/BattleTaskDemolition.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/PartyStatus.hpp"

#pragma thumb on

btl::BattleTaskDemolition btl::g_BattleTaskDemolition;

void btl::BattleTaskDemolition00::initialize()
{
    status::g_Party.setBattleMode();
    if (status::g_Party.getCount() == 1) {
        BattleMessage::setMessageBattleEnd(0xc3924, 0, 0, 0, true);
    } else if (status::g_Party.getCarriageOutAliveCount() != 0) {
        BattleMessage::setMessageBattleEnd(0xc3ef3, 0, 0, 0, true);
    } else {
        BattleMessage::setMessageBattleEnd(0xc3927, 0, 0, 0, true);
    }
    BattleAutoFeed::setMessageSend();
    BattleAutoFeed::setDisableCursor(true);
    BattleAutoFeed::disableAutoFeed();
}

int btl::BattleTaskDemolition00::isEnd()
{
    if (BattleAutoFeed::isEndMessageSend()) {
        return true;
    }
    return false;
}

void btl::BattleTaskDemolition::initialize_user()
{
    resister(0, &task00_);
}

void btl::BattleTaskDemolition::terminate_user()
{
    BattleAutoFeed::setMessageSpeed();
}

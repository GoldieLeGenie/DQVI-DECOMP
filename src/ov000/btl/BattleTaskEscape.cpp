#pragma ipa file
#include "ov000/btl/BattleTaskEscape.hpp"
#include "ov000/btl/BattleActorManager.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/PartyStatus.hpp"

#pragma thumb on

btl::BattleTaskEscape btl::g_BattleTaskEscape;

void btl::BattleTaskEscape00::initialize()
{
    status::PlayerStatus& leader = status::g_Party.getPlayerStatus(status::PartyStatusUtility::getLeaderIndex());
    status::g_Party.setBattleMode();
    int count = 0;
    int partyCount = status::g_Party.getCount();
    for (int i = 0; i < partyCount; i++) {
        if (!status::g_Party.isInsideCarriage(i)) {
            count++;
        }
    }
    if (BattleActorManager::getSingleton()->escapeSuccess_ != 0) {
        if (count == 1) {
            BattleMessage::setMessage(0xc3b83, 0, 0, 0, true);
        } else {
            BattleMessage::setMessage(0xc3b88, 0, 0, 0, true);
        }
        BattleAutoFeed::setCursor();
        BattleAutoFeed::setMessageSend();
        BattleAutoFeed::setDisableCursor(true);
    } else {
        if (count == 1) {
            BattleMessage::setMessage(0xc3b83, 0xc3b86, 0, 0, true);
        } else {
            BattleMessage::setMessage(0xc3b88, 0xc3b86, 0, 0, true);
        }
        BattleAutoFeed::setCursor();
        BattleAutoFeed::setMessageSend();
        BattleAutoFeed::setDisableCursor(true);
    }
    SoundManager::playSe(0x198, 0);
}

int btl::BattleTaskEscape00::isEnd()
{
    if (BattleAutoFeed::isEndMessage()) {
        return true;
    }
    return false;
}

void btl::BattleTaskEscape::initialize_user()
{
    resister(0, &task00_);
}

void btl::BattleTaskEscape::terminate_user()
{
}

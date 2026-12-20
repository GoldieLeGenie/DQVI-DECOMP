#pragma ipa file
#pragma thumb on
#include "ov000/btl/BattleTaskReorder.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/text/TextAPI.hpp"


// a hero, a friend or a friend monster
static inline bool isPlayer(status::PlayerStatus& player)
{
    bool flag = false;
    unsigned char type = (unsigned char)player.haveStatusInfo_.haveStatus_.playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}

btl::BattleTaskReorder btl::g_BattleTaskReorder;

void btl::BattleTaskReorder00::initialize()
{
    TextAPI::setMACRO0(1, 0x50000000, playerIndex_);
    BattleMessage::setMessage(0xc3922, 0, 0, 0, true);
    BattleAutoFeed::setMessage();
}

int btl::BattleTaskReorder00::isEnd()
{
    if (BattleAutoFeed::isEndMessage()) {
        return true;
    }
    return false;
}

void btl::BattleTaskReorder01::initialize()
{
    TextAPI::setMACRO0(1, 0x50000000, playerIndex_);
    BattleMessage::setMessage(0xc3922, 0, 0, 0, true);
    BattleAutoFeed::setMessage();
}

int btl::BattleTaskReorder01::isEnd()
{
    if (BattleAutoFeed::isEndMessage()) {
        return true;
    }
    return false;
}

void btl::BattleTaskReorder02::initialize()
{
    TextAPI::setMACRO0(1, 0x50000000, playerIndex_);
    BattleMessage::setMessage(0xc3922, 0, 0, 0, true);
    BattleAutoFeed::setMessage();
}

int btl::BattleTaskReorder02::isEnd()
{
    if (BattleAutoFeed::isEndMessage()) {
        return true;
    }
    return false;
}

void btl::BattleTaskReorder03::initialize()
{
    TextAPI::setMACRO0(1, 0x50000000, playerIndex_);
    BattleMessage::setMessage(0xc3922, 0, 0, 0, true);
    BattleAutoFeed::setMessage();
}

int btl::BattleTaskReorder03::isEnd()
{
    if (BattleAutoFeed::isEndMessage()) {
        return true;
    }
    return false;
}

void btl::BattleTaskReorder::initialize_user()
{
    status::PartyStatusUtility::forceReorderBattle();
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    int index = 0;
    for (int i = 0; i < count; i++) {
        if (!isPlayer(status::g_Party.getPlayerStatus(i))) {
            continue;
        }
        if (index == 0 && !status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() &&
            !status::g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
            resister(index, &reorder00_);
            index++;
            reorder00_.playerIndex_ = status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_;
        } else if (index == 1 && !status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() &&
            !status::g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
            resister(index, &reorder01_);
            index++;
            reorder01_.playerIndex_ = status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_;
        } else if (index == 2 && !status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() &&
            !status::g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
            resister(index, &reorder02_);
            index++;
            reorder02_.playerIndex_ = status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_;
        } else if (index == 3 && !status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() &&
            !status::g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
            resister(index, &reorder03_);
            index++;
            reorder03_.playerIndex_ = status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_;
        }
    }
}

void btl::BattleTaskReorder::terminate_user()
{
}

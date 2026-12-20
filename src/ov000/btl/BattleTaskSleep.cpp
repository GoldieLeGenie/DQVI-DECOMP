#pragma ipa file
#include "ov000/btl/BattleTaskSleep.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/status/PartyStatusJobUtility.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline status::StatusChange& status::HaveStatusInfo::getStatusChange() { return statusChange_; }

void btl::BattleTaskSleep00::initialize()
{
    int index = status::g_Monster.getMonsterStatus(monster_).characterIndex_;
    if (status::g_Monster.isSingled(index)) {
        TextAPI::setMACRO0(0xd, 0x60000000, index);
    } else {
        status::MonsterStatus& status = status::g_Monster.getMonsterStatus(monster_);
        TextAPI::setMACRO0(0xd, 0x60000000, index, status.sortIndex_);
    }
    BattleMessage::openEncountMessage();
    BattleMessage::addEncountMessage(0xc3eed);
    BattleAutoFeed::setMessageSend();
    BattleAutoFeed::setCursor();
    BattleAutoFeed::setMessage();
    BattleAutoFeed::setEncountMessage();
    if (nextMessage_ == 0) {
        BattleAutoFeed::setDisableCursor(true);
    } else {
        BattleAutoFeed::setDisableCursor(false);
    }
}

int btl::BattleTaskSleep00::isEnd()
{
    if (BattleAutoFeed::isEndEncountMessage()) {
        return true;
    }
    return false;
}

void btl::BattleTaskSleep::initialize_user()
{
    int monster = DssRand::rand(status::g_Monster.getCount());
    if (!status::g_Monster.getMonsterStatus(monster).getHaveStatusInfo().getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI) &&
        !status::g_Monster.getMonsterStatus(monster).getHaveStatusInfo().getStatusChange().isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHOKANTA) &&
        status::PartyStatusJobUtility::isJobSleep()) {
        status::g_Monster.getMonsterStatus(monster).getHaveStatusInfo().getStatusChange().setup(dq6::level::ActionParam::ACTIONTYPE_NEMURI, false);
        resister(0, &sleep00_);
        sleep00_.monster_ = monster;
        sleep00_.nextMessage_ = nextMessage_;
    }
}

void btl::BattleTaskSleep::terminate_user()
{
}

int btl::BattleTaskSleep::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

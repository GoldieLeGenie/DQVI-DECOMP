#pragma ipa file
#include "ov000/btl/BattleRoundEnd.hpp"
#include "ov000/btl/BattleActorMacro.hpp"
#include "ov000/btl/BattleActorManager.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/ActionMessageSplit.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline status::StatusChange& status::HaveStatusInfo::getStatusChange() { return statusChange_; }
inline int status::HaveStatus::getPlayerIndex() const { return playerIndex_; }
inline int status::HaveStatusInfo::getPlayerIndex() const { return haveStatus_.getPlayerIndex(); }

void btl::BattleRoundEndRecoveryTask::initialize()
{
    status::g_Party.getPlayerStatus(playerIndex_).recoveryRoundEnd();
    TextAPI::setMACRO0(1, 0x50000000, status::g_Party.getPlayerStatus(playerIndex_).getHaveStatusInfo().getPlayerIndex());
    BattleMessage::setMessage(0xc3ca5, 0, 0, 0, true);
    SoundManager::playSe(0x1f5, 0);
}

int btl::BattleRoundEndRecoveryTask::isEnd()
{
    if (BattleAutoFeed::isEndExecuteMessage()) {
        return true;
    }
    return false;
}

void btl::BattleRoundEndRecovery::initialize_user()
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    int index = 0;
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.isInsideCarriage(i) &&
            !status::g_Party.getPlayerStatus(i).getHaveStatusInfo().isDeath() &&
            status::g_Party.getPlayerStatus(i).isEnableRecoveryRoundEnd()) {
            resister(index, &task_[index]);
            task_[index].playerIndex_ = i;
            index++;
        }
    }
}

void btl::BattleRoundEndRecovery::terminate_user()
{
}

void btl::BattleRoundEndAstoron::initialize()
{
    status::g_Party.setBattleModeCarriageOutside();
    int count = status::g_Party.getCount();
    int message = 0;
    int actor = 0;
    for (int i = 0; i < count; i++) {
        status::PlayerStatus* player = &status::g_Party.getPlayerStatus(i);
        status::StatusChange* change = &player->getHaveStatusInfo().getStatusChange();
        if (change->isRelease(dq6::level::ActionParam::ACTIONTYPE_ASTORON)) {
            if (message == 0) {
                message = change->getReleaseMessage(dq6::level::ActionParam::ACTIONTYPE_ASTORON);
                message = status::ActionMessageSplit::getSplitMessage(&status::g_Party.getPlayerStatus(0), &status::g_Party.getPlayerStatus(0), 0, message);
                actor = i;
            }
            change->cleanup(dq6::level::ActionParam::ACTIONTYPE_ASTORON);
        }
    }
    if (message != 0) {
        BattleActorMacro::setMacroActor(&status::g_Party.getPlayerStatus(actor), 0x2b);
        TextAPI::setMACRO0(0x19, 0x70000000, 0x2b);
        BattleMessage::setMessage(message, 0, 0, 0, true);
    }
}

int btl::BattleRoundEndAstoron::isEnd()
{
    if (BattleAutoFeed::isEndExecuteMessage()) {
        return true;
    }
    return false;
}

bool btl::BattleRoundEndAstoron::isEnable()
{
    int release = 0;
    status::g_Party.setBattleModeCarriageOutside();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i).getHaveStatusInfo().getStatusChange().isRelease(dq6::level::ActionParam::ACTIONTYPE_ASTORON)) {
            release++;
        }
        status::PlayerStatus& player = status::g_Party.getPlayerStatus(i);
        if (!player.getHaveStatusInfo().isDeath()) {
            player.getHaveStatusInfo().setConditionAliveAction(true);
        } else {
            player.getHaveStatusInfo().setConditionAliveAction(false);
        }
    }
    if (release == 0) {
        return false;
    }
    return true;
}

void btl::BattleRoundEnd::initialize_user()
{
    status::PartyStatusUtility::execOfRoundInCarriage();
    BattleActorManager::getSingleton()->execEndOfRound();
    if (astoron_.isEnable()) {
        resister(0, &astoron_);
    }
}

void btl::BattleRoundEnd::terminate_user()
{
}

int btl::BattleRoundEnd::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

int btl::BattleRoundEndRecovery::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

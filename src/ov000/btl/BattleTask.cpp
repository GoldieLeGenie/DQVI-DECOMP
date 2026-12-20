#pragma ipa file
#include "ov000/btl/BattleTask.hpp"
#include "ov000/btl/BattleActorManager.hpp"
#include "ov000/btl/BattleMonster.hpp"
#include "ov000/btl/BattleRoot.hpp"
#include "ov000/btl/BattleStage.hpp"
#include "ov000/btl/BattleTaskDemolition.hpp"
#include "ov000/btl/BattleTaskEscape.hpp"
#include "ov000/btl/BattleTaskManager.hpp"
#include "ov000/btl/BattleTaskReorder.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "main/btl/BattleScriptManager.hpp"
#include "main/btl/Encount.hpp"
#include "main/global/Global.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/script/ScriptSystem.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/UseActionFlag.hpp"

#pragma thumb on

inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index) { return monsters_[index]; }
inline bool btl::BattleActorManager::isEscape() { return escape_; }
inline bool btl::BattleActorManager::isEscapeSuccess() { return escapeSuccess_; }

namespace btl {
    static int playerDemolitionFlag;
    static int timeReverseBgm;
}

void btl::EncountTask::initialize()
{
    count_ = 0;
}

void btl::EncountTask::terminate()
{
}

void btl::EncountTask::execute()
{
    if (count_ >= 3) {
        taskManager_.setNextTask(7);
    }
    count_++;
}

void btl::FirstReorderTask::initialize()
{
}

void btl::FirstReorderTask::terminate()
{
}

void btl::FirstReorderTask::execute()
{
    if (status::PartyStatusUtility::getAliveCountOutsideCarriagePlayerOnly() == 0) {
        taskManager_.setNextTaskWithSleep(10);
        return;
    }
    taskManager_.setNextTask(4);
}

void btl::CommandTask::initialize()
{
    if (!status::PartyStatusUtility::isPartyActionEnable()) {
        taskManager_.setNextTask(4);
        return;
    }
    if (status::g_SlimeArenaData.arenaBattle_) {
        taskManager_.setNextTask(4);
        return;
    }
    MenuAPI::openBattleMenu();
}

void btl::CommandTask::terminate()
{
}

void btl::CommandTask::execute()
{
    if (status::PartyStatusUtility::getAliveWithoutSpazzCountOutsideCarriagePlayerOnly() == 0) {
        taskManager_.setNextTaskWithSleep(10);
        return;
    }
    if (!status::PartyStatusUtility::isPartyActionEnable()) {
        taskManager_.setNextTask(4);
        return;
    }
    if (MenuAPI::isFinishMenu()) {
        if (BattleActorManager::getSingleton()->isEscape()) {
            taskManager_.setNextTask(15);
            return;
        }
        if (!status::g_SlimeArenaData.arenaBattle_ || taskManager_.getNextTask() != 8) {
            taskManager_.setNextTask(4);
        }
    }
}

void btl::RoundTask::initialize()
{
    MenuAPI::openBattleStatusBar();
    if (status::PartyStatusUtility::getAliveWithoutSpazzCountOutsideCarriagePlayerOnly() == 0) {
        taskManager_.setNextTaskWithSleep(10);
    }
    waitFlag_ = false;
    round_.clear();
}

void btl::RoundTask::terminate()
{
    MenuAPI::closeBattleStatusBar();
}

void btl::RoundTask::execute()
{
    playerDemolitionFlag = false;
    if (!round_.execute()) {
        playerDemolitionFlag = false;
        taskManager_.setNextTask(5);
        if (BattleActorManager::getSingleton()->isBattleEnd(false)) {
            playerDemolitionFlag = false;
            taskManager_.setNextTask(5);
        }
    }
    if (round_.isTurnEnd()) {
        if (status::UseActionFlag::unk_40_) {
            round_.clear();
            status::UseActionFlag::unk_40_ = false;
            taskManager_.setNextTask(13);
            return;
        }
        if (waitFlag_) {
            taskManager_.setNextTaskWithSleep(19);
            waitFlag_ = false;
            return;
        }
        if (status::PartyStatusUtility::isDemolition()) {
            playerDemolitionFlag = true;
            taskManager_.setNextTask(5);
            SequentialTaskManager* round = &round_;
            round->terminate_user();
            return;
        }
        if (status::PartyStatusUtility::getAliveWithoutSpazzCountOutsideCarriagePlayerOnly() == 0) {
            taskManager_.setNextTaskWithSleep(10);
        }
    }
}

void btl::RoundEndTask::initialize()
{
}

void btl::RoundEndTask::terminate()
{
}

void btl::RoundEndTask::execute()
{
    if (BattleActorManager::getSingleton()->isBattleEnd(playerDemolitionFlag)) {
        gBattleScriptManager.checkScriptBattleResult();
        if (status::g_BattleResult.playerDemolition_) {
            if (status::g_BattleResult.isDisablePlayerDemolition()) {
                taskManager_.setNextTask(8);
                return;
            }
            taskManager_.setNextTask(11);
            return;
        }
        taskManager_.setNextTask(6);
        return;
    }
    if (status::PartyStatusUtility::isPartyActionEnable()) {
        taskManager_.setNextTask(3);
        return;
    }
    taskManager_.setNextTask(4);
}

void btl::StartTask::initialize()
{
    startTask_.clear();
}

void btl::StartTask::terminate()
{
    BattleActorManager::getSingleton()->setMonsterLeave();
}

void btl::StartTask::execute()
{
    if (!startTask_.execute()) {
        if (BattleActorManager::getSingleton()->getFirstAttack() == FirstAttackMonster) {
            taskManager_.setNextTask(4);
            return;
        }
        taskManager_.setNextTask(3);
    }
}

void btl::BattleEndTask::initialize()
{
    SoundManager::battleStop();
    SoundManager::playSe(0x199, 0);
    BattleActorManager::getSingleton()->execEndOfBattleStatusChangeRelease();
}

void btl::BattleEndTask::terminate()
{
}

void btl::BattleEndTask::execute()
{
    if (!finishTask_.execute()) {
        taskManager_.setNextTask(8);
    }
}

void btl::ExitTask::initialize()
{
    BattleActorManager::getSingleton()->execEndOfBattle();
}

void btl::ExitTask::terminate()
{
    if (status::g_BattleResult.playerVictory_) {
        g_Global.endBattle(false);
    } else if (status::g_BattleResult.playerDemolition_) {
        if (status::g_BattleResult.isDisablePlayerDemolition()) {
            g_Global.endBattle(false);
        } else {
            SoundManager::stopBgmForce(0);
            g_Global.endBattle(true);
        }
    } else {
        g_Global.endBattle(false);
    }
    SoundManager::finalFormBGM_ = 0;
}

void btl::ExitTask::execute()
{
    taskManager_.setNextTask(9);
}

void btl::ExitWaitTask::initialize()
{
    BattleActorManager::getSingleton()->setEscape(false);
}

void btl::ExitWaitTask::terminate()
{
}

void btl::ExitWaitTask::execute()
{
}

void btl::PartyReorderTask::initialize()
{
}

void btl::PartyReorderTask::terminate()
{
}

void btl::PartyReorderTask::execute()
{
    if (!g_BattleTaskReorder.execute()) {
        taskManager_.wakeup();
        if (taskManager_.getCurrentTask() == 3) {
            MenuAPI::openBattleMenu();
        }
    }
}

void btl::DemolitionTask::initialize()
{
    SoundManager::battleStop();
}

void btl::DemolitionTask::terminate()
{
}

void btl::DemolitionTask::execute()
{
    if (!g_BattleTaskDemolition.execute()) {
        taskManager_.setNextTask(8);
    }
}

void btl::TimeReverseTask::initialize()
{
    timeReverseBgm = SoundManager::bgmIndex_;
    SoundManager::battleStop();
    int count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        int ctrl = status::g_Monster.getMonsterStatus(i).haveStatusInfo_.drawCtrlId_;
        if (ctrl != -1) {
            BattleMonsterDraw2::getSingleton().getMonster(ctrl).startAnimation(0, 0x1f);
        }
    }
    count_ = 0;
}

void btl::TimeReverseTask::terminate()
{
    SoundManager::battlePlay(timeReverseBgm);
}

void btl::TimeReverseTask::execute()
{
    if (++count_ > 30) {
        taskManager_.setNextTask(14);
    }
}

void btl::TimeReverseEndTask::initialize()
{
}

void btl::TimeReverseEndTask::terminate()
{
    BattleRoot::getSingleton()->cleanupMonster();
    BattleRoot::getSingleton()->restore();
    BattleRoot::getSingleton()->setupMonster();
    BattleActorManager::getSingleton()->initializeBattle();
    ScriptSystem::getSingleton()->reload("battle");
    BattleStage::getSingleton()->setMapUidFadeIn(0x7d00);
    SoundManager::battleChange(Encount::getSingleton()->encountData_.sound_);
}

void btl::TimeReverseEndTask::execute()
{
    taskManager_.setNextTask(7);
}

void btl::EscapeTask::initialize()
{
}

void btl::EscapeTask::terminate()
{
}

void btl::EscapeTask::execute()
{
    if (!g_BattleTaskEscape.execute()) {
        if (BattleActorManager::getSingleton()->isEscapeSuccess()) {
            taskManager_.setNextTask(8);
            return;
        }
        taskManager_.setNextTask(4);
    }
}

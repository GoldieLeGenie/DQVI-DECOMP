#pragma ipa file
#pragma thumb on
#include "ov000/btl/BattleRoot.hpp"
#include "ov000/btl/BattleActorManager.hpp"
#include "ov000/btl/BattleMonsterMask.hpp"
#include "ov000/btl/BattleTaskManager.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "ov018/menu/BattleMenu.hpp"
#include "main/btl/Encount.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/object/GameMonster.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/status/DeadMonsterCollection.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PartyStatusJobUtility.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/status/UseActionFlag.hpp"

namespace dss {
    template <typename T> T max(T a, T b)
    {
        return (a > b) ? a : b;
    }

    template <typename T> T min(T a, T b)
    {
        return (a < b) ? a : b;
    }

    template <typename T> T clamp(T a, T b, T c)
    {
        return min(max(a, b), c);
    }
}

inline int btl::Encount::getMonsterIndex(int group) { return monsterIndex_[group]; }
inline int btl::Encount::getMonsterCount(int group) { return monsterCount_[group]; }
inline void btl::Encount::setMonsterIndex(int group, int index) { monsterIndex_[group] = index; }
inline void btl::Encount::setMonsterCount(int group, int count) { monsterCount_[group] = count; }
inline void btl::BattleActorManager::setDisableEscapeFlag(int flag) { disableEscapeFlag_ = flag; }
inline void status::BattleResult::setPlayerVictory(bool flag) { playerVictory_ = flag; }
inline void status::BattleResult::setBattleTurnCount(int count)
{
    battleTurnCount_ = count;
    battleTurnCount_ = dss::clamp<unsigned int>(battleTurnCount_, 0, 0xffffff);
}

RandomTaskManager btl::taskManager_;

btl::BattleRoot::BattleRoot()
{
}

btl::BattleRoot::~BattleRoot()
{
}

btl::BattleRoot* btl::BattleRoot::getSingleton()
{
    static BattleRoot m_singleton;
    return &m_singleton;
}

void btl::BattleRoot::initialize()
{
    status::HaveAction::setBattleMode();
    setupBattle();
    updateDebugHook();
    executeStop_ = 0;
    battleEnd_ = 0;
}

void btl::BattleRoot::terminate()
{
    cleanupBattle();
}

void btl::BattleRoot::execute()
{
    if (executeStop_ == 0) {
        taskManager_.run();
        if (battleEnd_ != 0) {
            taskManager_.setNextTask(8);
            battleEnd_ = 0;
        }
        updateDebugHook();
    }
}

void btl::BattleRoot::draw()
{
}

void btl::BattleRoot::setupBattle()
{
    backupPartyStatus_ = (status::PartyStatus*)allocAppHeap(&g_MainHeap, sizeof(status::PartyStatus), 0x20);
    BattleActorManager::getSingleton()->initializeBattle();
    eventEncount_ = Encount::getSingleton()->encountData_.eventEncount_;
    int escapeDisable = Encount::getSingleton()->encountData_.escapeDisable_;
    BattleActorManager::getSingleton()->setDisableEscapeFlag(escapeDisable);
    Encount::getSingleton()->setupEncount();
    setupMonster();
    taskManager_.initialize();
    taskManager_.registerTask(1, &encountTask_);
    taskManager_.registerTask(3, &commandTask_);
    taskManager_.registerTask(4, &roundTask_);
    taskManager_.registerTask(5, &roundEndTask_);
    taskManager_.registerTask(6, &battleEndTask_);
    taskManager_.registerTask(7, &startTask_);
    taskManager_.registerTask(8, &exitTask_);
    taskManager_.registerTask(9, &exitWaitTask_);
    taskManager_.registerTask(10, &partyReorderTask_);
    taskManager_.registerTask(11, &demolitionTask_);
    taskManager_.registerTask(13, &timeReverseTask_);
    taskManager_.registerTask(14, &timeReverseEndTask_);
    taskManager_.registerTask(15, &escapeTask_);
    taskManager_.registerTask(17, &firstReorderTask_);
    taskManager_.setNextTask(1);
    BattleMenuPlayerControl::getSingleton()->resetTargetGroup();
    BattleMenuPlayerControl::getSingleton()->resetPlayerCommand();
    BattleMenuPlayerControl::getSingleton()->allClear();
    BattleMenuPlayerControl::getSingleton()->activeChara_ = -1;
    BattleMonsterMask::getSingleton()->setup();
}

void btl::BattleRoot::cleanupBattle()
{
    cleanupMonster();
    status::PartyStatusUtility::recoveryBattleEnd();
    if (status::g_BattleResult.playerDemolition_) {
        if (status::g_BattleResult.isDisablePlayerDemolition()) {
            status::PartyStatusUtility::recoveryDisableDemolition();
            status::g_BattleResult.playerDemolitionMessage_ = true;
            status::g_BattleResult.setDisablePlayerDemolition(false);
            status::g_Party.getPlayerStatus(0).haveStatusInfo_.revival();
        } else if (status::g_SlimeArenaData.arenaBattle_) {
            status::g_Party.getPlayerStatusForPlayerIndex(status::g_SlimeArenaData.playerIndex_).haveStatusInfo_.setHp(1);
        } else {
            status::PartyStatusUtility::recoveryDemolition();
        }
    } else {
        status::PartyStatusUtility::recoveryBattleEnd();
    }
    status::g_BattleResult.setDisablePlayerDemolition(false);
    freeAppHeap(&g_MainHeap, backupPartyStatus_);
}

void btl::BattleRoot::setupMonster()
{
    store();
    status::DeadMonsterCollection::getSingleton()->initialize();
    BattleMenuPlayerControl::getSingleton()->resetPlayerCommand();
    status::StatusChange::StaticClear();
    status::g_Monster.clear();
    status::g_Monster.initializeSortIndex();
    BattleMonsterDraw2::getSingleton().setup();
    int monsterIndex[4] = { 0, 0, 0, 0 };
    int monsterCount[4] = { 0, 0, 0, 0 };
    for (int i = 0; i < 4; i++) {
        monsterIndex[i] = Encount::getSingleton()->getMonsterIndex(i);
        monsterCount[i] = Encount::getSingleton()->getMonsterCount(i);
    }
    if (!eventEncount_) {
        int count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            short hpMax = status::g_Monster.getMonsterStatus(i).haveStatusInfo_.getHpMax();
            short rate = DssRand::rand(25) + 76;
            short hp = hpMax * rate / 100;
            if (hp == 0) {
                hp = 1;
            }
            status::g_Monster.getMonsterStatus(i).haveStatusInfo_.setHp(hp);
        }
    }
    {
        int count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            if (status::g_Monster.getMonsterStatus(i).characterIndex_ == 0x20) {
                status::g_Monster.getMonsterStatus(i).haveStatusInfo_.setMp(3);
            }
        }
    }
    {
        int count = status::g_Monster.getCount();
        for (int i = 0; i < count; i++) {
            status::g_Monster.getMonsterStatus(i).haveBattleStatus_.setStartStatus();
        }
    }
    {
        status::g_Party.setBattleMode();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            int flag = status::PartyStatusUtility::noDamageForMonster_;
            status::g_Party.getPlayerStatus(i).haveStatusInfo_.noDamage_ = flag;
        }
    }
    status::g_Monster.setNoDamageEnable(status::PartyStatusUtility::noDamage_);
    Encount* encount = Encount::getSingleton();
    BattleActorManager::getSingleton()->setEventBattle(eventEncount_, encount->tileId_);
    status::UseActionFlag::eventBattle_ = eventEncount_;
    status::BaseActionStatus::eventBattle_ = eventEncount_;
    status::PartyStatusJobUtility::eventBattle_ = eventEncount_;
    status::PartyStatusUtility::startBattle();
    int playerBonus = status::PartyStatusJobUtility::getJobFirstAttack();
    int monsterBonus = 0;
    if (status::StatusChange::statusSinobiasi_.isEnable()) {
        monsterBonus = 8;
    }
    Encount::getSingleton()->encountData_.setupFirstAttack(playerBonus, monsterBonus);
    BattleActorManager::getSingleton()->setFirstAttack(Encount::getSingleton()->getFirstAttack());
    if (eventEncount_ && status::g_BattleResult.firstAttack_ != 1) {
        BattleActorManager::getSingleton()->setFirstAttack(FirstAttackNone);
    }
    status::g_Party.battleExp_ = 0;
    status::g_Party.battleGold_ = 0;
    status::g_BattleResult.setPlayerVictory(false);
    status::g_BattleResult.playerDemolition_ = false;
    status::g_BattleResult.setBattleTurnCount(0);
    BattleActorManager::getSingleton()->execStartOfBattle();
    status::DeadMonsterCollection::getSingleton()->clearBeatMonsterData();
    status::g_Monster.setBossMonster(0xee);
    status::g_Monster.setBossMonster(0xef);
    status::g_Monster.setBossMonster(0xf0);
    status::g_Monster.setBossMonster(0xf1);
}

void btl::BattleRoot::cleanupMonster()
{
    BattleActorManager::getSingleton()->execEndOfBattle();
    BattleActorManager::getSingleton()->execLastOfBattle();
    status::UseActionFlag::clear();
    status::g_BattleResult.setDisablePlayerDemolition(false);
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::g_Party.getPlayerStatus(i).haveStatusInfo_.noDamage_ = false;
    }
    BattleMonsterDraw2::getSingleton().cleanup();
    status::g_Monster.clear();
    GameMonster::clearGameMonsterData();
}

void btl::BattleRoot::store()
{
    dss::memcpy(backupPartyStatus_, &status::g_Party, sizeof(status::PartyStatus));
    for (int i = 0; i < status::PlayerDataAll::PLAYER_ALL_MAX; i++) {
        backupPlayerFlag_[i] = status::PlayerDataAll::playerFlag_[i].flag_;
    }
    dss::memcpy(&backupGlobalFlag_, &g_AreaFlag, sizeof(status::GameFlag));
    dss::memcpy(&backupAreaFlag_, &g_LocalFlag, sizeof(status::GameFlag));
    dss::memcpy(&backupLocalFlag_, &g_GlobalFlag, sizeof(status::GameFlag));
    dss::memcpy(&backupBattleResult_, &status::g_BattleResult, sizeof(status::BattleResult));
    for (int i = 0; i < 4; i++) {
        backupMonsterIndex_[i] = Encount::getSingleton()->monsterIndex_[i];
        backupMonsterCount_[i] = Encount::getSingleton()->monsterCount_[i];
    }
}

void btl::BattleRoot::restore()
{
    dss::memcpy(&status::g_Party, backupPartyStatus_, sizeof(status::PartyStatus));
    for (int i = 0; i < status::PlayerDataAll::PLAYER_ALL_MAX; i++) {
        status::PlayerDataAll::playerFlag_[i].flag_ = backupPlayerFlag_[i];
    }
    dss::memcpy(&g_AreaFlag, &backupGlobalFlag_, sizeof(status::GameFlag));
    dss::memcpy(&g_LocalFlag, &backupAreaFlag_, sizeof(status::GameFlag));
    dss::memcpy(&g_GlobalFlag, &backupLocalFlag_, sizeof(status::GameFlag));
    dss::memcpy(&status::g_BattleResult, &backupBattleResult_, sizeof(status::BattleResult));
    for (int i = 0; i < 4; i++) {
        Encount::getSingleton()->setMonsterIndex(i, backupMonsterIndex_[i]);
        Encount::getSingleton()->setMonsterCount(i, backupMonsterCount_[i]);
    }
}

void btl::BattleRoot::setExecuteStop(int flag)
{
    executeStop_ = flag;
}

bool btl::BattleRoot::isRoundEnd()
{
    if (BattleActorManager::getSingleton()->isBattleEnd(false) && status::g_BattleResult.playerDemolition_) {
        return false;
    }
    if (taskManager_.checkTask(5)) {
        return true;
    }
    return false;
}

bool btl::BattleRoot::isMenuEnd()
{
    if (taskManager_.checkTask(4) && taskManager_.getPreviousTask() == 3) {
        return true;
    }
    return false;
}

bool btl::BattleRoot::isEncountMenuEnd()
{
    if (taskManager_.getPreviousTask() == 7) {
        return true;
    }
    return false;
}

bool btl::BattleRoot::isBattleStart()
{
    if (taskManager_.getPreviousTask() == 1) {
        return true;
    }
    return false;
}

void btl::BattleRoot::setBattleEnd()
{
    battleEnd_ = true;
}

bool btl::BattleRoot::isUseItem(int itemIndex)
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i).getSelectCommand() == 3 &&
            itemIndex == status::g_Party.getPlayerStatus(i).selectItemIndex_) {
            status::g_MenuStatusWork.actorIndex_ = status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_;
            return true;
        }
    }
    return false;
}

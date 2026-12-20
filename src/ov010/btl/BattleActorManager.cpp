#pragma ipa file
#include "ov000/btl/BattleActorManager.hpp"
#include "ov000/btl/AutoAction.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov000/status/MonsterStatus.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "main/btl/Encount.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/status/ActionMessageSplit.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PartyStatusJobUtility.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/RandomVariation.hpp"
#include "main/status/StatusChange.hpp"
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

THUMB inline void btl::BattleActorManager::terminate() {}
THUMB inline void btl::BattleActorManager::execute() {}
THUMB inline int btl::BattleActorManager::isEnd() { return true; }

THUMB btl::BattleActorManager::BattleActorManager()
{
    escape_ = false;
    escapeSuccess_ = false;
    escapeCount_ = 0;
}

THUMB inline btl::BattleActor::BattleActor() {}
THUMB inline btl::BattleActor::~BattleActor() {}

THUMB btl::BattleActorManager::~BattleActorManager()
{
}

THUMB void btl::BattleActorManager::initialize()
{
    for (int i = 0; i < actorCount_; i++) {
        if (actor_[i].characterStatus_->characterType_ == PLAYER && actor_[i].actionTargetSet_) {
            actor_[i].setActionTargetOnRound();
            actor_[i].actionTargetSet_ = true;
            return;
        }
    }
}

THUMB btl::BattleActorManager* btl::BattleActorManager::getSingleton()
{
    static BattleActorManager battleActorManager;
    return &battleActorManager;
}

THUMB void btl::BattleActorManager::initializeBattle()
{
    status::g_Monster.setDropItem(0);
    status::g_Monster.setDropItemMonster(-1);
    escapeCount_ = 0;
}

THUMB void btl::BattleActorManager::selectActor()
{
    actorCount_ = 0;
    selectActorPlayer();
    selectActorMonster();
    clearFirstAttack();
}

THUMB void btl::BattleActorManager::selectActorPlayer()
{
    if (getFirstAttack() == FirstAttackMonster || escape_) {
        return;
    }
    status::g_Party.setBattleModeCarriageOutside();
    int playerCount = status::g_Party.getCount();
    bool minadein = false;
    for (int i = 0; i < playerCount; i++) {
        if (status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            continue;
        }
        if (status::g_Party.getPlayerStatus(i).getSelectCommand() != SelectUseAction) {
            continue;
        }
        if (status::g_Party.getPlayerStatus(i).haveMonsterAction_.actionIndex_ != 0x12) {
            continue;
        }
        minadein = true;
        actor_[actorCount_].setup(&status::g_Party.getPlayerStatus(i));
        actorCount_++;
    }
    if (!minadein) {
        for (int i = 0; i < playerCount; i++) {
            if (!status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
                actor_[actorCount_].setup(&status::g_Party.getPlayerStatus(i));
                actorCount_++;
            }
        }
    }
}

THUMB void btl::BattleActorManager::selectActorMonster()
{
    if (getFirstAttack() == FirstAttackMonster) {
        setFirstAttack(FirstAttackNone);
        int alive[MONSTER_MAX] = { -1 };
        for (int i = 0; i < MONSTER_MAX; i++) {
            alive[i] = -1;
        }
        int select[MONSTER_MAX] = { -1 };
        for (int i = 0; i < MONSTER_MAX; i++) {
            select[i] = -1;
        }
        int aliveCount = 0;
        int monsterCount = status::g_Monster.getCount();
        for (int i = 0; i < monsterCount; i++) {
            if (!status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isDeath()) {
                alive[aliveCount] = i;
                aliveCount++;
            }
        }
        int selectCount = (monsterCount + 1) / 2;
        for (int i = 0; i < selectCount; i++) {
            select[i] = status::popRandomValue(alive, aliveCount - i);
        }
        for (int i = 0; i < selectCount; i++) {
            actor_[actorCount_++].setup(&status::g_Monster.getMonsterStatus(select[i]));
        }
        return;
    }
    if (getFirstAttack() == FirstAttackPlayer) {
        setFirstAttack(FirstAttackNone);
        return;
    }
    int monsterCount = status::g_Monster.getCount();
    for (int i = 0; i < monsterCount; i++) {
        if (!status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isDeath()) {
            actor_[actorCount_++].setup(&status::g_Monster.getMonsterStatus(i));
        }
    }
}

#pragma optimization_level 3
THUMB btl::BattleActor* btl::BattleActorManager::add(status::CharacterStatus* character)
{
    int index = actorCount_++;
    actor_[index].setup(character);
    return &actor_[index];
}
#pragma optimization_level reset

THUMB void btl::BattleActorManager::selectRecoveryActor()
{
    if (isBattleEnd(false)) {
        actorCount_ = 0;
        return;
    }
    if (status::g_Monster.getMonsterStatus(0).haveStatusInfo_.isDeathWithBoss()) {
        actorCount_ = 0;
        return;
    }
    actorCount_ = 0;
    int playerCount = status::g_Party.getCount();
    for (int i = 0; i < playerCount; i++) {
        if (status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            continue;
        }
        if (status::g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_ASTORON)) {
            continue;
        }
        if (!status::g_Party.getPlayerStatus(i).isEnableRecoveryRoundEnd()) {
            continue;
        }
        status::g_Party.getPlayerStatus(i).haveStatusInfo_.setStatusChangeRelease(false);
        status::g_Party.getPlayerStatus(i).haveStatusInfo_.setRoundAfterRecoveryAction(true);
        actor_[actorCount_++].setup(&status::g_Party.getPlayerStatus(i));
    }
}

THUMB void btl::BattleActorManager::selectVenomActor()
{
    if (isBattleEnd(false)) {
        actorCount_ = 0;
        return;
    }
    if (status::g_Monster.getMonsterStatus(0).haveStatusInfo_.isDeathWithBoss()) {
        actorCount_ = 0;
        return;
    }
    actorCount_ = 0;
    status::g_Party.setBattleModeCarriageOutside();
    int playerCount = status::g_Party.getCount();
    for (int i = 0; i < playerCount; i++) {
        status::g_Party.getPlayerStatus(i).haveStatusInfo_.setVenomAction(false);
        if (status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            continue;
        }
        if (status::g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_ASTORON)) {
            continue;
        }
        if (!status::g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU)) {
            continue;
        }
        status::g_Party.getPlayerStatus(i).haveStatusInfo_.setStatusChangeRelease(false);
        status::g_Party.getPlayerStatus(i).haveStatusInfo_.setVenomAction(true);
        actor_[actorCount_++].setup(&status::g_Party.getPlayerStatus(i));
    }
    int monsterCount = status::g_Monster.getCount();
    for (int i = 0; i < monsterCount; i++) {
        status::g_Monster.getMonsterStatus(i).haveStatusInfo_.setVenomAction(false);
        if (status::g_Monster.getMonsterStatus(i).haveStatusInfo_.isDeath()) {
            continue;
        }
        if (status::g_Monster.getMonsterStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_ASTORON2)) {
            continue;
        }
        if (!status::g_Monster.getMonsterStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU)) {
            continue;
        }
        status::g_Monster.getMonsterStatus(i).haveStatusInfo_.setStatusChangeRelease(false);
        status::g_Monster.getMonsterStatus(i).haveStatusInfo_.setVenomAction(true);
        actor_[actorCount_++].setup(&status::g_Monster.getMonsterStatus(i));
    }
}

THUMB void btl::BattleActorManager::setActorOrder(bool flag)
{
    if (flag) {
        for (int i = 0; i < actorCount_; i++) {
            bool first = false;
            int actionIndex = actor_[i].characterStatus_->haveMonsterAction_.actionIndex_;
            if (actionIndex == 0x2B) {
                first = true;
            }
            if (actionIndex == 0x47) {
                first = true;
            }
            if (actionIndex == 0x48) {
                first = true;
            }
            if (actionIndex == 0x4C) {
                first = true;
            }
            if (actionIndex == 0x53) {
                first = true;
            }
            if (actionIndex == 0x4E) {
                first = true;
            }
            if (actionIndex == 0x4D) {
                first = true;
            }
            if (actionIndex == 0x82) {
                first = true;
            }
            if (actionIndex == 0x52) {
                first = true;
            }
            if (actionIndex == 0x10C) {
                first = true;
            }
            if (actionIndex == 0x89) {
                first = true;
            }
            if (actor_[i].characterStatus_->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_KONRAN)) {
                first = false;
            }
            if (actor_[i].characterStatus_->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
                first = false;
            }
            if (actor_[i].characterStatus_->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_PATH_1)) {
                first = false;
            }
            if (actor_[i].characterStatus_->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
                first = false;
            }
            if (first) {
                actor_[i].agility_ += 20000;
                if (actor_[i].characterStatus_->haveMonsterAction_.actionIndex_ == 0x89) {
                    actor_[i].agility_ -= 10000;
                }
                if (actor_[i].characterStatus_->haveMonsterAction_.actionIndex_ == 0x2B) {
                    actor_[i].agility_ += 10000;
                }
                if (actor_[i].characterStatus_->haveMonsterAction_.actionIndex_ == 0x10C) {
                    actor_[i].agility_ += 20000;
                }
            }
        }
    }
    for (int j = 0; j < actorCount_ - 1; j++) {
        for (int i = 0; i < actorCount_ - 1; i++) {
            if (actor_[i].agility_ < actor_[i + 1].agility_) {
                dss::swap(&actor_[i], &actor_[i + 1]);
            }
        }
    }
}

THUMB void btl::BattleActorManager::setActorAction()
{
    for (int i = 0; i < actorCount_; i++) {
        if (!actor_[i].actionTargetSet_) {
            actor_[i].setActionTargetOnRound();
        }
    }
}

THUMB int btl::BattleActorManager::getActorCount()
{
    return actorCount_;
}

THUMB btl::BattleActor* btl::BattleActorManager::getBattleActor(int index)
{
    return &actor_[index];
}

THUMB void btl::BattleActorManager::execStartOfRound()
{
    status::g_Party.setBattleModeCarriageOutside();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::g_Party.getPlayerStatus(i).haveStatusInfo_.execStartOfRound();
        status::g_Party.getPlayerStatus(i).haveStatusInfo_.setUseActionEffectValue(0, 0);
        status::g_Party.getPlayerStatus(i).haveStatusInfo_.addDamage_ = 0;
        status::g_Party.getPlayerStatus(i).haveStatusInfo_.setStatusChangeRelease(false);
        status::g_Party.getPlayerStatus(i).haveMonsterAction_.execStartOfRound();
        status::g_Party.getPlayerStatus(i).haveBattleStatus_.execStartOfRound();
        status::g_Party.getPlayerStatus(i).execStartOfRound();
    }
    count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        status::g_Monster.getMonsterStatus(i).haveStatusInfo_.execStartOfRound();
        status::g_Monster.getMonsterStatus(i).haveStatusInfo_.setUseActionEffectValue(0, 0);
        status::g_Monster.getMonsterStatus(i).haveStatusInfo_.addDamage_ = 0;
        status::g_Monster.getMonsterStatus(i).haveStatusInfo_.setStatusChangeRelease(false);
        status::g_Monster.getMonsterStatus(i).haveMonsterAction_.execStartOfRound();
        status::g_Monster.getMonsterStatus(i).haveBattleStatus_.execStartOfRound();
        status::g_Monster.getMonsterStatus(i).execStartOfRound();
    }
}

THUMB void btl::BattleActorManager::execEndOfRound()
{
    status::g_Party.setBattleModeCarriageOutside();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::CharacterStatus* target = &status::g_Party.getPlayerStatus(i);
        target->execEndOfRound();
        target->haveStatusInfo_.statusChange_.execEndOfRound();
        status::HaveMonsterAction::clearGroupControl();
        if (target->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_TAMEKEI)) {
            target->haveStatusInfo_.statusChange_.setCount(dq6::level::ActionParam::ACTIONTYPE_TAMEKEI, 1);
        }
    }
    count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        status::MonsterStatus* target = &status::g_Monster.getMonsterStatus(i);
        target->execEndOfRound();
        target->haveStatusInfo_.statusChange_.execEndOfRound();
        status::HaveMonsterAction::clearGroupControl();
        target->naturalRecovery();
        if (target->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_TAMEKEI)) {
            target->haveStatusInfo_.statusChange_.setCount(dq6::level::ActionParam::ACTIONTYPE_TAMEKEI, 1);
        }
        if (!target->haveStatusInfo_.isDeath() && target->haveStatusInfo_.statusChange_.isDefenceRelease()) {
            BattleMonsterDraw2::getSingleton().startDefenceEndAnimation(target->haveStatusInfo_.drawCtrlId_);
        }
    }
    status::g_BattleResult.battleTurnCount_++;
    status::g_BattleResult.battleTurnCount_ = dss::clamp<unsigned int>(status::g_BattleResult.battleTurnCount_, 0, 0xFFFFFF);
    escape_ = false;
    escapeSuccess_ = false;
}

THUMB void btl::BattleActorManager::execStartOfBattle()
{
    status::g_Party.setMemberShiftMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::g_Party.getPlayerStatus(i).haveStatusInfo_.execStartOfBattle();
    }
    count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        status::g_Monster.getMonsterStatus(i).haveStatusInfo_.execStartOfBattle();
    }
}

THUMB void btl::BattleActorManager::execEndOfBattle()
{
    execEndOfBattleStatusChangeRelease();
    int count = status::g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        status::g_Monster.getMonsterStatus(i).execEndOfBattle();
    }
    status::StatusChange::cleanupCloseDoor();
    status::PartyStatusUtility::delCallBackMonster();
    for (int i = 0; i < 4; i++) {
        AutoActionParam::actionFlag_[i].clear();
    }
    status::ActionMessageSplit::setEventMessage(0, 0, 0, 0, 0);
}

THUMB void btl::BattleActorManager::execLastOfBattle()
{
    for (int i = 0; i < 30; i++) {
        if (status::UseActionFlag::shovePlayerIndex_.check(i)) {
            status::g_Party.add(i);
        }
    }
    status::UseActionFlag::shovePlayerIndex_.clear();
    status::PartyStatusUtility::delCallBackMonster();
    status::StatusChange::statusTimeStop_.clear();
}

THUMB void btl::BattleActorManager::execEndOfBattleStatusChangeRelease()
{
    status::g_Party.setMemberShiftMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::CharacterStatus* target = &status::g_Party.getPlayerStatus(i);
        target->execDeath();
        target->execDeathAfterAction();
        target->execEndOfBattle();
    }
}

THUMB bool btl::BattleActorManager::isBattleEnd(int playerDemolitionFlag)
{
    if (status::PartyStatusUtility::isDemolition() || playerDemolitionFlag) {
        status::g_BattleResult.playerDemolition_ = true;
        status::g_BattleResult.playerVictory_ = false;
        status::g_BattleResult.demolitionPartyTalk_ = false;
        cmn::PartyTalk::getSingleton().battleReturn_ = 0;
        return true;
    }
    if (status::g_Monster.isDemolition()) {
        status::g_BattleResult.playerDemolition_ = false;
        status::g_BattleResult.playerVictory_ = true;
        return true;
    }
    return false;
}

THUMB void btl::BattleActorManager::setFirstAttack(FirstAttack firstAttack)
{
    firstAttack_ = firstAttack;
}

THUMB btl::FirstAttack btl::BattleActorManager::getFirstAttack()
{
    return firstAttack_;
}

THUMB void btl::BattleActorManager::clearFirstAttack()
{
    firstAttack_ = FirstAttackNone;
}

THUMB void btl::BattleActorManager::setEscape(bool flag)
{
    escape_ = flag;
    if (eventFlag_ && disableEscapeFlag_) {
        escapeSuccess_ = false;
        return;
    }
    if (getFirstAttack() == FirstAttackPlayer) {
        escapeSuccess_ = true;
        return;
    }
    {
        int count = status::g_Monster.getCount();
        int disableCount = 0;
        for (int i = 0; i < count; i++) {
            if (!status::g_Monster.getMonsterStatus(i).isActionEnable()) {
                disableCount++;
            }
        }
        if (disableCount == count) {
            escapeSuccess_ = true;
            return;
        }
    }
    int tileLevel = Encount::getSingleton()->encountData_.tileLevel_;
    int playerLevel = status::PartyStatusUtility::getPlayerMaxLevel();
    switch (escapeCount_) {
    case 0:
        if (DssRand::rand(2) == 0) {
            escapeSuccess_ = true;
        }
        break;
    case 1:
        if (DssRand::rand(2) == 0) {
            escapeSuccess_ = true;
        }
        break;
    case 2:
        if (DssRand::rand(4) != 3) {
            escapeSuccess_ = true;
        }
        break;
    case 3:
    default:
        if (DssRand::rand(8) != 7) {
            escapeSuccess_ = true;
        }
        break;
    }
    if (playerLevel >= tileLevel + 5) {
        escapeSuccess_ = true;
    }
    escapeCount_++;
    if (!escapeSuccess_ && status::PartyStatusJobUtility::isJobEscape()) {
        escapeSuccess_ = true;
    }
}

THUMB void btl::BattleActorManager::setEventBattle(int flag, int tile)
{
    eventFlag_ = flag;
    eventTile_ = tile;
}

THUMB void btl::BattleActorManager::setMonsterLeave()
{
    if (getFirstAttack() == FirstAttackPlayer) {
        return;
    }
    if (eventFlag_) {
        return;
    }
    if (!status::PartyStatusJobUtility::isMonsterLeaveForJobMamonoMaster()) {
        return;
    }
    status::MonsterStatus* monster[MONSTER_MAX];
    int count = 0;
    int monsterCount = status::g_Monster.getCount();
    for (int i = 0; i < monsterCount; i++) {
        if (!status::g_Monster.getMonsterStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
            monster[count] = &status::g_Monster.getMonsterStatus(i);
            count++;
        }
    }
    if (count != 0) {
        monster[DssRand::rand(count)]->haveStatusInfo_.setMonsterLeave(true);
    }
}

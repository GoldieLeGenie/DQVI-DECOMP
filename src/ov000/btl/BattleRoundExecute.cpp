#pragma ipa file
#include "ov000/btl/BattleRoundExecute.hpp"
#include "ov000/btl/BattleActor.hpp"
#include "ov000/btl/BattleActorManager.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/PartyStatus.hpp"

#pragma thumb on

void btl::BattleRoundExecute::initialize_user()
{
    if (mode_ == ModeNormal) {
        int count = BattleActorManager::getSingleton()->getActorCount();
        for (int i = 0; i < count; i++) {
            BattleActor* actor = BattleActorManager::getSingleton()->getBattleActor(i);
            resister(i, actor);
            actor->flag_.clear();
        }
    }
    if (mode_ == ModeRecovery) {
        BattleActorManager::getSingleton()->selectRecoveryActor();
        int count = BattleActorManager::getSingleton()->getActorCount();
        for (int i = 0; i < count; i++) {
            BattleActor* actor = BattleActorManager::getSingleton()->getBattleActor(i);
            resister(i, actor);
            actor->flag_.clear();
        }
    }
    if (mode_ == ModeVenom) {
        BattleActorManager::getSingleton()->selectVenomActor();
        int count = BattleActorManager::getSingleton()->getActorCount();
        for (int i = 0; i < count; i++) {
            BattleActor* actor = BattleActorManager::getSingleton()->getBattleActor(i);
            resister(i, actor);
            actor->flag_.clear();
        }
    }
}

void btl::BattleRoundExecute::terminate_user()
{
}

void btl::BattleRoundExecute::initialize()
{
}

void btl::BattleRoundExecute::terminate()
{
}

void btl::BattleRoundExecute::interruptTaskEnd()
{
    for (int i = currentId_;; i++) {
        BattleActor* actor = (BattleActor*)pExecTask_[i];
        if (actor == 0) {
            break;
        }
        if (actor->characterStatus_ != 0 && actor->characterStatus_->haveStatusInfo_.isDeath()) {
            actor->characterStatus_ = 0;
        }
    }
    while (true) {
        if (pExecTask_[currentId_] == 0) {
            break;
        }
        status::CharacterStatus* status = ((BattleActor*)pExecTask_[currentId_])->characterStatus_;
        if (status == 0) {
            currentId_++;
            continue;
        }
        if (status->haveStatusInfo_.isDeath()) {
            currentId_++;
            continue;
        }
        if (status->haveStatusInfo_.isDeathLesslyDeath()) {
            currentId_++;
            continue;
        }
        if (status::g_Monster.isDeathLesslyDeath()) {
            currentId_++;
            continue;
        }
        if (status->characterType_ == PLAYER && !status::PartyStatusUtility::isPartyExist(status->haveStatusInfo_.haveStatus_.playerIndex_)) {
            currentId_++;
            continue;
        }
        if (status->characterType_ == PLAYER && status::PartyStatus::isInsideCarriageForPlayerIndex(status->haveStatusInfo_.haveStatus_.playerIndex_)) {
            currentId_++;
            continue;
        }
        break;
    }
    if (status::isExecCallFriend()) {
        status::setExecCallFriend(0);
        if (status::getCallMonsterCount() != 0) {
            BattleActor* actor = BattleActorManager::getSingleton()->add(status::getCallMonsterStatus(0));
            resisterInsert(actor);
            actor->flag_.clear();
            actor->useActionParam_.setActionIndex(actor->characterStatus_->haveMonsterAction_.actionIndex_);
        }
    }
    if (BattleActorManager::getSingleton()->isBattleEnd(false)) {
        forword();
    }
    if (status::PartyStatusUtility::getAliveWithoutSpazzCountOutsideCarriagePlayerOnly() == 0) {
        forword();
    }
}

int btl::BattleRoundExecute::isTurnEnd()
{
    int flag = SequentialTaskManager::flag_.check(4) ? 1 : 0;
    return ((BattleActor*)pExecTask_[currentId_])->isTurnEnd() | flag;
}

void btl::BattleRoundExecute::execute()
{
}

int btl::BattleRoundExecute::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

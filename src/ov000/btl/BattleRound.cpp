#pragma ipa file
#include "ov000/btl/BattleRound.hpp"
#include "ov000/btl/BattleActorManager.hpp"

#pragma thumb on

void btl::BattleRound::initialize_user()
{
    start_.clear();
    start_.BaseTask::flag_.clear();
    resister(0, &start_);
    setup_.clear();
    setup_.BaseTask::flag_.clear();
    resister(1, &setup_);
    execute_.clear();
    execute_.BaseTask::flag_.clear();
    execute_.mode_ = BattleRoundExecute::ModeNormal;
    resister(2, &execute_);
    recovery_.clear();
    recovery_.BaseTask::flag_.clear();
    recovery_.mode_ = BattleRoundExecute::ModeRecovery;
    resister(3, &recovery_);
    venom_.clear();
    venom_.BaseTask::flag_.clear();
    venom_.mode_ = BattleRoundExecute::ModeVenom;
    resister(4, &venom_);
    end_.clear();
    end_.BaseTask::flag_.clear();
    resister(5, &end_);
    BattleActorManager::getSingleton()->execStartOfRound();
}

void btl::BattleRound::terminate_user()
{
}

int btl::BattleRound::isTurnEnd()
{
    BattleRoundExecute* execute = static_cast<BattleRoundExecute*>(pExecTask_[currentId_]);
    if (execute == 0) {
        return true;
    }
    return execute->isTurnEnd();
}

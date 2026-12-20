#pragma ipa file
#include "main/action/BattleActionFlow.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/status/ActionExecAdd.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/UseActionParam.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

#pragma thumb on

action::BattleActionFlowManager* action::BattleActionFlowManager::getSingleton()
{
    static BattleActionFlowManager m_singleton;
    return &m_singleton;
}

void action::BattleActionFlowManager::initialize_user()
{
    resister(0, &start_);
    start_.flag_.clear();
    resister(1, &actor_);
    actor_.clear();
    actor_.BaseTask::flag_.clear();
    resister(2, &finish_);
    finish_.flag_.clear();
    resister(3, &dummy_);
    status::HaveAction::setBattleMode();
    ActionFlow::getUseActionParam()->setPreviousAction();
    ActionFlow::setActionMessage(&message_);
}

void action::BattleActionFlowManager::terminate_user()
{
    ActionFlow::getUseActionParam()->setPostAction();
}

void action::BattleActionFlowManager::setup(status::UseActionParam* useActionParam)
{
    ActionFlow::setUseActionParam(useActionParam);
    BattleActionActor::useActionParam_ = useActionParam;
    BattleActionTarget::useActionParam_ = useActionParam;
    clear();
}

void action::BattleActionFlowManager::interruptResister(int index)
{
    status::UseActionParam* useActionParam = ActionFlow::getUseActionParam();
    useActionParam->actorCharacterStatus_ = useActionParam->prevActorCharacterStatus_;
    for (int i = 0; i < 18; i++) {
        useActionParam->targetCharacterStatus_[i] = useActionParam->saveTargetCharacterStatus_[i];
    }
    useActionParam->targetCount_ = useActionParam->saveTargetCount_;
    if (useActionParam->actionIndex_ == 0x20f) {
        return;
    }
    if (!status::ActionExecAdd::isMonsterMultipleAction(useActionParam)) {
        return;
    }
    useActionParam->flag104_ = 0;
    useActionParam->flag105_ = 0;
    useActionParam->flag107_++;
    int actionIndex = dq6::level::ActionParam::getRecord(useActionParam->actionIndex_)->addAction;
    if (useActionParam->addActionIndex_) {
        actionIndex = useActionParam->addActionIndex_;
    }
    if (actionIndex == 0) {
        return;
    }
    useActionParam->clearMessage();
    useActionParam->setActionIndex(actionIndex);
    useActionParam->currentTarget_ = 0;
    clear();
    resister(0, &start_);
    start_.flag_.clear();
    resister(1, &actor_);
    actor_.clear();
    actor_.BaseTask::flag_.clear();
    resister(2, &finish_);
    finish_.flag_.clear();
    resister(3, &dummy_);
}

bool action::BattleActionFlowManager::isTurnEnd()
{
    if (pExecTask_[currentId_] == &dummy_) {
        return true;
    }
    return false;
}

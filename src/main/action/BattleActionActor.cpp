#include "main/action/BattleActionFlow.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/status/ActionExecAdd.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

status::UseActionParam* action::BattleActionActor::useActionParam_;

#pragma thumb on

void action::BattleActionActor::initialize_user()
{
    resister(0, &target_);
    target_.clear();
    target_.BaseTask::flag_.clear();
}

void action::BattleActionActor::terminate_user()
{
}

void action::BattleActionActor::interruptResister(int index)
{
    status::UseActionParam* useActionParam = ActionFlow::getUseActionParam();
    useActionParam_ = useActionParam;
    if (useActionParam->unknown09C_ && useActionParam->unknown098_) {
        useActionParam->actorCharacterStatus_ = useActionParam->unknown098_;
        useActionParam->unknown098_ = NULL;
    }
    status::UseActionParam* param = useActionParam_;
    for (int i = 0; i < 18; i++) {
        if (param->saveTargetCharacterStatus_[i] != NULL) {
            param->targetCharacterStatus_[i] = param->saveTargetCharacterStatus_[i];
        }
        param->saveTargetCharacterStatus_[i] = NULL;
    }
    if (useActionParam_->actionIndex_ == 0x213) {
        return;
    }
    if (useActionParam_->actionIndex_ == 0x20f) {
        if (!status::ActionExecAdd::isVenomAction(useActionParam_)) {
            return;
        }
    } else if (status::ActionExecAdd::isManeManeExecAction(useActionParam_)) {
    } else if (status::ActionExecAdd::isAddAction(useActionParam_)) {
        useActionParam_->flag104_++;
    } else if (status::ActionExecAdd::isDoubleAction(useActionParam_)) {
        useActionParam_->flag104_ = 0;
        useActionParam_->flag105_++;
    } else if (status::ActionExecAdd::isMultipleAction(useActionParam_)) {
        useActionParam_->flag104_ = 0;
        useActionParam_->flag105_ = 0;
        useActionParam_->flag107_++;
    } else if (status::ActionExecAdd::isManeManeAction(useActionParam_)) {
        useActionParam_->flag104_ = 0;
        useActionParam_->flag105_ = 0;
    } else {
        useActionParam_->actorCharacterStatus_->haveStatusInfo_.setManemaneExec(false);
        return;
    }
    int actionIndex = dq6::level::ActionParam::getRecord(useActionParam_->actionIndex_)->addAction;
    param = useActionParam_;
    if (param->addActionIndex_) {
        actionIndex = param->addActionIndex_;
    }
    if (actionIndex == 0) {
        return;
    }
    for (int i = 0; i < 18; i++) {
        param->targetResult_[i] = 0;
    }
    useActionParam_->clearMessage();
    useActionParam_->setActionIndex(actionIndex);
    useActionParam_->currentTarget_ = 0;
    clear();
    resister(0, &target_);
    target_.clear();
    target_.BaseTask::flag_.clear();
}

void action::BattleActionActor::interruptTaskEnd()
{
}

int action::BattleActionActor::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

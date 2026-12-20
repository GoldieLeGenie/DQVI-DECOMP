#include "main/action/BattleActionFlow.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

status::UseActionParam* action::BattleActionTarget::useActionParam_;

#pragma thumb on

void action::BattleActionTarget::initialize_user()
{
    int count = useActionParam_->targetCount_;
    if (count == 0) {
        resister(0, &oneTask_[0]);
        oneTask_[0].clear();
        oneTask_[0].BaseTask::flag_.clear();
        return;
    }
    for (int i = 0; i < count; i++) {
        resister(i, &oneTask_[i]);
        oneTask_[i].clear();
        oneTask_[i].BaseTask::flag_.clear();
    }
}

void action::BattleActionTarget::terminate_user()
{
    status::UseActionParam* useActionParam = useActionParam_;
    if (useActionParam->unknown09C_ && useActionParam->unknown098_) {
        useActionParam->actorCharacterStatus_ = useActionParam->unknown098_;
        useActionParam->unknown098_ = NULL;
    }
}

void action::BattleActionTarget::interruptTaskEnd()
{
    if ((dq6::level::ActionParam::getRecord(useActionParam_->actionIndex_)->byte_4B & 2) >> 1) {
        status::CharacterStatus* target = useActionParam_->targetCharacterStatus_[currentId_];
        if (target != NULL && target->haveStatusInfo_.isDeath()) {
            currentId_++;
            useActionParam_->currentTarget_++;
        }
    }
}

int action::BattleActionTarget::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

#include "main/action/BattleActionFlow.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/status/ActionExecAdd.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov000/status/MonsterStatus.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline char dq6::level::ActionParam::getCheckDrop() { return byte_4B & 0x1; }
inline char dq6::level::ActionParam::getKeepBody() { return (byte_4C & 0x10) >> 4; }

status::UseActionParam* action::BattleActionFlowExecOneTask::useActionParam_;

#pragma thumb on

void action::BattleActionFlowExecOneTask::initialize_user()
{
    resister(0, &execAction_);
    execAction_.flag_.clear();
    resister(1, &beforeMessage_);
    beforeMessage_.flag_.clear();
    resister(2, &execMessage_);
    execMessage_.flag_.clear();
    resister(3, &resultAction_);
    resultAction_.flag_.clear();
    resister(4, &specialMessage_);
    specialMessage_.flag_.clear();
    resister(5, &resultMessage_);
    resultMessage_.flag_.clear();
    resister(6, &afterMessage_);
    afterMessage_.flag_.clear();
    status::UseActionParam* useActionParam = ActionFlow::getUseActionParam();
    useActionParam->currentTargetStatus_ = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    targetAction_ = 0;
}

void action::BattleActionFlowExecOneTask::terminate_user()
{
    int i;
    status::BaseAction::execActionAfterForActor();
    status::UseActionParam* useActionParam = ActionFlow::getUseActionParam();
    status::CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (target != NULL) {
        if (target->characterType_ == MONSTER && target->haveStatusInfo_.isDeath()) {
            int count = status::g_Monster.getCount();
            int index = 0;
            for (i = 0; i < count; i++) {
                if (&status::g_Monster.getMonsterStatus(i) == target) {
                    index = i;
                }
            }
            status::g_Monster.lastDeadMonster_ = status::g_Monster.getMonsterStatus(index).characterIndex_;
            int actionIndex = ActionFlow::getUseActionParam()->actionIndex_;
            if (!dq6::level::ActionParam::getRecord(actionIndex)->getKeepBody()) {
                if (!target->haveStatusInfo_.isRebirthReserved()) {
                    target->haveStatusInfo_.setDisappearFlag(true);
                }
            }
            if (dq6::level::ActionParam::getRecord(actionIndex)->getCheckDrop()) {
                status::g_Monster.checkDropItemMonster(index);
            } else {
                status::g_Monster.getMonsterStatus(index).setTakeUpMonsterDrop(true);
            }
        }
        target->execDeath();
        target->execDeathAfterAction();
        target->haveStatusInfo_.execEndOfTarget();
    }
    ActionFlow::getUseActionParam()->currentTarget_++;
    if (targetAction_) {
        useActionParam_->unknown0F8_ = useActionParam_->actionIndex_;
        useActionParam_->actorCharacterStatus_ = useActionParam_->prevActorCharacterStatus_;
        status::UseActionParam* param = useActionParam_;
        for (int i = 0; i < 18; i++) {
            param->targetCharacterStatus_[i] = param->saveTargetCharacterStatus_[i];
        }
        param->targetCount_ = param->saveTargetCount_;
    }
}

void action::BattleActionFlowExecOneTask::interruptResister(int index)
{
    if (targetAction_) {
        useActionParam_->setActionIndex(useActionParam_->unknown0F4_);
        status::UseActionParam* param = useActionParam_;
        if (param->unknown0F8_) {
            param->actionIndex_ = param->unknown0F8_;
            param->unknown0F8_ = 0;
        }
        param = useActionParam_;
        param->currentTarget_ = param->unknown10B_;
        param = useActionParam_;
        if (param->unknown09C_ && param->unknown098_) {
            param->actorCharacterStatus_ = param->unknown098_;
            param->unknown098_ = NULL;
        }
        param = useActionParam_;
        for (int i = 0; i < 18; i++) {
            if (param->saveTargetCharacterStatus_[i] != NULL) {
                param->targetCharacterStatus_[i] = param->saveTargetCharacterStatus_[i];
            }
            param->saveTargetCharacterStatus_[i] = NULL;
        }
        targetAction_ = 0;
        return;
    }
    useActionParam_ = ActionFlow::getUseActionParam();
    if (!status::ActionExecAdd::isTargetAction(useActionParam_)) {
        return;
    }
    targetAction_ = 1;
    int actionIndex = dq6::level::ActionParam::getRecord(useActionParam_->actionIndex_)->addAction;
    status::UseActionParam* param = useActionParam_;
    if (param->addActionIndex_) {
        actionIndex = param->addActionIndex_;
    }
    if (actionIndex == 0) {
        return;
    }
    param->clearMessage();
    useActionParam_->setActionIndex(actionIndex);
    useActionParam_->currentTarget_ = 0;
    rewind();
    resister(0, &execAction_);
    execAction_.flag_.clear();
    resister(1, &beforeMessage_);
    beforeMessage_.flag_.clear();
    resister(2, &execMessage_);
    execMessage_.flag_.clear();
    resister(3, &resultAction_);
    resultAction_.flag_.clear();
    resister(4, &specialMessage_);
    specialMessage_.flag_.clear();
    resister(5, &resultMessage_);
    resultMessage_.flag_.clear();
    resister(6, &afterMessage_);
    afterMessage_.flag_.clear();
}

int action::BattleActionFlowExecOneTask::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

#include "main/action/BattleActionFlow.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"

#pragma thumb on

void action::NormalActionFlowExecOneTask::initialize_user()
{
    resister(0, &execAction_);
    resister(1, &beforeMessage_);
    resister(2, &execMessage_);
    resister(3, &specialMessage_);
    resister(4, &resultMessage_);
    resister(5, &afterMessage_);
}

void action::NormalActionFlowExecOneTask::terminate_user()
{
    status::BaseAction::execActionAfterForActor();
    status::UseActionParam* useActionParam = ActionFlow::getUseActionParam();
    status::CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (target != NULL) {
        target->haveStatusInfo_.execEndOfTarget();
    }
    ActionFlow::getUseActionParam()->currentTarget_++;
}

int action::NormalActionFlowExecOneTask::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}

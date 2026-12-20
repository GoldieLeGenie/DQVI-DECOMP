#include "main/action/ActionTask.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"

#pragma thumb on

void action::BaseAfterMessage::initialize()
{
    status::BaseAction::afterMessage(ActionFlow::useActionParam_);
    initializeExt();
}

void action::BaseAfterMessage::initializeExt()
{
}

void action::BaseAfterMessage::terminate()
{
    terminateExt();
    status::CharacterStatus* target = ActionFlow::useActionParam_->targetCharacterStatus_[ActionFlow::useActionParam_->currentTarget_];
    if (target != NULL) {
        target->haveStatusInfo_.statusChange_.printAll();
    }
}

void action::BaseAfterMessage::terminateExt()
{
}

void action::BaseAfterMessage::execute()
{
    executeExt();
}

void action::BaseAfterMessage::executeExt()
{
}

int action::BaseAfterMessage::isEnd()
{
    return true;
}

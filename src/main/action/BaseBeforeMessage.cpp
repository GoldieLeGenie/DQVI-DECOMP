#include "main/action/ActionTask.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"

#pragma thumb on

void action::BaseBeforeMessage::initialize()
{
    result_ = status::BaseAction::beforeMessage(ActionFlow::useActionParam_);
    if (result_) {
        initializeExt();
    }
}

void action::BaseBeforeMessage::initializeExt()
{
}

void action::BaseBeforeMessage::terminate()
{
    terminateExt();
}

void action::BaseBeforeMessage::terminateExt()
{
}

void action::BaseBeforeMessage::execute()
{
    executeExt();
}

void action::BaseBeforeMessage::executeExt()
{
}

int action::BaseBeforeMessage::isEnd()
{
    return true;
}

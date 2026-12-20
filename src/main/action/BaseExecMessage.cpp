#include "main/action/ActionTask.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"

#pragma thumb on

void action::BaseExecMessage::initialize()
{
    result_ = status::BaseAction::execMessage(ActionFlow::useActionParam_);
    if (result_) {
        initializeExt();
    }
}

void action::BaseExecMessage::initializeExt()
{
}

void action::BaseExecMessage::terminate()
{
    terminateExt();
}

void action::BaseExecMessage::terminateExt()
{
}

void action::BaseExecMessage::execute()
{
    if (result_) {
        executeExt();
    }
}

void action::BaseExecMessage::executeExt()
{
}

int action::BaseExecMessage::isEnd()
{
    return true;
}

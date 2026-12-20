#include "main/action/ActionTask.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"

#pragma thumb on

void action::BaseExecAction::initialize()
{
    result_ = status::BaseAction::execAction(ActionFlow::getUseActionParam());
    if (result_) {
        ActionFlow::actionFlowUpdate_ = 0;
        initializeExt();
    }
}

void action::BaseExecAction::initializeExt()
{
}

void action::BaseExecAction::terminate()
{
    terminateExt();
}

void action::BaseExecAction::terminateExt()
{
}

void action::BaseExecAction::execute()
{
    executeExt();
}

void action::BaseExecAction::executeExt()
{
}

int action::BaseExecAction::isEnd()
{
    return true;
}

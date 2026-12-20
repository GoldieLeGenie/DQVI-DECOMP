#include "main/action/ActionTask.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"

#pragma thumb on

void action::BaseResultMessage::initialize()
{
    if (status::BaseAction::resultMessage(ActionFlow::useActionParam_)) {
        initializeExt();
    }
}

void action::BaseResultMessage::initializeExt()
{
}

void action::BaseResultMessage::terminate()
{
    terminateExt();
}

void action::BaseResultMessage::terminateExt()
{
}

void action::BaseResultMessage::execute()
{
    executeExt();
}

void action::BaseResultMessage::executeExt()
{
}

int action::BaseResultMessage::isEnd()
{
    return true;
}

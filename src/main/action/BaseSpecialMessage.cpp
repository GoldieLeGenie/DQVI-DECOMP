#include "main/action/ActionTask.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"

#pragma thumb on

void action::BaseSpecialMessage::initialize()
{
    status::BaseAction::specialMessage(ActionFlow::useActionParam_);
    initializeExt();
}

void action::BaseSpecialMessage::initializeExt()
{
}

void action::BaseSpecialMessage::terminate()
{
    terminateExt();
}

void action::BaseSpecialMessage::terminateExt()
{
}

void action::BaseSpecialMessage::execute()
{
    executeExt();
}

void action::BaseSpecialMessage::executeExt()
{
}

int action::BaseSpecialMessage::isEnd()
{
    return true;
}

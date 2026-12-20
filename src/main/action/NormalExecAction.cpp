#include "main/action/ActionTask.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"

#pragma thumb on

void action::NormalExecAction::initializeExt()
{
}

void action::NormalExecAction::terminateExt()
{
}

void action::NormalExecAction::executeExt()
{
}

int action::NormalExecAction::isEnd()
{
    return true;
}

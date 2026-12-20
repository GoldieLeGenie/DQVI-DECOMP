#include "main/action/ActionTask.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"

#pragma thumb on

void action::BattleExecAction::initializeExt()
{
}

void action::BattleExecAction::terminateExt()
{
}

void action::BattleExecAction::executeExt()
{
}

int action::BattleExecAction::isEnd()
{
    return true;
}

#include "main/action/BattleActionFlow.hpp"

#pragma thumb on

void action::BaseResultAction::initialize()
{
    initializeExt();
}

void action::BaseResultAction::initializeExt()
{
}

void action::BaseResultAction::terminate()
{
    terminateExt();
}

void action::BaseResultAction::terminateExt()
{
}

void action::BaseResultAction::execute()
{
    executeExt();
}

void action::BaseResultAction::executeExt()
{
}

int action::BaseResultAction::isEnd()
{
    return true;
}

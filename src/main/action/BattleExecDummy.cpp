#include "main/action/BattleActionFlow.hpp"

#pragma thumb on

void action::BattleExecDummy::initialize()
{
    end_ = 1;
}

void action::BattleExecDummy::terminate()
{
    end_ = 0;
}

int action::BattleExecDummy::isEnd()
{
    return end_;
}

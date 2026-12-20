#include "ov001/town/main/system/TownSystemCommand.hpp"

#pragma thumb on

int twn::TownCommandPlayerAction::isExec()
{
    return false;
}

int twn::TownCommandPlayerAction::isEnd()
{
    return true;
}

void twn::TownCommandPlayerAction::exec()
{
    CommandObjectDefineTownSystem::setPlayerAction();
}

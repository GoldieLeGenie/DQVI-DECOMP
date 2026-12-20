#include "ov001/town/command/TownCommandLink.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/town/TownCommandEncount.hpp"

#pragma thumb on

inline bool twn::TownPlayerManager::isLinked()
{
    return *(int*)((char*)this + 0x1CF8);       // DQ VI offset (the TownPlayerManager layout is still DQ V's)
}

int twn::TownCommandLink::isExec()
{
    if (!TownPlayerManager::getSingleton().isLinked()) {
        return false;
    }
    if (cmn::g_BasicMapLink.townPlayerMoveLink()) {
        return true;
    }
    return false;
}

void twn::TownCommandLink::exec()
{
    CommandObjectDefineTownSystem::setMapLink();
}

int twn::TownCommandLink::isEnd()
{
    return true;
}

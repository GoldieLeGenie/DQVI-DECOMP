#include "ov001/town/command/TownCommandPartChange.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "main/global/Global.hpp"
#include "main/town/TownCommandEncount.hpp"

#pragma thumb on

inline twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerManager::getActionType()
{
    return *(TOWN_PLAYER_ACTION_TYPE*)((char*)this + 0x15E0);
}

int twn::TownCommandPartChange::isExec()
{
    return g_Global.shiftPartyMessage_;     // DQ VI: the part change flag is at 0x28
}

void twn::TownCommandPartChange::exec()
{
    // DQ VI: the party draw is at 0x98 (the TownPlayerManager layout is still DQ V's)
    ((TownPartyDraw*)((char*)&TownPlayerManager::getSingleton() + 0x98))->setWriggleCharaAll(0);
    if (TownPlayerManager::getSingleton().getActionType() == ACTION_TYPE_FALL) {
        CommandObjectDefineTownSystem::setPartChangeFall();
    } else {
        CommandObjectDefineTownSystem::setPartChangeNormal();
    }
}

int twn::TownCommandPartChange::isEnd()
{
    return true;
}

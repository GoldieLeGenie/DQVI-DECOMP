#include "ov001/town/main/system/TownSystemCommand.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownDamageFloor.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "main/btl/Encount.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/town/TownCommandEncount.hpp"

#pragma thumb on

int twn::TownCommandPlayerActionEncount::isExec()
{
    if (g_TownPlayerActionInfo.ice_ == 1) {
        TownDamageFloor::getSingleton().checkEncount();
        if (!status::g_StageAttribute.isEncount()) {
            return false;
        }
        if (btl::Encount::getSingleton()->enable_ == 0) {
            return false;
        }
        if (btl::Encount::getSingleton()->isEncounted()) {
            TownPlayerManager::getSingleton().setLock(true);
            return true;
        }
    }
    return false;
}

int twn::TownCommandPlayerActionEncount::isEnd()
{
    return true;
}

void twn::TownCommandPlayerActionEncount::exec()
{
    if (status::g_StageAttribute.isEncount() && btl::Encount::getSingleton()->enable_ != 0) {
        btl::Encount::getSingleton()->execDungeon();
        CommandObjectDefineTownSystem::setPlayerActionEncount();
    }
}

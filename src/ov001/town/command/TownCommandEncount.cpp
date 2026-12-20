#include "main/town/TownCommandEncount.hpp"
#include "main/btl/Encount.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "ov001/town/TownDamageFloor.hpp"
#include "ov001/town/TownPlayerManager.hpp"

#pragma thumb on

inline bool btl::Encount::isEnable()
{
    return enable_;
}

int twn::TownCommandEncount::isExec()
{
    TownDamageFloor::getSingleton().checkEncount();
    if (!status::g_StageAttribute.isEncount()) {
        return false;
    }
    if (!btl::Encount::getSingleton()->isEnable()) {
        return false;
    }
    if (btl::Encount::getSingleton()->isEncounted()) {
        TownPlayerManager::getSingleton().setLock(true);
        if (status::g_MenuStatusWork.kuchibueEncount_ == 1) {
            status::g_MenuStatusWork.kuchibueEncount_ = 0;
        }
        return true;
    }
    return false;
}

void twn::TownCommandEncount::exec()
{
    if (status::g_StageAttribute.isEncount() && btl::Encount::getSingleton()->isEnable()) {
        btl::Encount::getSingleton()->execDungeon();
        CommandObjectDefineTownSystem::setEncount();
    }
}

int twn::TownCommandEncount::isEnd()
{
    return true;
}

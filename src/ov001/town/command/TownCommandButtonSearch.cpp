#include "ov001/town/command/TownCommandButtonSearch.hpp"
#include "ov001/town/TownFurniture.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownSystem.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/Global.hpp"
#include "main/town/TownCommandEncount.hpp"
#include "main/window/MessageControl.hpp"

#pragma thumb on

inline twn::TownSystemScript& twn::TownSystem::getScriptSystem()
{
    return *(TownSystemScript*)((char*)this + 0x7F4);
}

int twn::TownCommandButtonSearch::isExec()
{
    if (dss::g_Pad.edge() & 1) {
        search_ = false;
        ido_ = false;
        script_ = false;
        if (!fadeEffector.isFadeEnd()) {
            return false;
        }
        TownPlayerManager& manager = TownPlayerManager::getSingleton();
        if (manager.checkScriptSearch() == true) {
            manager.setMenuSearch(false);
            TownSystem::getSingleton().getScriptSystem().scriptSearch_ = true;
            script_ = true;
            return true;
        }
        if (manager.checkSearchMapObj(false) == true) {
            search_ = true;
            return true;
        }
        if (manager.checkIdo()) {
            TownWindowSystem::getSingleton().openSystemMessage(0xc44a8, 1);
            ido_ = true;
            return true;
        }
    }
    return false;
}

void twn::TownCommandButtonSearch::exec()
{
    if (search_ == true) {
        CommandObjectDefineTownSystem::setMenuSearchProgram();
    } else if (script_ == true) {
        CommandObjectDefineTownSystem::setMenuSearchScript();
    } else {
        CommandObjectDefineTownSystem::setMenuSearchNone();
    }
}

int twn::TownCommandButtonSearch::isEnd()
{
    if (ido_ == true) {
        return true;
    }
    if (TownWindowSystem::getSingleton().isMessageStart()) {
        window::gMessageControl.setup();
        TownWindowSystem::getSingleton().setMessageFlag(false);
    }
    if (!TownFurnitureManager::getSingleton()->isActive() && window::gMessageControl.messageEnd_ == true) {
        return true;
    }
    return false;
}

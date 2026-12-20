#include "ov001/town/command/TownCommandMenuSearch.hpp"
#include "ov001/town/TownFurniture.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownSystem.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/town/TownCommandEncount.hpp"
#include "main/window/MessageControl.hpp"

#pragma thumb on

inline twn::TownSystemScript& twn::TownSystem::getScriptSystem()
{
    return *(TownSystemScript*)((char*)this + 0x7F4);
}

inline twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerManager::getActionType()
{
    return *(TOWN_PLAYER_ACTION_TYPE*)((char*)this + 0x15E0);
}

int twn::TownCommandMenuSearch::isExec()
{
    if (cmn::g_cmnPartyInfo.menuAction_ == cmn::MENU_SEARCH) {
        cmn::g_cmnPartyInfo.menuAction_ = cmn::MENU_ACTION_NONE;
        script_ = false;
        search_ = false;
        ido_ = false;
        TownPlayerManager& manager = TownPlayerManager::getSingleton();
        if (manager.checkScriptSearch() == true) {
            script_ = true;
            manager.setMenuSearch(true);
            TownSystem::getSingleton().getScriptSystem().scriptSearch_ = true;
            return true;
        }
        if (manager.checkSearchMapObj(true) == true) {
            search_ = true;
            return true;
        }
        TownWindowSystem& window = TownWindowSystem::getSingleton();
        if (manager.checkIdo()) {
            window.openSystemMessage();
            window.addCommonMessage(0xc44a8);
            ido_ = true;
            return true;
        }
        // DQ VI: 5 and 6 are the ship and the raft
        if (manager.getActionType() == 5 || manager.getActionType() == 6) {
            window.openSystemMessage();
            window.addCommonMessage(0xc44ab);
            window.addCommonMessage(0xc44bf);
        } else {
            window.openSystemMessage();
            window.addCommonMessage(0xc44a2);
            window.addCommonMessage(0xc44bd);
        }
        return true;
    }
    return false;
}

void twn::TownCommandMenuSearch::exec()
{
    if (search_ == true) {
        CommandObjectDefineTownSystem::setMenuSearchProgram();
    } else if (script_ == true) {
        CommandObjectDefineTownSystem::setMenuSearchScript();
    } else {
        CommandObjectDefineTownSystem::setMenuSearchNone();
    }
}

int twn::TownCommandMenuSearch::isEnd()
{
    if (ido_ == true) {
        return true;
    }
    if (!script_ && !search_) {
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

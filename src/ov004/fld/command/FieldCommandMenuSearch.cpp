#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldSymbolManager.hpp"
#include "ov004/fld/FieldSystem.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"


inline fld::FieldSystemScript& fld::FieldSystem::getScriptSystem()
{
    return *(FieldSystemScript*)((char*)this + 0x79C);
}

int fld::FieldCommandMenuSearch::isExec()
{
    if (cmn::g_cmnPartyInfo.menuAction_ == cmn::MENU_SEARCH) {
        script_ = 0;
        cmn::g_cmnPartyInfo.menuAction_ = cmn::MENU_ACTION_NONE;
        FieldPlayerManager& manager = FieldPlayerManager::getSingleton();
        if (manager.checkScriptSearch() == true) {
            script_ = 1;
            FieldSystem::getSingleton()->getScriptSystem().search_ = 1;
            return true;
        }
        if (manager.getFieldAction()->search() == 0) {
            switch (fld::g_FieldPlayerInfo.rideType_) {
            case 0:
                FieldSymbolManager::getSingleton().nothingMessage(0x38);
                break;
            case 1:
            case 2:
                FieldSymbolManager::getSingleton().nothingMessage(0x39);
                break;
            case 3:
                FieldSymbolManager::getSingleton().nothingMessage(0x3a);
                break;
            case 4:
                FieldSymbolManager::getSingleton().nothingMessage(0x3c);
                break;
            case 5:
                FieldSymbolManager::getSingleton().nothingMessage(0x3b);
                break;
            case 6:
                FieldSymbolManager::getSingleton().nothingMessage(0x3d);
                break;
            }
        }
        return true;
    }
    return false;
}

int fld::FieldCommandMenuSearch::isEnd()
{
    return true;
}

void fld::FieldCommandMenuSearch::exec()
{
    if (script_ == 1) {
        CommandObjectDefineFieldSystem::setMenuSearchScript();
    } else {
        CommandObjectDefineFieldSystem::setMenuSearchNone();
    }
}

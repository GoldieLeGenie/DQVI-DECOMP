#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/dss/Pad.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldSystem.hpp"
#include "nitro/pad.h"

inline fld::FieldSystemScript& fld::FieldSystem::getScriptSystem()
{
    return *(FieldSystemScript*)((char*)this + 0x79C);
}

int fld::FieldCommandButtonSearch::isExec()
{
    if (dss::g_Pad.edge() & PAD_BUTTON_A) {
        script_ = 0;
        if (FieldPlayerManager::getSingleton().checkScriptSearch() == true) {
            script_ = 1;
            FieldSystem::getSingleton()->getScriptSystem().search_ = 1;
            return true;
        }
        return FieldPlayerManager::getSingleton().getFieldAction()->search();
    }
    return false;
}

int fld::FieldCommandButtonSearch::isEnd()
{
    return true;
}

void fld::FieldCommandButtonSearch::exec()
{
    if (script_ == 1) {
        CommandObjectDefineFieldSystem::setButtonSearchScript();
    } else {
        CommandObjectDefineFieldSystem::setButtonSearch();
    }
}

#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/Global.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/window/MenuStateControl.hpp"
#include "nitro/pad.h"

int fld::FieldCommandMenu::isExec()
{
    if (dss::g_Pad.edge() & PAD_BUTTON_X) {
        if (!fadeEffector.isFadeEnd()) {
            return false;
        }
        if (status::g_StageAttribute.isOpenMenuDisable() == true) {
            return false;
        }
        window::gMenuStateControl.setupTownMenu();
        return true;
    }
    return false;
}

void fld::FieldCommandMenu::exec()
{
    CommandObjectDefineFieldSystem::setXmenu();
}

int fld::FieldCommandMenu::isEnd()
{
    return window::gMenuStateControl.menuEnd_;
}

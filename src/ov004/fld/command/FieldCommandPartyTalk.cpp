#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/Global.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/window/MenuStateControl.hpp"
#include "nitro/pad.h"

int fld::FieldCommandPartyTalk::isExec()
{
    if (dss::g_Pad.edge() & PAD_BUTTON_B) {
        if (!fadeEffector.isFadeEnd()) {
            return false;
        }
        window::gMenuStateControl.townMenu_ = 4;
        status::g_MenuStatusWork.bookingFlag_ = 5;
        return true;
    }
    return false;
}

void fld::FieldCommandPartyTalk::exec()
{
    CommandObjectDefineFieldSystem::setPartyTalk();
}

int fld::FieldCommandPartyTalk::isEnd()
{
    return true;
}

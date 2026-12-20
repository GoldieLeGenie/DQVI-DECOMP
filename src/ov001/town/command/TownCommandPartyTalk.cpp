#include "ov001/town/command/TownCommandPartyTalk.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/Global.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/town/TownCommandEncount.hpp"
#include "main/window/MenuStateControl.hpp"
#include "nitro/pad.h"

#pragma thumb on

int twn::TownCommandPartyTalk::isExec()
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

void twn::TownCommandPartyTalk::exec()
{
    CommandObjectDefineTownSystem::setPartyTalk();
}

int twn::TownCommandPartyTalk::isEnd()
{
    return true;
}

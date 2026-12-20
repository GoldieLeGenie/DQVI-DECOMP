#include "ov001/town/command/TownCommandBookingTownMenu.hpp"
#include "main/town/TownCommandEncount.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/window/MenuStateControl.hpp"

#pragma thumb on

int twn::TownCommandBookingTownMenu::isExec()
{
    if (status::g_MenuStatusWork.bookingFlag_ == 5) {
        status::g_MenuStatusWork.bookingFlag_ = 0;
        window::gMenuStateControl.setupTownMenu();
        return true;
    }
    return false;
}

void twn::TownCommandBookingTownMenu::exec()
{
    CommandObjectDefineTownSystem::setReturnNormalMenu();
}

int twn::TownCommandBookingTownMenu::isEnd()
{
    return window::gMenuStateControl.menuEnd_;
}

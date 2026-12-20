#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/window/MenuStateControl.hpp"

int fld::FieldCommandBookingTownMenu::isExec()
{
    if (status::g_MenuStatusWork.bookingFlag_ == 5) {
        status::g_MenuStatusWork.bookingFlag_ = 0;
        window::gMenuStateControl.setupTownMenu();
        return true;
    }
    return false;
}

void fld::FieldCommandBookingTownMenu::exec()
{
    CommandObjectDefineFieldSystem::setReturnNormalMenu();
}

int fld::FieldCommandBookingTownMenu::isEnd()
{
    return window::gMenuStateControl.menuEnd_;
}

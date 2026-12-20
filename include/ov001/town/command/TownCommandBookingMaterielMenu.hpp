#pragma once
#include <globaldefs.h>
#include "main/dss/CommandObject.hpp"

namespace twn {
    // DQ VI (iOS twn::TownCommandBookingMaterielMenu): opens the materiel menu booked by g_MenuStatusWork.bookingFlag_
    struct TownCommandBookingMaterielMenu : args::CommandObject {
        int fade_;                                  // 0x04 the menu is waiting for a fade
        int fadeCount_;                             // 0x08

        TownCommandBookingMaterielMenu();
        virtual int isExec();
        virtual int isEnd();
        virtual void exec();
        bool execOogoe(int booking);                // booking 13..18: the shop of the entry
    };
}

#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"

namespace twn {
    struct TownPartyDraw;
    struct TownPartyAction;

    // DQ VI (iOS twn::TownActionBase): base of the town player's actions (weak vtable 0x02156590, emitted by
    // TownPlayerAction's constructor) and the party shared by them
    struct TownActionBase : cmn::ActionBase {
        static TownPartyAction* party_;
        static TownPartyDraw* partyDraw_;

        static void setPartyAction(TownPartyAction& party);
        static void setPartyDraw(TownPartyDraw& partyDraw);
    };
}

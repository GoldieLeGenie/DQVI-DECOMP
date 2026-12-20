#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"

namespace twn {
    // DQ VI: walking (the action state is kept in g_TownPlayerActionInfo), vtable 0x02156448
    struct TownActionWalk : TownActionBase {
        virtual void execute();
        virtual void setupAction();
        virtual void endAction();
    };
}

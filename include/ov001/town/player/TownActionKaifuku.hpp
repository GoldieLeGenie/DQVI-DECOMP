#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"

namespace twn {
    // DQ VI: stepping on a healing floor, vtable 0x02156460
    struct TownActionKaifuku : TownActionBase {
        int counter_;                               // 0x0C

        virtual void execute();
        virtual void setupAction();
    };
}

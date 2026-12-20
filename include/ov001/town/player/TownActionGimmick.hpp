#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"

namespace twn {
    // DQ VI: the player is moved by a TownGimmickManager gimmick, vtable 0x02156478
    struct TownActionGimmick : TownActionBase {
        virtual void execute();
        virtual void setupAction();
    };
}

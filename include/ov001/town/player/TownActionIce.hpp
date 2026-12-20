#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"

namespace twn {
    // DQ VI (iOS twn::TownActionIce): sliding on ice, vtable 0x02156644
    struct TownActionIce : TownActionBase {
        int unused_0c;                                 // 0x0C
        int count_;                                 // 0x10
        dss::Fix32Vector3 startPos_;                // 0x14
        int end_;                                   // 0x20

        virtual void execute();
        virtual void setupAction();
        virtual void endAction();
    };
}

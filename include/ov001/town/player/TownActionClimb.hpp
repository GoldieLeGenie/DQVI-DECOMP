#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"

namespace twn {
    // DQ VI (iOS twn::TownActionClimb): climbing a wall (ivy, ladder), vtable 0x02156ba8
    struct TownActionClimb : TownActionBase {
        int mode_;                                  // 0x0C 0: climb, 1: get off, 2: get on from the top, 3: wait for the party
        int unused_10;                                 // 0x10

        virtual void execute();
        virtual void setupAction();
        virtual void endAction();
        dss::Fix32Vector3 getMoveVector(unsigned short dirIdx);
        void normalMove();
    };
}

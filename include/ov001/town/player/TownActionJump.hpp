#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "main/cmn/MoveBase.hpp"

namespace twn {
    // DQ VI (iOS twn::TownActionJump): jumping down (or up) a ledge, vtable 0x02156c14
    struct TownActionJump : cmn::ActionBase {
        cmn::MoveBase move_;                        // 0x0C
        dss::Fix32 jumpLength_;                     // 0x58
        dss::Fix32 jumpRate_;                       // 0x5C
        int jumpFrame_;                             // 0x60
        int mode_;                                  // 0x64 0: walk to the edge, 1: jump, 2: wait for the party
        int surfaceId_;                             // 0x68

        static const dss::Fix32 jumpLength;
        static const dss::Fix32 jumpRate;

        TownActionJump();
        virtual void execute();
        virtual void setupAction();
        virtual void endAction();
        void setMoveNormal();
    };
}

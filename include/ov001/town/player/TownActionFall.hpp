#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"

namespace twn {
    // DQ VI (iOS twn::TownActionFall): falling down (holes, ledges), vtable 0x02156bdc
    struct TownActionFall : TownActionBase {
        int counter_;                               // 0x0C
        int moveMode_;                              // 0x10 0: fall start (move to the camera target), 1: fall with collision
        int unused_14;                                 // 0x14
        int partyMove_;                             // 0x18
        int sePlay_;                                // 0x1C
        dss::Fix32Vector3 cameraPos_;               // 0x20
        dss::Fix32Vector3 vecXZ_;                   // 0x2C

        virtual void execute();
        virtual void setupAction();
        virtual void endAction();
        void setDefaultAction();
        void setCollFall();
        void setFixXZ();
        void exexFallStart();
        void execFallColl();
    };
}

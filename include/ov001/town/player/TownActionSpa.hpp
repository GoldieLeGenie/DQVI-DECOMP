#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"

namespace twn {
    // DQ VI (iOS twn::TownActionSpa): walking around inside a hot spring (pushed along its edges), vtable 0x02156bf4
    struct TownActionSpa : TownActionBase {
        enum MOVE_STATE {
            MOVE_STATE_0 = 0,
            MOVE_STATE_1 = 1,
            MOVE_STATE_2 = 2,
            MOVE_STATE_3 = 3,
        };

        dss::Fix32Vector3 corner_[4];               // 0x0C corners of the spa polygon (x/z)
        dss::Fix32Vector3 normal_[4];               // 0x3C
        dss::Fix32Vector3 moveVec_;                 // 0x6C
        MOVE_STATE state_;                          // 0x78

        virtual void execute();
        virtual void setupAction();
        virtual void endAction();
        bool isNextState(MOVE_STATE state);
        dss::Fix32Vector3 getSpaMoveVec(MOVE_STATE state);
        dss::Fix32Vector3 getNextVec(MOVE_STATE state);
    };
}

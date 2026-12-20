#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"

namespace twn {
    // DQ VI (iOS names): sliding floor
    struct TownActionSube : TownActionBase {
        static const dss::Fix32 subeR;
        static const dss::Fix32 subeSpeed;
        static const int maxCount = 2;
        int subeDir4_;                              // 0x0C
        int prev_subeDir4_;                         // 0x10
        int count_;                                 // 0x14
        dss::Fix32Vector3 unused_18[4];                // 0x18
        virtual void execute();
        virtual void setupAction();
    };
}

#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"

namespace twn {
    // DQ VI (iOS names): failed Zoom (DQ V startCheck is now setupAction, DQ V update is in execute)
    struct TownActionRuraFailed : TownActionBase {
        enum {
            FAILED_RURA_UP1 = 0,
            FAILED_RURA_UP2 = 1,
            FAILED_RURA_TOP = 2,
            FAILED_RURA_DOWN1 = 3,
            FAILED_RURA_DOWN2 = 4,
        };

        int mode_;                                  // 0x0C
        int counter_;                               // 0x10
        dss::Fix32Vector3 startPos_;                // 0x14
        dss::Fix32Vector3 tempPos_;                 // 0x20
        short prev_dirIdx_;                         // 0x2C

        virtual void execute();
        virtual void setupAction();
        virtual void endAction();
    };
}

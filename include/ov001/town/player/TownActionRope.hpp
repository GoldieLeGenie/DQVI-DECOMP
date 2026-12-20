#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"

namespace twn {
    // DQ VI (iOS names): climbing a rope (DQ V startCheck is now setupAction, DQ V setup is setDefaultAction)
    struct TownActionRope : TownActionBase {
        enum ROPE_MOVE_TYPE {
            ROPE_MOVE = 0,
            DOWN_SIDE_GET_ON = 1,
            DOWN_SIDE_GET_OFF = 2,
            UP_SIDE_GET_ON = 3,
            UP_SIDE_GET_OFF = 4,
        };

        dss::Fix32 minY_;                           // 0x0C
        dss::Fix32 maxY_;                           // 0x10
        dss::Fix32Vector3 surfaceDir_;              // 0x14
        ROPE_MOVE_TYPE moveMode_;                   // 0x20

        virtual void execute();
        virtual void setupAction();
        void setDefaultAction();
        void setRopeSide();
        void ropeMove();
        void ropeMoveUpdate();
    };
}

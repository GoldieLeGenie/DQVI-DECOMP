#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"

namespace twn {
    // DQ VI: the Rura (Return) take-off, vtable 0x02156430
    struct TownActionRura : TownActionBase {
        static const int RULA_EFFECT = 0x392;

        dss::Fix32Vector3 tempPos_;                 // 0x0C
        dss::Fix32Vector3 startPos_;                // 0x18
        int counter_;                               // 0x24
        int sprite_;                                // 0x28

        virtual void execute();
        virtual void setupAction();
    };
}

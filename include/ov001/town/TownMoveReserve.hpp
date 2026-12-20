#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace twn {
    // DQ VI: 4 target positions reserved by the moving town characters (global at ov001 0x0216b85c)
    struct TownMoveReserve {
        struct Entry {
            dss::Fix32Vector3 position;             // 0x00
            signed char owner;                      // 0x0C -1: free
            signed char state;                      // 0x0D
        };

        // DQ VI: move state of the town character (TownCharacterBase + 0x94), layout not known yet
        struct MoveState {
            char moveParams_[0x44];                      // 0x00
            short count_;                           // 0x44
            short rotCounter_;                           // 0x46
            unsigned short flag_;                   // 0x48
        };

        Entry entry_[4];                            // 0x00

        void initialize();                          // 0x02140a38
        int reserve(char owner);                    // index of the entry taken by owner
        void release(int index);
        void check(int index, dss::Fix32Vector3& pos, MoveState* move);   // gives the reserved position once reached (state 2)
    };

    extern TownMoveReserve g_TownMoveReserve;
}

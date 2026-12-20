#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace twn {
    // DQ VI: a cosine move between two points (a character going up and down), 0x38 bytes
    struct TownUpAndDown {
        static const int FLAG_STOP = 1;
        static const int FLAG_END = 2;

        dss::Fix32Vector3 top_;                     // 0x00
        dss::Fix32Vector3 bottom_;                  // 0x0C
        dss::Fix32Vector3 origin_;                  // 0x18
        dss::Fix32Vector3 position_;                // 0x24
        short counter_;                             // 0x30
        short frame_;                               // 0x32 0: free
        dss::BitFlag<unsigned char> flag_;          // 0x34

        void initialize();
        void set(dss::Fix32Vector3& origin, dss::Fix32Vector3& bottom, dss::Fix32Vector3& top, short frame);
        dss::Fix32Vector3 execute(dss::Fix32Vector3& pos, int add);
        void move(dss::Fix32Vector3& pos);
        void setEnd();
        void setStop(int flag);
    };

    // DQ VI: the 8 up-and-down moves of the town characters (global at ov001 0x0216b89c)
    struct TownUpAndDownManager {
        static const int MOVE_MAX = 8;

        TownUpAndDown move_[MOVE_MAX];              // 0x000

        void initialize();
        void terminate();
        int add(dss::Fix32Vector3 pos, dss::Fix32Vector3 top, int frame);
    };

    extern TownUpAndDownManager g_TownUpAndDown;
}

#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"

namespace twn {
    struct TownKaidan {
        int objectId;                               // 0x00
        dss::Fix32Vector3 center;                   // 0x04
        dss::Fix32Vector3 normal;                   // 0x10
        dss::Fix32Vector3 pos1;                     // 0x1C
        dss::Fix32Vector3 pos2;                     // 0x28
    };

    // DQ VI: going up a staircase (the moves of the DQ V TownActionKaidan), vtable 0x02156a84
    struct TownActionKaidan : TownActionBase {
        enum KAIDAN_MOVE_TYPE {
            KAIDAN_MOVE_BACK = 0,
            KAIDAN_MOVE_SIDE = 1,
            KAIDAN_MOVE_FRONT = 2,
            KAIDAN_MOVE_UP = 3,
            KAIDAN_MOVE_NOT_EXIT = 4,
            KAIDAN_MOVE_STOP = 5,
        };

        TownKaidan upKaidan_;                       // 0x0C
        int moveType_;                              // 0x40

        static const dss::Fix32 kaidanF;
        static const dss::Fix32 kaidanUp;
        static const dss::Fix32 sideSearchL;

        virtual void execute();
        virtual void setupAction();
        void setKaidanByObject(TownKaidan& kaidan, int id, dss::Fix32Vector3& pos);
        void checkKaidanSide(dss::Fix32Vector3& mVec, dss::Fix32Vector3& target, dss::Fix32& length);
        void checkKaidanMoveStart();
    };
}

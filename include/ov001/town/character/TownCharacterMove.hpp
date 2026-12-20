#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/cmn/MoveBase.hpp"

namespace twn {
    // DQ VI (iOS twn::TownCharacterMove): the area move of the DQ V TownCharacterBase, used by the DQ VI town characters
    // DQ VI: a cmn::MoveBase (the TownCharacterBase ctor inlines its implicit ctor) + area move speed/dir.
    // The area move keeps the area max in targetPos_, the min in startPos_, the wall limit in endMoveFrame_,
    // its counter in moveCounter_ and the endless rotation speed in rotIdx_.vy.
    struct TownCharacterMove : cmn::MoveBase {
        dss::Fix32 speed_;                          // 0x4C
        short dir_;                                 // 0x50

        void setMoveArea(dss::Fix32Vector3 min, dss::Fix32Vector3 max, int speed);
        bool execAreaMove(dss::Fix32Vector3& pos, dss::Fix32Vector3& newPos, short& dir, int collCheck, int stageColl, int playerCheck);
        void checkMoveColl(dss::Fix32Vector3& pos1, dss::Fix32Vector3& pos2, dss::Fix32& ret, dss::Fix32& min, dss::Fix32 speed);
        void setEndlessRot(short rot);
        void execEndlessRot(short& rot);
    };
}

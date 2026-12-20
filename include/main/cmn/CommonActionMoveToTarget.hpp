#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/dss/DssUtils.hpp"

namespace cmn
{
    struct CommonActionMoveToTarget : ActionBase {
        enum MOVE_TYPE {
            MOVE_TO_TARGET = 0,
            MOVE_TO_FIRST = 1,
            MOVE_END = 2,
        };

        PlayerManager* playerManager_;          // 0x0C
        dss::Fix32Vector3 target_;              // 0x10
        dss::Fix32Vector3 startPos_;            // 0x1C
        dss::Fix32Vector3 nowPos_;              // 0x28
        dss::Fix32Vector3 moveVec_;             // 0x34
        dss::Fix32 speed_;                      // 0x40
        int moveType_;                          // 0x44
        int drawType_;                          // 0x48
        int nextAction_;                        // 0x4C
        int partyMoveFlag_;                     // 0x50
        MOVE_TYPE moveMode_;                    // 0x54
        int eraseFlag_;                         // 0x58
        int count_;                             // 0x5C

        virtual void execute();
        int update();
        void setAction(dss::Fix32Vector3& start, dss::Fix32Vector3& target, dss::Fix32 speed, int moveType, int drawType, int nextAction);
        int getNextAction();
        void drawAllExec();
        void drawEraseExec(int start);
    };

    extern CommonActionMoveToTarget gMoveToTarget;
} // namespace cmn

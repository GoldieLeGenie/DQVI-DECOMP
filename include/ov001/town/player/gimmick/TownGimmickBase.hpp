#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/status/GameFlag.hpp"

namespace twn {
    // DQ VI (iOS twn::TownGimmickBase): a gimmick driven by map uids and state flags, vtable 0x02156490
    struct TownGimmickBase {
        enum {
            STATE_MAX = 9,
        };

        // vtable                                   // 0x00
        dss::Flag state_[STATE_MAX];                // 0x04
        int stateCount_;                            // 0x28
        int uidStart_;                              // 0x2C
        int uidEnd_;                                // 0x30
        int surfaceType_;                           // 0x34
        status::GameFlag flag_;                     // 0x38
        int lastUid_;                               // 0xB8

        TownGimmickBase();
        void setup();
        virtual void putUp();
        virtual void useGlobalSetup(int index);
        virtual void execute();
        virtual int isEnd();
        virtual void setAnimation(int uid, int index) = 0;
        int isStart();
        int set(int uid, int surfaceId, int index);
        int getStateIndex(int uid);
        void setUid(int start, int end);
        void pushState(unsigned int state);
    };

    // DQ VI (iOS twn::TownGimmickTrap), vtable 0x021564ac
    struct TownGimmickTrap : TownGimmickBase {
        TownGimmickTrap();
        virtual void setAnimation(int uid, int index);
    };

    // DQ VI (iOS twn::TownGimmickIceKanb): the ice sign gimmick, vtable 0x02156bc0
    struct TownGimmickIceKanb : TownGimmickBase {
        int putUp_;                                 // 0xBC 1 once putUp is done (setAnimation plays the SE)
        int end_;                                   // 0xC0

        TownGimmickIceKanb();
        virtual void putUp();
        int getStateNo(int uid);
        virtual void execute();
        virtual int isEnd();
        virtual void setAnimation(int uid, int index);
    };

    // DQ VI (iOS twn::TownGimmickSaint): the saint statues gimmick, vtable 0x02156c54
    struct TownGimmickSaint : TownGimmickBase {
        int saintUid_[4];                           // 0xBC
        int mode_;                                  // 0xCC 0: player moves, 1: wait, 2: complete
        int counter_;                               // 0xD0
        int offUid_;                                // 0xD4
        int onUid_;                                 // 0xD8

        TownGimmickSaint();
        virtual void putUp();
        virtual void execute();
        virtual int isEnd();
        virtual void setAnimation(int uid, int index);
        bool isCompleat();
    };
}

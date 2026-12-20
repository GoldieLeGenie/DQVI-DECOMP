#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "ov002/curling/CurlingEntityCollection.hpp"

namespace curling {
    // DQ VI (ov002, iOS name): collisions of the curling entities
    struct CurlingCollCheck {
        enum { COLL_MAX = 2, FLOOR_MAX = 3, PIN_MAX = 10 };

        // collisions of one pin
        struct PinHitInfo {
            int hit_;                           // 0x00
            int moved_;                         // 0x04 momentum already given this frame
            int hitPin_[PIN_MAX + 1];           // 0x08 pins hit (the last one is the stone)

            void clear();
        };

        dss::Fix32 pinToPinRate_;               // 0x000
        dss::Fix32 stoneToPinRate_;             // 0x004
        dss::Fix32 unusedRate_;                      // 0x008
        int wallUid_[COLL_MAX];                 // 0x00C
        dss::Fix32 wallDist_[COLL_MAX];         // 0x014
        int commonObjId_[COLL_MAX];             // 0x01C
        dss::Fix32 commonObjDist_[COLL_MAX];    // 0x024
        int cliffUid_[COLL_MAX];                // 0x02C
        dss::Fix32 cliffDist_[COLL_MAX];        // 0x034
        int kekkaiUid_[COLL_MAX];               // 0x03C
        dss::Fix32 kekkaiDist_[COLL_MAX];       // 0x044
        int floorUid_[FLOOR_MAX];               // 0x04C
        int stampUid_[COLL_MAX];                // 0x058
        int pinCheck_;                          // 0x060
        int stoneToPinCheck_;                   // 0x064
        PinHitInfo pinHit_[PIN_MAX];            // 0x068
        CurlingEntity* pins_[PIN_MAX];          // 0x270

        CurlingCollCheck();
        static CurlingCollCheck* getSingleton();
        void initialize();
        void dataClear();
        void initializePinCheck();
        void setKekkaiColl(int uid, dss::Fix32 dist);
        void setWallColl(int uid, dss::Fix32 dist);
        void setCommonObjColl(int poly, dss::Fix32 dist);
        void setCliffColl(int uid, dss::Fix32 dist);
        void collCheck();
        void setCollData(int stone);
        void allPinCheck();
        void setFloor(int index);
        void setStamp(int index);
        void setFall(int index);
        void setPinMormentum(int uid, int index);      // (sic, iOS name)
        void setPinToPinMormentumVector(int a, int b, dss::Fix32 rateA, dss::Fix32 rateB);
        void setStoneToPinMormentumVector(int index, dss::Fix32 rate);
        void setNoCheckStoneToPin();
    };
}

#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace dq6 {
    // DQ VI (iOS dq6::KEY_TYPE)
    enum KEY_TYPE {
        KEY_NONE = 0,
        KEY_TOUZOKU = 1,                        // item 0xfb
        KEY_MAHOU = 2,                          // item 0xfc
        KEY_SAIGO = 3,                          // item 0xfd
        KEY_ROUYA = 4,                          // item 0xf9
    };
}

namespace twn {
    // DQ VI (iOS twn::TownPlayerActionInfo): the town player's action state (layout only partly known)
    struct TownPlayerActionInfo {
        enum DOOR_OPEN_TYPE {
            DOOR_OPEN_KEY = 1,
            DOOR_OPEN_EVENT = 2,
            DOOR_NOT_OPEN_KEY = 3,
            DOOR_NOT_OPEN_EVENT = 4,
            DOOR_LOCK = 5,
            DOOR_NONE = 8,                      // getEventDoorType: not an event door
        };

        struct EVENT_DOOR {
            int uid;                            // 0x0
            DOOR_OPEN_TYPE type;                // 0x4
        };

        dss::Fix32 defaultDistance_;            // 0x000
        dss::Fix32 walkSpeed_;                  // 0x004
        dss::Fix32 walkCollR_;                  // 0x008
        dss::Fix32 walkPreCollR_;               // 0x00C
        dss::Fix32 walkSearchR_;                // 0x010
        dss::Fix32 normalNpcR_;                 // 0x014
        dss::Fix32 ikadaRadius_;                // 0x018 get-on distance of the raft (+ getOnRadius_)
        dss::Fix32 vehicleGetDownR_;            // 0x01C
        dss::Fix32 getOnRadius_;                // 0x020
        dss::Fix32 shipRadius_;                 // 0x024 get-on distance of the ship (+ getOnRadius_)
        dss::Fix32 moveSpaSpeed_;               // 0x028
        dss::Fix32 fallSpeed_;                  // 0x02C
        dss::Fix32 normalNpcCollR_;             // 0x030 squared distance kept by the area moves (set by TownActionWalk)
        int searchObjectId_;                    // 0x034
        int searchPolyNo_;                      // 0x038
        int floorMapUid_;                       // 0x03C
        int floorSurfaceId_;                    // 0x040
        int surfaceId12_;                       // 0x044 hit surface of type 12
        int surfaceId5_;                        // 0x048 hit surface of type 5
        int fallRequest_;                       // 0x04C 1: fall (isFlallAction resets it), also climbing down
        int fallFromAction_;                             // 0x050
        int gimmick_;                           // 0x054
        int doorAction_;                        // 0x058
        int jumpLock_;                          // 0x05C
        int climbUp_;                           // 0x060 set by isClimbAction
        int kaifukuLock_;                       // 0x064
        int falling_;                             // 0x068
        int ruraFailed_;                             // 0x06C
        int doorObjectId_;                      // 0x070 door object found by execSetDoorInfo
        int prevFloorSurfaceId_;                // 0x074
        int prevFloorMapUid_;                   // 0x078
        int unused_7c;                             // 0x07C
        char unused_80[0x20];                      // 0x080
        int eventDoorCount_;                    // 0x0A0
        EVENT_DOOR eventDoor_[15];              // 0x0A4
        int eventMess_;                         // 0x11C
        int ikadaScriptMove_;                   // 0x120 the raft's script move (0: none, 1: get on, 2: get off)
        dss::Fix32Vector3 ikadaScriptTarget_;   // 0x124
        int kaidanObjId_;                       // 0x130 the stairs object climbed last
        int kaidanPolyNo_;                      // 0x134
        int ikadaUid_;                          // 0x138 -1: no raft
        int shipUid_;                           // 0x13C -1: no ship
        int shipSubUid_;                        // 0x140 second ship object (map uid 0x1f2)
        int spa_;                               // 0x144 1 during TownActionSpa
        int ice_;                            // 0x148
        int climbEndShadow_;                            // 0x14C
        dss::Fix32 climbPosZ_;                     // 0x150
        int climbEndSteps_;                            // 0x154

        static const dss::Fix32 walkSpeed;
        static const dss::Fix32 walkCollR;
        static const dss::Fix32 normalNpcCollR;
        static const dss::Fix32 walkSearchR;
        static const dss::Fix32 walkPreCollR;
        static const dss::Fix32 ikadaR;
        static const dss::Fix32 vehicleGetDownR;
        static const dss::Fix32 vehicleGetOnR;
        static const dss::Fix32 shipR;
        static const dss::Fix32 moveSpaSpeed;
        static const dss::Fix32 fallSpeed;
        static const dss::Fix32 defaultDistance;

        TownPlayerActionInfo();
        ~TownPlayerActionInfo();
        dss::Fix32 getIkadaRadius();            // inline
        dss::Fix32 getGetOnRadius();            // inline
        dss::Fix32 getShipRadius();             // inline
        void initialize();
        void setAllMoveInfo();
        void clearActionInfo();
        void setNormalNpcCollR(dss::Fix32 r);
        void execMove(const dss::Fix32Vector3& nowPos, const dss::Fix32Vector3& nextPos, short nowIdx, short nextIdx);  // 0x02142f6c
        void setEventDoor(int uid, DOOR_OPEN_TYPE type);
        DOOR_OPEN_TYPE getEventDoorType(int uid);
    };

    // DQ VI (iOS twn::TownPlayerActionUtil)
    struct TownKaidan;

    struct TownPlayerActionUtil {
        void setKaidanByObject(TownKaidan& kaidan, int id, dss::Fix32Vector3& pos);   // 0x021430ec
        int getDoorType(int commonId);
        dq6::KEY_TYPE getHaveKeyType();
        dq6::KEY_TYPE getDoorKeyType(int commonId);
        int getDoorObjectIdBySurface();
        int getDoorObjectId();
        void setupShipObject();
        void setupIkadaObject();
        int execSetDoorInfo();                      // 0x0214366c
        bool isOpenDoor(dq6::KEY_TYPE haveKey, dq6::KEY_TYPE doorKey, TownPlayerActionInfo::DOOR_OPEN_TYPE type);
        void setupDoorObject();
        bool isKaidanDown();
        void upKaidanLinkLock();                    // 0x02143aac
        int getInpasMapObj();
        void setIkadaDataByScript(int name, dss::Fix32Vector3& pos);
        bool isPolyInsideAxisX(int polyNo, dss::Fix32Vector3& pos);
    };

    extern TownPlayerActionInfo g_TownPlayerActionInfo;
    extern TownPlayerActionUtil g_TownPlayerActionUtil;
}

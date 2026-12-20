#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"

namespace twn {
    // DQ VI (iOS names): opening a door (the open checks moved to TownPlayerActionUtil)
    struct TownActionDoor : TownActionBase {
        enum DOOR_TYPE {
            DOOR_S = 1,
            DOOR_W = 2,
            DOOR_T = 3,
        };

        DOOR_TYPE doorType_;                        // 0x0C TownPlayerActionUtil::getDoorType
        int unused_10;                                 // 0x10
        int wDoor1_ObjNo_;                          // 0x14
        int wDoor2_ObjNo_;                          // 0x18
        int sDoor_ObjNo_;                           // 0x1C
        int tDoor_ObjNo_;                           // 0x20
        int counter_;                               // 0x24
        int backupObj_;                             // 0x28
        int scriptDoor1Uid_;                        // 0x2C
        int scriptDoor2Uid_;                        // 0x30
        int scriptType_;                            // 0x34
        int wDoor1Open_;                            // 0x38
        int wDoor2Open_;                            // 0x3C

        virtual void execute();
        virtual void setupAction();
        void setDoorS(int objectId);
        void setDoorT(int objectId);
        void setDoorW(int objectId);
        void scriptOpen(int uid1, int uid2, int type);
        bool scriptEnd();
        void setDoorFlag(int uid, int type, bool flag);
    };
}

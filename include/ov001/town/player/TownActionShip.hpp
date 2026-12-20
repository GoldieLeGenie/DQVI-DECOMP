#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"
#include "main/cmn/VehicleBase.hpp"

namespace twn {
    // DQ VI (iOS names): the ship (DQ V startCheck is in setupAction, DQ V update is in execute)
    struct TownActionShip : TownActionBase {
        enum SHIP_MOVE_MODE {
            SHIP_MOVE = 0,
            GET_ON_SHIP = 1,
            SHIP_MOVE_TO = 2,
            SHIP_DOCKED_AT = 3,
            GET_OFF_SHIP = 4,
        };

        int shipObjectId_;                          // 0x0C
        int shipNamiObjectId_;                      // 0x10
        int namiAlpha_;                             // 0x14
        int olgNamiAlpha_;                          // 0x18
        dss::Fix32Vector3 shipPosition_;            // 0x1C
        dss::Fix32Vector3 prevShipPosition_;        // 0x28
        dss::Fix32Vector3 shipNamiPosition_;        // 0x34
        short prevShipDirection_;                   // 0x40
        short shipDirection_;                       // 0x42
        SHIP_MOVE_MODE moveMode_;                   // 0x44
        dss::Fix32Vector3 shipVec_;                 // 0x48
        dss::Fix32Vector3 dockedatPos_;             // 0x54
        dss::Fix32 dockedLen_;                      // 0x60
        short dockedDirIdx_;                        // 0x64
        dss::Fix32Vector3 targetPos_;               // 0x68
        int ctrSurfacePoly_;                        // 0x74
        int ctrSurfaceId_;                          // 0x78
        cmn::VehicleBase* vehicle_;                 // 0x7C TownVehicleManager::vehicle_

        virtual void execute();
        virtual void setupAction();
        virtual void endAction();
        void setDirection(short playerDir);
        void setShipNamiAlpha();
        void setShipPosition(dss::Fix32Vector3& pos);
        void shipMove();
        bool checkGetDown();
        bool checkCharaTalk();
        void setShipDataByScript(int nameId, dss::Fix32Vector3& pos, short idx);
    };
}

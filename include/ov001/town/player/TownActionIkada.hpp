#pragma once
#include <globaldefs.h>
#include "main/cmn/ActionBase.hpp"
#include "ov001/town/player/TownActionBase.hpp"
#include "main/cmn/VehicleBase.hpp"

namespace twn {
    // DQ VI (iOS names): the raft
    struct TownActionIkada : TownActionBase {
        enum {
            SCRIPT_NONE = 0,
            SCRIPT_GET_ON = 1,
            SCRIPT_GET_OFF = 2,
        };
        int ctrSurfaceId_;                          // 0x0C
        int ctrSurfacePoly_;                        // 0x10
        int counter_;                               // 0x14
        dss::Fix32Vector3 scriptTarget_;            // 0x18
        int moveMode_;                              // 0x24
        int script_;                                // 0x28
        cmn::VehicleBase* vehicle_;                 // 0x2C TownVehicleManager::raft_
        virtual void execute();
        virtual void setupAction();
        void setDefaultAction();
        void ikadaMove();
        void setIkadaPosition(dss::Fix32Vector3& pos);
    };
}

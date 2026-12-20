#pragma once
#include <globaldefs.h>
#include "main/cmn/VehicleBase.hpp"

namespace twn {
    // DQ VI (iOS twn::TownVehicleShip): vehicle record 0
    struct TownVehicleShip : cmn::VehicleBase {
        TownVehicleShip();
        ~TownVehicleShip();
        void setup();
        void cleanup();
    };

    // DQ VI (iOS twn::TownVehicleRaft): vehicle record 1
    struct TownVehicleRaft : cmn::VehicleBase {
        TownVehicleRaft();
        ~TownVehicleRaft();
        void setup();
        void cleanup();
    };

    // DQ VI (iOS twn::TownVehicleManager), ov001
    struct TownVehicleManager {
        TownVehicleShip vehicle_;               // 0x00
        TownVehicleRaft raft_;                  // 0x0C

        static TownVehicleManager* getSingleton();  // 0x0213bf14
        void initialize();
        void execute();
        void terminate();
    };
}

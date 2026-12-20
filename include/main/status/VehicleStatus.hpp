#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace status {
    // DQ VI (iOS VehicleStatus): where each vehicle waits
    struct VehicleStatus {
        struct Vehicle {
            int mapId_;                             // 0x00
            dss::Fix32Vector3 position_;            // 0x04
            short area_;                            // 0x10
        };

        Vehicle vehicle_[9];                        // 0x00 vehicle 2 is the ship (Status::setEventParty)

        VehicleStatus();
        ~VehicleStatus();
        void initialize();
        void setRuraLocation(int location);
        void initTownVehicleData();
    };
}

extern status::VehicleStatus g_Vehicle;

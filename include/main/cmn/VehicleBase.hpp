#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/status/VehicleStatus.hpp"

namespace cmn {
    // DQ VI (iOS cmn::VehicleBase): a vehicle (ship, carriage...) of the town or field vehicle manager, backed by its
    // VehicleStatus record
    struct VehicleBase {
        // vtable                               // 0x00 (setDirection, setPosition, setMapId)
        int enable_;                            // 0x04
        status::VehicleStatus::Vehicle* data_;  // 0x08

        virtual void setDirection(unsigned short dir);
        virtual void setPosition(dss::Fix32Vector3& pos);
        virtual void setMapId(int id);
        void setInstance(int index);
        void setup();
        void cleanup();
        dss::Fix32Vector3& getPosition();
        unsigned short getDirection();
        int getMapId();
    };
}

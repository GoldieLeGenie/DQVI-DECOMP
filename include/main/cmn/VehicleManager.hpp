#pragma once
#include <globaldefs.h>
#include "main/cmn/VehicleBase.hpp"

namespace cmn {
    // DQ VI (iOS cmn::VehicleManager)
    struct VehicleManager {
        static VehicleBase* getVehicle(int type);   // 0, 1: town; 2, 3, 6: field
        static short getMoveDiraction(dss::Fix32Vector3& from, dss::Fix32Vector3& to);
    };
}

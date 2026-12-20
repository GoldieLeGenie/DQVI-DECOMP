#include "ov004/fld/FieldActionCalculate.hpp"
#include "main/cmn/VehicleManager.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownVehicleManager.hpp"
#include "ov004/fld/FieldVehicleManager.hpp"

#pragma thumb on


cmn::VehicleBase* cmn::VehicleManager::getVehicle(int type)
{
    switch (type) {
    case 0:
        return &twn::TownVehicleManager::getSingleton()->vehicle_;
    case 1:
        return &twn::TownVehicleManager::getSingleton()->vehicle_;
    case 2:
        return &fld::FieldVehicleManager::getSingleton()->vehicleBase();
    case 3:
        return (VehicleBase*)((char*)fld::FieldVehicleManager::getSingleton() + 0x2C4);
    case 6:
        return (VehicleBase*)((char*)fld::FieldVehicleManager::getSingleton() + 0x73C);
    }
    return NULL;
}

short cmn::VehicleManager::getMoveDiraction(dss::Fix32Vector3& from, dss::Fix32Vector3& to)
{
    if (utl::PartUtility::isTownPart()) {
        dss::Fix32Vector3 vec = to - from;
        short dir;
        twn::TownActionCalculate::getIdxByVec(dir, vec);
        return dir;
    }
    dss::Fix32Vector3 vec = to - from;
    return fld::FieldActionCalculate::getDir8ByVector3(vec);
}

#include "main/status/VehicleStatus.hpp"
#include "main/status/GameFlag.hpp"
#include "main/leveldata/VehicleData.hpp"

inline dq6::level::VehicleData* dq6::level::VehicleData::getRecord(int index)
{
    return (VehicleData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

status::VehicleStatus g_Vehicle;

THUMB status::VehicleStatus::VehicleStatus()
{
    initialize();
}

THUMB void status::VehicleStatus::initialize()
{
    dss::Fix32Vector3 position;
    position.set(0, 0, 0);
    for (int i = 0; i < 9; i++) {
        vehicle_[i].position_ = position;
        vehicle_[i].area_ = 0;
        vehicle_[i].mapId_ = 0;
    }
}

THUMB void status::VehicleStatus::setRuraLocation(int location)
{
    dss::Fix32Vector3 position;
    position.vx.value = dq6::level::VehicleData::getRecord(location)->shipX;
    position.vy.value = dq6::level::VehicleData::getRecord(location)->shipY;
    unsigned short area = (char)((dq6::level::VehicleData::getRecord(location)->byte_1 & 0xE0) >> 5);
    if ((char)((dq6::level::VehicleData::getRecord(location)->byte_16 & 0x78) >> 3) == 0) {
        vehicle_[3].position_ = position;
        vehicle_[3].area_ = area;
        position.vx.value = dq6::level::VehicleData::getRecord(location)->carpetX;
        position.vy.value = dq6::level::VehicleData::getRecord(location)->carpetY;
        char carpetArea = dq6::level::VehicleData::getRecord(location)->byte_16 & 7;
        vehicle_[4].position_ = position;
        vehicle_[4].area_ = carpetArea;
    } else if ((char)((dq6::level::VehicleData::getRecord(location)->byte_16 & 0x78) >> 3) == 1) {
        if (!g_AreaFlag.check(0xF1)) {
            position.vx.value = dq6::level::VehicleData::getRecord(0x19)->shipX;
            position.vy.value = dq6::level::VehicleData::getRecord(0x19)->shipY;
            area = (char)((dq6::level::VehicleData::getRecord(0x19)->byte_1 & 0xE0) >> 5);
        }
        vehicle_[2].position_ = position;
        vehicle_[2].area_ = area;
    }
    initTownVehicleData();
}

THUMB void status::VehicleStatus::initTownVehicleData()
{
    dss::Fix32Vector3 position;
    vehicle_[0].position_ = position;
    vehicle_[0].area_ = 0;
    vehicle_[0].mapId_ = 0;
    vehicle_[1].position_ = position;
    vehicle_[1].area_ = 0;
    vehicle_[1].mapId_ = 0;
}

THUMB status::VehicleStatus::~VehicleStatus()
{
}

// not original: the static initializer calls the constructor
#pragma dont_inline on

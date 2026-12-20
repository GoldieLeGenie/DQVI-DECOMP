#include "main/leveldata/VehicleData.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::VehicleData* dq6::level::VehicleData::getRecord(int index)
{
    return (VehicleData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::VehicleData::filename_ = "data/leveldata/dq6ds_vehicles.dat";
ExcelBinaryData dq6::level::VehicleData::binary_;
void* dq6::level::VehicleData::addr_;
dss::File::LoadSwitch dq6::level::VehicleData::loadSwitch_;
char dq6::level::VehicleData::dataRegion[1320];

THUMB void dq6::level::VehicleData::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(47);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}

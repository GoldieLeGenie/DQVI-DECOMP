#include "main/leveldata/FukuroWeapon.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::FukuroWeapon* dq6::level::FukuroWeapon::getRecord(int index)
{
    return (FukuroWeapon*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::FukuroWeapon::filename_ = "data/leveldata/dq6ds_fukuro_weapon.dat";
ExcelBinaryData dq6::level::FukuroWeapon::binary_;
dss::File::LoadSwitch dq6::level::FukuroWeapon::loadSwitch_;
void* dq6::level::FukuroWeapon::addr_;

THUMB void dq6::level::FukuroWeapon::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(213);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::FukuroWeapon::cleanup()
{
    binary_.cleanup(addr_);
}

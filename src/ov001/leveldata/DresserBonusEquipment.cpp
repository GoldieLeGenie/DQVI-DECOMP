#include "ov001/leveldata/DresserBonusEquipment.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::DresserBonusEquipment::filename_ = "data/leveldata/dq6ds_dresser_bonus_equipment.dat";
ExcelBinaryData dq6::level::DresserBonusEquipment::binary_;
dss::File::LoadSwitch dq6::level::DresserBonusEquipment::loadSwitch_;
void* dq6::level::DresserBonusEquipment::addr_;

THUMB void dq6::level::DresserBonusEquipment::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(144);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::DresserBonusEquipment::cleanup()
{
    binary_.cleanup(addr_);
}

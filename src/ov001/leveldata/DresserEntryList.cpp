#include "ov001/leveldata/DresserEntryList.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::DresserEntryList::filename_ = "data/leveldata/dq6ds_dresser_entry_list.dat";
ExcelBinaryData dq6::level::DresserEntryList::binary_;
dss::File::LoadSwitch dq6::level::DresserEntryList::loadSwitch_;
void* dq6::level::DresserEntryList::addr_;

THUMB void dq6::level::DresserEntryList::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(145);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::DresserEntryList::cleanup()
{
    binary_.cleanup(addr_);
}

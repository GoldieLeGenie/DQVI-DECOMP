#include "main/leveldata/ActionTypeList.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::ActionTypeList* dq6::level::ActionTypeList::getRecord(int index)
{
    return (ActionTypeList*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::ActionTypeList::filename_ = "data/leveldata/dq6ds_action_type.dat";
ExcelBinaryData dq6::level::ActionTypeList::binary_;
void* dq6::level::ActionTypeList::addr_;
dss::File::LoadSwitch dq6::level::ActionTypeList::loadSwitch_;
char dq6::level::ActionTypeList::dataRegion[456];

THUMB void dq6::level::ActionTypeList::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(6);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}

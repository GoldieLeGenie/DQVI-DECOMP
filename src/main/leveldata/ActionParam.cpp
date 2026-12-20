#include "main/leveldata/ActionParam.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

const char* dq6::level::ActionParam::filename_ = "data/leveldata/dq6ds_action.dat";
ExcelBinaryData dq6::level::ActionParam::binary_;
void* dq6::level::ActionParam::addr_;
dss::File::LoadSwitch dq6::level::ActionParam::loadSwitch_;
char dq6::level::ActionParam::dataRegion[43200];

THUMB void dq6::level::ActionParam::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(5);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}

#include "main/leveldata/CLUTCode.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::CLUTCode* dq6::level::CLUTCode::getRecord(int index)
{
    return (CLUTCode*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::CLUTCode::filename_ = "data/leveldata/dq6ds_clut_code.dat";
ExcelBinaryData dq6::level::CLUTCode::binary_;
void* dq6::level::CLUTCode::addr_;
dss::File::LoadSwitch dq6::level::CLUTCode::loadSwitch_;
char dq6::level::CLUTCode::dataRegion[252];

THUMB void dq6::level::CLUTCode::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(35);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}

#include "main/leveldata/CurlingLevelData.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::CurlingItem* dq6::level::CurlingItem::getRecord(int index) { return (CurlingItem*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

const char* dq6::level::CurlingItem::filename_ = "data/leveldata/dq6ds_curling_item.dat";
ExcelBinaryData dq6::level::CurlingItem::binary_;
void* dq6::level::CurlingItem::addr_;
dss::File::LoadSwitch dq6::level::CurlingItem::loadSwitch_;
char dq6::level::CurlingItem::dataRegion[sizeof(dataRegion)];

THUMB void dq6::level::CurlingItem::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(0x66);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}

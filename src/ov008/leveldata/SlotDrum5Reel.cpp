#include "main/leveldata/SlotDrum.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::SlotDrum5Reel* dq6::level::SlotDrum5Reel::getRecord(int index) { return (SlotDrum5Reel*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

const char* dq6::level::SlotDrum5Reel::filename_ = "data/leveldata/dq6ds_slot_drum_5reel.dat";
ExcelBinaryData dq6::level::SlotDrum5Reel::binary_;
void* dq6::level::SlotDrum5Reel::addr_;
dss::File::LoadSwitch dq6::level::SlotDrum5Reel::loadSwitch_;
char dq6::level::SlotDrum5Reel::dataRegion[sizeof(dataRegion)];

THUMB void dq6::level::SlotDrum5Reel::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(0xae);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}

THUMB void dq6::level::SlotDrum5Reel::cleanup()
{
}

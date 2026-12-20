#include "main/leveldata/SlotDrum.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::SlotDrum3Reel* dq6::level::SlotDrum3Reel::getRecord(int index) { return (SlotDrum3Reel*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

const char* dq6::level::SlotDrum3Reel::filename_ = "data/leveldata/dq6ds_slot_drum_3reel.dat";
ExcelBinaryData dq6::level::SlotDrum3Reel::binary_;
void* dq6::level::SlotDrum3Reel::addr_;
dss::File::LoadSwitch dq6::level::SlotDrum3Reel::loadSwitch_;
char dq6::level::SlotDrum3Reel::dataRegion[sizeof(dataRegion)];

THUMB void dq6::level::SlotDrum3Reel::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(0xaf);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}

THUMB void dq6::level::SlotDrum3Reel::cleanup()
{
}

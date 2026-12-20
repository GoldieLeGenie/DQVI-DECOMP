#include "main/leveldata/PlayAction.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::PlayAction* dq6::level::PlayAction::getRecord(int index)
{
    return (PlayAction*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::PlayAction::filename_ = "data/leveldata/dq6ds_play_action.dat";
ExcelBinaryData dq6::level::PlayAction::binary_;
void* dq6::level::PlayAction::addr_;
dss::File::LoadSwitch dq6::level::PlayAction::loadSwitch_;
char dq6::level::PlayAction::dataRegion[340];

THUMB void dq6::level::PlayAction::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(12);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}

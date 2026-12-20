#include "main/leveldata/PlayerJob.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::PlayerJob* dq6::level::PlayerJob::getRecord(int index)
{
    return (PlayerJob*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::PlayerJob::filename_ = "data/leveldata/dq6ds_player_job.dat";
ExcelBinaryData dq6::level::PlayerJob::binary_;
void* dq6::level::PlayerJob::addr_;
dss::File::LoadSwitch dq6::level::PlayerJob::loadSwitch_;
char dq6::level::PlayerJob::dataRegion[0x428];

THUMB void dq6::level::PlayerJob::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(13);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}

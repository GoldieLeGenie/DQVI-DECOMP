#include "main/leveldata/ParticleData.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::ParticleData::filename_ = "data/leveldata/dq6ds_particle_data.dat";
ExcelBinaryData dq6::level::ParticleData::binary_;
void* dq6::level::ParticleData::addr_;
dss::File::LoadSwitch dq6::level::ParticleData::loadSwitch_;
char dq6::level::ParticleData::dataRegion[104];

THUMB void dq6::level::ParticleData::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(169);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}


#include "main/leveldata/PictureCharacter.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PictureCharacter::filename_ = "data/leveldata/dq6ds_picture_character.dat";
ExcelBinaryData dq6::level::PictureCharacter::binary_;
void* dq6::level::PictureCharacter::addr_;
dss::File::LoadSwitch dq6::level::PictureCharacter::loadSwitch_;
char dq6::level::PictureCharacter::dataRegion[132];

THUMB void dq6::level::PictureCharacter::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(167);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}


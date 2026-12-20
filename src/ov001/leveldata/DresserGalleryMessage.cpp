#include "ov001/leveldata/DresserGalleryMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::DresserGalleryMessage::filename_ = "data/leveldata/dq6ds_dresser_gallery_message.dat";
ExcelBinaryData dq6::level::DresserGalleryMessage::binary_;
dss::File::LoadSwitch dq6::level::DresserGalleryMessage::loadSwitch_;
void* dq6::level::DresserGalleryMessage::addr_;

THUMB void dq6::level::DresserGalleryMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(146);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::DresserGalleryMessage::cleanup()
{
    binary_.cleanup(addr_);
}

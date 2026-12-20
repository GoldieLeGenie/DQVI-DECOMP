#include "main/leveldata/CurlingCourceMenu.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::CurlingCourceMenu::filename_ = "data/leveldata/dq6ds_curling_cource_menu.dat";
ExcelBinaryData dq6::level::CurlingCourceMenu::binary_;
void* dq6::level::CurlingCourceMenu::addr_;
dss::File::LoadSwitch dq6::level::CurlingCourceMenu::loadSwitch_;
char dq6::level::CurlingCourceMenu::dataRegion[0x8c];

THUMB void dq6::level::CurlingCourceMenu::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(100);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::CurlingCourceMenu::cleanup()
{
}

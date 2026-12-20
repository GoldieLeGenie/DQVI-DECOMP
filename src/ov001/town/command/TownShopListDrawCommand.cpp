#include "ov001/town/command/TownShopListDrawCommand.hpp"
#include "ov001/town/TownImageShoplist.hpp"
#include "main/dss/GameSystemManager.hpp"
#include "main/dss/Pad.hpp"
#include "main/menu/TownShopMenu.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/town/TownCommandEncount.hpp"
#include "main/window/MapControl.hpp"
#include "main/window/ShoplistControl.hpp"

#pragma thumb on

inline int status::StageAttribute::getShopDataIndex()
{
    return shopDataIndex_;
}

int twn::TownShopListDrawCommand::isExec()
{
    int open = window::gShoplistControl.page_;
    if (open == false && (dss::g_Pad.edge() & 0x800) && !status::g_StageAttribute.isMapIcon()) {
        open = true;
    }
    if (open == true) {
        if (!status::g_StageAttribute.isShopIcon()) {
            window::gShoplistControl.page_ = false;
            return false;
        }
        if (status::g_StageAttribute.getShopDataIndex() == -1) {
            window::gShoplistControl.page_ = false;
            return false;
        }
        if (status::g_StageAttribute.isShopListDisable() == true) {
            window::gShoplistControl.page_ = false;
            return false;
        }
        for (int i = 0; i < 8; i++) {
            if (gTownShopMenu.setPage(i) == 1) {
                args::GameSystemManager::getSingleton().setDrawExclusion(0x10, true);
                window::gShoplistControl.imageMap_ = TownImageShoplist::getSingleton();
                window::gShoplistControl.setup();
                return true;
            }
        }
        window::gShoplistControl.page_ = false;
    }
    return false;
}

int twn::TownShopListDrawCommand::isEnd()
{
    if (window::gMapControl.mapEnd_ == false) {
        return false;
    }
    if (window::gShoplistControl.listEnd_ == true) {
        args::GameSystemManager::getSingleton().setDrawExclusion(0x10, false);
        return true;
    }
    return false;
}

void twn::TownShopListDrawCommand::exec()
{
    CommandObjectDefineTownSystem::setShopList();
}

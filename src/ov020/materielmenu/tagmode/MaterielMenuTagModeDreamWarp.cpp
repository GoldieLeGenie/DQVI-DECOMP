#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamWarp.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeRoot.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeList.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/leveldata/DreamResultList.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/MenuStatus.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on


inline dq6::level::DreamResultList* dq6::level::DreamResultList::getRecord(int index)
{
    return (DreamResultList*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

namespace menu {

void MaterielMenuTagModeDreamWarp::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = status::g_MenuStatusWork.dreamPlaceActive_;
    navigator_.setupBase();
    navigator_.setup(2, 4, 0x40);
    navigator_.setPageNo(status::g_MenuStatusWork.dreamPlacePage_);
    status::g_MenuStatusWork.bookingFlag_ = BOOKING_NONE;
}

void MaterielMenuTagModeDreamWarp::menuExecute()
{
    int active = menuItem_.active_;
    gMaterielMenuTagModeList.listSelect(&menuItem_, active, navigator_.getCountInPage());
}

void MaterielMenuTagModeDreamWarp::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    drawDreamPlaceList(navigator_.getPageNo());
    menuItem_.drawActive();
}

void MaterielMenuTagModeDreamWarp::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    navigator_.setup(2, 4, 0x40);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    if (result == 2) {
        int index = navigator_.getIndex(menuItem_.active_);
        if (status::g_DreamStatus.placeFlag_[index] == 1) {
            status::g_MenuStatusWork.dreamPlaceActive_ = menuItem_.active_;
            status::g_MenuStatusWork.dreamPlacePage_ = navigator_.getPageNo();
            int mapNameId = dq6::level::DreamResultList::getRecord(index + 1)->mapNameId;
            dss::Fix32Vector3 pos(0, 0, 0);
            cmn::g_BasicMapLink.setDirectLinkTownPosition(mapNameId, pos, 0);
            status::g_MenuStatusWork.dreamWarp_ = 1;
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuTagModeDreamWarp);
        }
    }
    if (result == 3) {
        close();
        gMaterielMenuTagModeRoot.open();
    }
    redraw_ = 1;
}

}

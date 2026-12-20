#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamPlace.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeList.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuTagModeDreamPlace::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(2, 4, 0x40);
}

void MaterielMenuTagModeDreamPlace::menuExecute()
{
    int active = menuItem_.active_;
    gMaterielMenuTagModeList.listSelect(&menuItem_, active, navigator_.getCountInPage());
}

void MaterielMenuTagModeDreamPlace::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (!gTownMenu_MESSAGE.isOpen()) {
        drawDreamPlaceScreen(navigator_.getPageNo());
        menuItem_.drawActive();
    }
}

void MaterielMenuTagModeDreamPlace::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
        }
        return;
    }
    navigator_.setup(2, 4, 0x40);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    if (result == 2) {
        int index = navigator_.getIndex(menuItem_.active_);
        if (status::g_DreamStatus.placeFlag_[index] == 1) {
            status::g_DreamStatus.playerDream_.place_ = index + 1;
            status::g_DreamStatus.playerDream_.setDreamAuthor(status::PlayerDataAll::playerData_[1].name_);
            status::g_DreamStatus.playerDream_.uniqueId_ = status::g_Game.getUniqueID();
            status::g_DreamStatus.resetSaveDream();
            if (status::g_MenuStatusWork.dreamMakeMode_ == 2) {
                status::g_MenuStatusWork.dreamMenuResult_ = 1;
                status::g_DreamStatus.setSurechigaiSendCount(0);
            } else {
                status::g_MenuStatusWork.dreamMenuResult_ = 2;
            }
            status::g_MenuStatusWork.dreamMakeMode_ = 0;
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuTagModeDreamPlace);
        }
    }
    if (result == 3) {
        gTownMenu_MESSAGE.openMessageForTALK();
        if (status::g_MenuStatusWork.dreamMakeMode_ == 2) {
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x1a));
        } else {
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xd));
        }
    }
    redraw_ = 1;
}

}

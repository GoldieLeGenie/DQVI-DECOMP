#include "ov018/materielmenu/blacksmith/MaterielMenuBlackSmithSelectItem.hpp"
#include "ov018/materielmenu/blacksmith/MaterielMenuBlackSmithHone.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuTemplate.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuBlackSmithSelectItem::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    int active = 0;
    int count;
    if (control->activeFukuro_ == 0) {
        int chara = control->activeChara_;
        count = MenuStatusInfo::getPlayerItemCount(chara);
        for (int i = 0; i < count; i++) {
            if (MenuStatusInfo::isPlayerEquipItemIndex(chara, i) == true) {
                active++;
            }
        }
        if (active == count) {
            active = 0;
        }
    } else {
        count = MenuStatusInfo::getFukuroItemCount();
    }
    control->activeItem_ = active;
    control->activeItemPage_ = 0;
    navigator_.setup(2, 3, count);
    navigator_.setPageNo(0);
    menuItem_.active_ = active;
}

void MaterielMenuBlackSmithSelectItem::menuExecute()
{
    setupItemIcon32Layout2x3(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

void MaterielMenuBlackSmithSelectItem::menuDraw()
{
    if (gTownMenu_MESSAGE.isOpen() != true) {
        drawBlackSmithItemScreen();
        menuItem_.drawActive();
    }
}

void MaterielMenuBlackSmithSelectItem::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuBlackSmithSelectItem);
        }
        return;
    }
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    if (control->activeFukuro_ == 1) {
        navigator_.setup(2, 3, MenuStatusInfo::getFukuroItemCount());
    } else {
        navigator_.setup(2, 3, MenuStatusInfo::getPlayerItemCount(control->activeChara_));
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        if (result == 3) {
            int mes1 = MaterielMenuMessage::getMessageNo(0x17);
            int mes2 = MaterielMenuMessage::getMessageNo(0x18);
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(mes1, mes2);
        }
        if (result == 2) {
            close();
            gMaterielMenuBlackSmithHone.open();
        }
        int active = menuItem_.active_;
        if (control->activeFukuro_ == 1) {
            if (result == 9) {
                menuItem_.active_ = navigator_.pageNext(active);
            }
            if (result == 8) {
                menuItem_.active_ = navigator_.pageBack(active);
            }
        }
        control->activeItem_ = menuItem_.active_;
        control->activeItemPage_ = navigator_.getPageNo();
        redraw_ = 1;
    }
}

}

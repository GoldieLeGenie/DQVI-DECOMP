#include "ov016/materielmenu/shop/MaterielMenu_SHOP_SELLITEM.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_VALUE.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_WHO_SELL.hpp"
#include "ov013/materielmenu/shop/MaterielMenu_SHOP_MANAGER.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/menu/MenuTemplate.hpp"

#pragma thumb on

using menu::MenuStatusInfo;

void MaterielMenu_SHOP_SELLITEM::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menu::MaterielMenuPlayerControl* control = menu::MaterielMenuPlayerControl::getSingleton();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    control->activeItem_ = 0;
    control->activeItemPage_ = 0;
    int chara = control->activeChara_;
    int itemCount = MenuStatusInfo::getPlayerItemCount(chara);
    int equipCount = 0;
    navigator_.setupBase();
    navigator_.setup(2, 3, itemCount);
    navigator_.setPageNo(0);
    for (int i = 0; i < itemCount; i++) {
        if (MenuStatusInfo::isPlayerEquipItemIndex(chara, i) == true) {
            equipCount++;
        }
    }
    if (equipCount == itemCount) {
        equipCount = 0;
    }
    if (equipCount >= 6) {
        control->activeItemPage_ = 1;
        navigator_.setPageNo(1);
    }
    int active = dss::clamp<int>(equipCount - navigator_.getPageNo() * 6, 0, 5);
    control->activeItem_ = active;
    menuItem_.active_ = active;
}

void MaterielMenu_SHOP_SELLITEM::menuExecute()
{
    setupItemIcon32Layout2x3(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

void MaterielMenu_SHOP_SELLITEM::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    drawSellItemScreen();
    menuItem_.drawActive();
}

void MaterielMenu_SHOP_SELLITEM::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
        }
        return;
    }
    menu::MaterielMenuPlayerControl* control = menu::MaterielMenuPlayerControl::getSingleton();
    int chara = control->activeChara_;
    navigator_.setup(2, 3, MenuStatusInfo::getPlayerItemCount(chara));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        control->activeItem_ = menuItem_.active_;
        control->activeItemPage_ = navigator_.getPageNo();
        if (result == 3) {
            control->activeItem_ = 0;
            control->activeItemPage_ = 0;
            close();
            gMaterielMenu_SHOP_WHO_SELL.open();
        }
        if (result == 2) {
            MenuStatusInfo::getPlayerItemID(chara, navigator_.getIndex(menuItem_.active_));
            MaterielMenu_SHOP_MANAGER::getSingleton()->setSellQuantity(1);
            close();
            gMaterielMenu_SHOP_VALUE.open();
        }
        redraw_ = 1;
    }
}

void MaterielMenu_SHOP_SELLITEM::drawSellItemScreen()
{
    drawCharaHpMp(menu::MaterielMenuPlayerControl::getSingleton()->activeChara_, 0x48, 0xa0);
    drawMoneyWindow(0x88, 0xa0, 0);
    drawItemPageNumber();
    drawItemPage();
    drawSellPrice();
    drawItemDetail(-1);
}

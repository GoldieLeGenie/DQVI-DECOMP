#include "ov018/materielmenu/changegift/MaterielMenuChangeGiftSelectItem.hpp"
#include "ov018/materielmenu/changegift/MaterielMenuChangeGiftRoot.hpp"
#include "ov018/materielmenu/changegift/MaterielMenuChangeGiftSelectChara.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov013/materielmenu/shop/MaterielMenu_SHOP_MANAGER.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuChangeGiftSelectItem::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    setCaptureOffset(-4, 0);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    itemCount_ = MaterielMenu_SHOP_MANAGER::getSingleton()->getSellItemCount();
    MaterielMenuPlayerControl::getSingleton()->activeChara_ = 0;
    MaterielMenuPlayerControl::getSingleton()->activeFukuro_ = 0;
    mode_ = SELECTITEM_NORMAL;
}

void MaterielMenuChangeGiftSelectItem::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_CELECT_BUY(&menuItem_, menuItem_.active_, itemCount_);
}

void MaterielMenuChangeGiftSelectItem::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        drawChangeGiftScreen();
        return;
    }
    drawShopBuyScreen(1);
    menuItem_.drawActive();
}

void MaterielMenuChangeGiftSelectItem::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (mode_ == SELECTITEM_NOT_ENOUGH) {
                cancelChange();
            }
            if (mode_ == SELECTITEM_CHOSEN) {
                close();
                gMaterielMenuChangeGiftSelectChara.open();
                resetCaptureOffset();
            }
        }
        return;
    }
    navigator_.setup(1, 6, itemCount_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int active = (signed char)menuItem_.active_;
        MaterielMenuPlayerControl::getSingleton()->activeItem_ = active;
        if (result == 3) {
            cancelChange();
        }
        if (result == 2) {
            checkAmount();
        }
        redraw_ = 1;
    }
}

void MaterielMenuChangeGiftSelectItem::checkAmount()
{
    int active = menuItem_.active_;
    int item = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(active);
    int price = MaterielMenu_SHOP_MANAGER::getSingleton()->getItemPrice(active);
    gTownMenu_MESSAGE.openMessageForTALK();
    TextAPI::setMACRO0(10, 0x40000000, item);
    if (MenuStatusInfo::getCoin() < price) {
        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(6));
        mode_ = SELECTITEM_NOT_ENOUGH;
        return;
    }
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(4), MaterielMenuMessage::getMessageNo(5));
    mode_ = SELECTITEM_CHOSEN;
}

void MaterielMenuChangeGiftSelectItem::cancelChange()
{
    close();
    gMaterielMenuChangeGiftRoot.open();
    gMaterielMenuChangeGiftRoot.mode_ = MaterielMenuChangeGiftRoot::CHANGEGIFT_BACK;
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x13));
    gTownMenu_MESSAGE.setYesNo();
}

}

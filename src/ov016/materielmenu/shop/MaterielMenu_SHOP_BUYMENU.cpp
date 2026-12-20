#include "ov016/materielmenu/shop/MaterielMenu_SHOP_BUYMENU.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_ROOT.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_WHOSE.hpp"
#include "ov013/materielmenu/shop/MaterielMenu_SHOP_MANAGER.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

using menu::MenuStatusInfo;

void MaterielMenu_SHOP_BUYMENU::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    setCaptureOffset(-4, 0);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = menu::MaterielMenuPlayerControl::getSingleton()->activeItem_;
    navigator_.setupBase();
    mode_ = MODE_SELECT;
}

void MaterielMenu_SHOP_BUYMENU::menuExecute()
{
    menu::MenuTemplate_materiel::MATERIEL_CELECT_BUY(&menuItem_, menuItem_.active_, MaterielMenu_SHOP_MANAGER::getSingleton()->getSellItemCount());
}

void MaterielMenu_SHOP_BUYMENU::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true && mode_ != MODE_RETURN) {
        gMaterielMenu_SHOP_ROOT.drawShopScreen();
        return;
    }
    if (mode_ != MODE_RETURN) {
        drawShopBuyScreen(0);
        menuItem_.drawActive();
    }
}

void MaterielMenu_SHOP_BUYMENU::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (mode_ == MODE_NEXT) {
                resetCaptureOffset();
                close();
                gMaterielMenu_SHOP_WHOSE.open();
            }
            if (mode_ == MODE_RETURN) {
                int mes[2] = {0, 0};
                for (int i = 0; i < 2; i++) {
                    mes[i] = 0;
                }
                MaterielMenu_SHOP_MANAGER::getSingleton()->getMessage().noMoney(mes);
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessageNOWAIT(mes[1]);
                gTownMenu_MESSAGE.addMessageWAITKEY();
                close();
                gMaterielMenu_SHOP_ROOT.open();
                gMaterielMenu_SHOP_ROOT.mode_ = MaterielMenu_SHOP_ROOT::SHOP_MESWAIT;
            }
        }
        return;
    }
    navigator_.setup(1, 6, MaterielMenu_SHOP_MANAGER::getSingleton()->getSellItemCount());
    int active = menuItem_.active_;
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int item = menuItem_.active_;
        menu::MaterielMenuPlayerControl::getSingleton()->activeItem_ = item;
        if (result == 3) {
            close();
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenu_SHOP_MANAGER::getSingleton()->getMessage().cancel());
            gTownMenu_MESSAGE.addMessageWAITKEY();
            gMaterielMenu_SHOP_ROOT.open();
            gMaterielMenu_SHOP_ROOT.mode_ = MaterielMenu_SHOP_ROOT::SHOP_MESWAIT;
        }
        if (result == 2) {
            checkBuy();
        } else if (result == 6) {
            changeQuantity(false);
        } else if (result == 7) {
            changeQuantity(true);
        } else if (result != 9 && result != 8) {
            MaterielMenu_SHOP_MANAGER::getSingleton()->setItemQuantity(active, 1);
        }
        redraw_ = 1;
    }
}

void MaterielMenu_SHOP_BUYMENU::checkBuy()
{
    MaterielMenu_SHOP_MANAGER* manager = MaterielMenu_SHOP_MANAGER::getSingleton();
    gTownMenu_MESSAGE.openMessageForTALK();
    int active = menuItem_.active_;
    if (MenuStatusInfo::getGold() < manager->getItemPriceSum(active)) {
        int mes[2] = {0, 0};
        for (int i = 0; i < 2; i++) {
            mes[i] = 0;
        }
        manager->getMessage().noMoney(mes);
        gTownMenu_MESSAGE.addMessage(mes[0]);
        gTownMenu_MESSAGE.setMessageLastCursor(true);
        mode_ = MODE_RETURN;
        return;
    }
    int plural = false;
    bool battleUse = false;
    int mes[3] = {0, 0, 0};
    for (int i = 0; i < 3; i++) {
        mes[i] = 0;
    }
    int index = menuItem_.active_;
    int itemID = manager->getItem(index);
    if (manager->getItemQuantity(index) > 1) {
        plural = true;
    }
    if (status::UseItem::isBattleUse(itemID) == true && status::UseItem::getEquipItemType(itemID) <= ITEM_ACCESSORY) {
        battleUse = true;
    }
    manager->getMessage().buyItem(plural, battleUse, mes);
    TextAPI::setMACRO0(10, 0x40000000, itemID);
    TextAPI::setMACRO0(0x54, 0xf0000000, manager->getItemQuantity(index));
    if (mes[2] == 0) {
        gTownMenu_MESSAGE.addMessage(mes[0], mes[1]);
    } else {
        gTownMenu_MESSAGE.addMessage(mes[0], mes[1], mes[2]);
    }
    gTownMenu_MESSAGE.setMessageLastCursor(true);
    mode_ = MODE_NEXT;
}

void MaterielMenu_SHOP_BUYMENU::changeQuantity(bool add)
{
    int active = menuItem_.active_;
    if (add == true) {
        MaterielMenu_SHOP_MANAGER::getSingleton()->addItem(active);
        return;
    }
    MaterielMenu_SHOP_MANAGER::getSingleton()->subItem(active);
}

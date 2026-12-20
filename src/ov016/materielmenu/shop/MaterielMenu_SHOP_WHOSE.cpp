#include "ov016/materielmenu/shop/MaterielMenu_SHOP_WHOSE.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_BUYMENU.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_EQUIPCHECK.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_ROOT.hpp"
#include "ov013/materielmenu/shop/MaterielMenu_SHOP_MANAGER.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

using menu::MenuStatusInfo;

void MaterielMenu_SHOP_WHOSE::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = menu::MaterielMenuPlayerControl::getSingleton()->activeChara_;
    mode_ = 0;
    endMessage_ = 0;
    activeItem_ = menu::MaterielMenuPlayerControl::getSingleton()->activeItem_;
    navigator_.setupBase();
}

void MaterielMenu_SHOP_WHOSE::menuExecute()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menu::MenuTemplate_materiel::MATERIEL_ICON32_5x2(&menuItem_, menuItem_.active_, MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) + 1);
}

void MaterielMenu_SHOP_WHOSE::menuDraw()
{
    if (gTownMenu_MESSAGE.isOpen() == false) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        drawShopWhoseScreen(0);
        menuItem_.drawActive();
    }
}

void MaterielMenu_SHOP_WHOSE::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            selectYes();
            return;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            selectNo();
            return;
        }
        return;
    }
    navigator_.setup(5, 2, MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) + 1);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        menu::MaterielMenuPlayerControl* control = menu::MaterielMenuPlayerControl::getSingleton();
        control->activeChara_ = menuItem_.active_;
        int active = menuItem_.active_;
        control->activeFukuro_ = active == MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) ? 1 : 0;
        if (result == 3) {
            close();
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenu_SHOP_MANAGER::getSingleton()->getMessage().cancel());
            gTownMenu_MESSAGE.addMessageWAITKEY();
            gMaterielMenu_SHOP_ROOT.open();
            gMaterielMenu_SHOP_ROOT.mode_ = MaterielMenu_SHOP_ROOT::SHOP_MESWAIT;
        }
        if (result == 2) {
            haveMaxCheck();
        }
        redraw_ = 1;
    }
}

void MaterielMenu_SHOP_WHOSE::haveMaxCheck()
{
    MaterielMenu_SHOP_MANAGER* manager = MaterielMenu_SHOP_MANAGER::getSingleton();
    int active = menuItem_.active_;
    if (menu::MaterielMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
        manager->buyItem(activeItem_, active);
        int mes[2] = {0, 0};
        for (int i = 0; i < 2; i++) {
            mes[i] = 0;
        }
        if (MenuStatusInfo::getGold() < manager->getMinimumPrice()) {
            manager->getMessage().buyToSack(false, mes);
            showMessage(mes[0], 0);
            endMessage_ = mes[1];
            mode_ = 8;
            return;
        }
        TextAPI::setMACRO0(10, 0x40000000, manager->getItem(activeItem_));
        TextAPI::setMACRO0(0x54, 0xf0000000, manager->getItemQuantity(activeItem_));
        manager->getMessage().buyToSack(true, mes);
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessage(mes[0]);
        gTownMenu_MESSAGE.addMessage(mes[1]);
        gTownMenu_MESSAGE.setMessageLastCursor(true);
        manager->resetItemQuantity();
        mode_ = 7;
        return;
    }
    if (MenuStatusInfo::getPlayerItemCount(active) == 12) {
        TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(active));
        showMessage(manager->getMessage().haveItemMax(), 0);
        gTownMenu_MESSAGE.setYesNo();
        mode_ = 1;
        return;
    }
    if (status::UseItem::getEquipItemType(manager->getItem(activeItem_)) <= ITEM_ACCESSORY) {
        close();
        gMaterielMenu_SHOP_EQUIPCHECK.open();
        mode_ = 0;
        return;
    }
    gTownMenu_MESSAGE.openMessageForTALK();
    giveBuyItem();
}

void MaterielMenu_SHOP_WHOSE::selectYes()
{
    switch (mode_) {
        case 0:
            break;
        case 1:
            yesSort();
            break;
        case 2:
            showMessage(MaterielMenu_SHOP_MANAGER::getSingleton()->getMessage().haveWhose(), 0);
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            mode_ = 5;
            break;
        case 3:
            checkMoney();
            break;
        case 4:
            break;
        case 5:
            menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
            mode_ = -1;
            break;
        case 6:
            close();
            gMaterielMenu_SHOP_EQUIPCHECK.open();
            break;
        case 7:
            close();
            gMaterielMenu_SHOP_BUYMENU.open();
            break;
        case 8:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessageNOWAIT(endMessage_);
            gTownMenu_MESSAGE.addMessageWAITKEY();
            close();
            gMaterielMenu_SHOP_ROOT.open();
            gMaterielMenu_SHOP_ROOT.mode_ = MaterielMenu_SHOP_ROOT::SHOP_MESWAIT;
            break;
    }
}

void MaterielMenu_SHOP_WHOSE::selectNo()
{
    MaterielMenu_SHOP_MANAGER* manager = MaterielMenu_SHOP_MANAGER::getSingleton();
    switch (mode_) {
        case 1:
            showMessage(manager->getMessage().haveOther(), 0);
            menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = 2;
            break;
        case 2:
            close();
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessageNOWAIT(manager->getMessage().cancel());
            gTownMenu_MESSAGE.addMessageWAITKEY();
            gMaterielMenu_SHOP_ROOT.open();
            gMaterielMenu_SHOP_ROOT.mode_ = MaterielMenu_SHOP_ROOT::SHOP_MESWAIT;
            mode_ = 0;
            break;
        case 3:
            checkMoney();
            break;
    }
}

void MaterielMenu_SHOP_WHOSE::yesSort()
{
    MaterielMenu_SHOP_MANAGER* manager = MaterielMenu_SHOP_MANAGER::getSingleton();
    int active = menuItem_.active_;
    if (MenuStatusInfo::isPlayerItemSort(active) == false) {
        TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(active));
        int mes = manager->getMessage().haveSomething();
        showMessage(mes, manager->getMessage().haveOther());
        gTownMenu_MESSAGE.setYesNo();
        mode_ = 2;
        return;
    }
    MenuStatusInfo::sortPlayerItem(active);
    showMessage(manager->getMessage().sortEnd(), 0);
    gTownMenu_MESSAGE.setMessageLastCursor(true);
    if (status::UseItem::getEquipItemType(manager->getItem(activeItem_)) <= ITEM_ACCESSORY) {
        mode_ = 6;
        return;
    }
    giveBuyItem();
}

void MaterielMenu_SHOP_WHOSE::checkMoney()
{
    MaterielMenu_SHOP_MANAGER* manager = MaterielMenu_SHOP_MANAGER::getSingleton();
    int haveItemOver = 0;
    int haveNoMoney = 0;
    int mes[3] = {0, 0, 0};
    for (int i = 0; i < 3; i++) {
        mes[i] = 0;
    }
    if (!manager->buyItem(activeItem_, menuItem_.active_)) {
        haveItemOver = 1;
    }
    if (MenuStatusInfo::getGold() < manager->getMinimumPrice()) {
        haveNoMoney = 1;
    }
    int count = manager->getMessage().checkMoney(haveItemOver, haveNoMoney, mes);
    gTownMenu_MESSAGE.openMessageForTALK();
    if (haveNoMoney) {
        if (count == 1) {
            gTownMenu_MESSAGE.addMessageNOWAIT(mes[0]);
        } else {
            gTownMenu_MESSAGE.addMessage(mes[0]);
            gTownMenu_MESSAGE.addMessageNOWAIT(mes[1]);
        }
        gTownMenu_MESSAGE.addMessageWAITKEY();
        close();
        gMaterielMenu_SHOP_ROOT.open();
        gMaterielMenu_SHOP_ROOT.mode_ = MaterielMenu_SHOP_ROOT::SHOP_MESWAIT;
        return;
    }
    int itemCount = manager->getSellItemCount();
    if (count == 1) {
        gTownMenu_MESSAGE.addMessage(mes[0]);
    } else {
        gTownMenu_MESSAGE.addMessage(mes[0], mes[1]);
    }
    gTownMenu_MESSAGE.setMessageLastCursor(true);
    for (int i = 0; i < itemCount; i++) {
        manager->setItemQuantity(i, 1);
    }
    close();
    gMaterielMenu_SHOP_BUYMENU.open();
    gMaterielMenu_SHOP_BUYMENU.bought_ = 1;
}

void MaterielMenu_SHOP_WHOSE::giveBuyItem()
{
    int active = menuItem_.active_;
    bool isBasha = MenuStatusInfo::isCarriagePosition(active, MenuStatusInfo::POSITION_CARRIAGE_IN);
    int isDeath = MenuStatusInfo::isPlayerCondition(active, MenuStatusInfo::CONDITION_DEATH);
    TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(active));
    gTownMenu_MESSAGE.addMessage(MaterielMenu_SHOP_MANAGER::getSingleton()->getMessage().getItem(isBasha, isDeath));
    gTownMenu_MESSAGE.setMessageLastCursor(true);
    mode_ = 3;
}

void MaterielMenu_SHOP_WHOSE::showMessage(int mes1, int mes2)
{
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(mes1);
    if (mes2 != 0) {
        gTownMenu_MESSAGE.addMessage(mes2);
    }
}

#pragma ipa file
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_VALUE.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_ROOT.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_WHO_SELL.hpp"
#include "ov013/materielmenu/shop/MaterielMenu_SHOP_MANAGER.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

using menu::MenuStatusInfo;

inline void MaterielMenu_SHOP_VALUE::menuExecute()
{
}

inline void MaterielMenu_SHOP_VALUE::menuDraw()
{
}

void MaterielMenu_SHOP_VALUE::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menu::MaterielMenuPlayerControl* control = menu::MaterielMenuPlayerControl::getSingleton();
    MaterielMenu_SHOP_MANAGER* manager = MaterielMenu_SHOP_MANAGER::getSingleton();
    endMessage_ = 0;
    isEndMessage_ = 0;
    activeChara_ = control->activeChara_;
    activeItem_ = control->activeItem_;
    page_ = control->activeItemPage_;
    int itemID;
    if (activeChara_ == MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL)) {
        fukuro_ = 1;
        itemID = MenuStatusInfo::getFukuroItemID(activeItem_, page_);
    } else {
        fukuro_ = 0;
        itemID = MenuStatusInfo::getPlayerItemID(activeChara_, control->activeItem_ + control->activeItemPage_ * 6);
    }
    int sellQuantity = manager->getSellQuantity();
    int price = status::UseItem::getSellPrice(itemID);
    int total = price * sellQuantity;
    int quantity = manager->getSellQuantity();
    sellType_ = status::UseItem::getSellType(itemID);
    switch (sellType_) {
        case status::UseItem::SELL_OK:
            TextAPI::setMACRO0(10, 0x40000000, itemID);
            TextAPI::setMACRO0(0x3e, 0xf0000000, total);
            if (quantity != 1) {
                TextAPI::setMACRO0(0x54, 0xf0000000, quantity);
                showMessage(manager->getMessage().sellPluralSellOK(), 0, 0);
            } else {
                TextAPI::setMACRO0(0x54, 0xf0000000, quantity);
                showMessage(manager->getMessage().sellOK(), 0, 0);
            }
            gTownMenu_MESSAGE.setYesNo();
            break;
        case status::UseItem::SELL_NG: {
            int mes[3] = {0, 0, 0};
            for (int i = 0; i < 3; i++) {
                mes[i] = 0;
            }
            TextAPI::setMACRO0(10, 0x40000000, itemID);
            if (manager->sellOK() == false) {
                manager->getMessage().sellNG(true, mes);
                showMessage(mes[0], mes[1], 0);
                endMessage_ = mes[2];
                isEndMessage_ = 1;
                return;
            }
            manager->getMessage().sellNG(false, mes);
            showMessage(mes[0], mes[1], mes[2]);
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            control->activeItem_ = 0;
            control->activeItemPage_ = 0;
            close();
            gMaterielMenu_SHOP_WHO_SELL.open();
            break;
        }
        case status::UseItem::SELL_DIFFICULT:
            showMessage(manager->getMessage().sellDifficult(), 0, 0);
            gTownMenu_MESSAGE.setYesNo();
            break;
    }
}

void MaterielMenu_SHOP_VALUE::menuUpdate()
{
    if (gTownMenu_MESSAGE.isOpen()) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            selectYes();
            return;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            selectNo();
        }
    }
}

void MaterielMenu_SHOP_VALUE::selectYes()
{
    menu::MaterielMenuPlayerControl* control = menu::MaterielMenuPlayerControl::getSingleton();
    MaterielMenu_SHOP_MANAGER* manager = MaterielMenu_SHOP_MANAGER::getSingleton();
    if (isEndMessage_ == 1) {
        control->activeItem_ = 0;
        control->activeItemPage_ = 0;
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessageNOWAIT(endMessage_);
        gTownMenu_MESSAGE.addMessageWAITKEY();
        close();
        gMaterielMenu_SHOP_ROOT.open();
        gMaterielMenu_SHOP_ROOT.mode_ = MaterielMenu_SHOP_ROOT::SHOP_MESWAIT;
        return;
    }
    int itemID;
    if (fukuro_ == 1) {
        itemID = MenuStatusInfo::getFukuroItemID(activeItem_, page_);
    } else {
        itemID = MenuStatusInfo::getPlayerItemID(activeChara_, control->activeItem_ + control->activeItemPage_ * 6);
    }
    int total = status::UseItem::getSellPrice(itemID) * manager->getSellQuantity();
    switch (sellType_) {
        case status::UseItem::SELL_OK:
            checkHaveMoney();
            break;
        case status::UseItem::SELL_NG:
            break;
        case status::UseItem::SELL_DIFFICULT:
            TextAPI::setMACRO0(10, 0x40000000, itemID);
            TextAPI::setMACRO0(0x3e, 0xf0000000, total);
            showMessage(manager->getMessage().sellOK(), 0, 0);
            gTownMenu_MESSAGE.setYesNo();
            sellType_ = status::UseItem::SELL_OK;
            break;
    }
}

void MaterielMenu_SHOP_VALUE::selectNo()
{
    menu::MaterielMenuPlayerControl* control = menu::MaterielMenuPlayerControl::getSingleton();
    MaterielMenu_SHOP_MANAGER* manager = MaterielMenu_SHOP_MANAGER::getSingleton();
    switch (sellType_) {
        case status::UseItem::SELL_OK: {
            int mes[2] = {0, 0};
            for (int i = 0; i < 2; i++) {
                mes[i] = 0;
            }
            if (manager->sellOK() == false) {
                manager->getMessage().celectNo(true, mes);
                showMessage(mes[0], 0, 0);
                endMessage_ = mes[1];
                isEndMessage_ = 1;
                return;
            }
            manager->getMessage().celectNo(false, mes);
            showMessage(mes[0], mes[1], 0);
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            control->activeItem_ = 0;
            control->activeItemPage_ = 0;
            close();
            gMaterielMenu_SHOP_WHO_SELL.open();
            break;
        }
        case status::UseItem::SELL_NG:
            break;
        case status::UseItem::SELL_DIFFICULT:
            control->activeItem_ = 0;
            control->activeItemPage_ = 0;
            close();
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessageNOWAIT(manager->getMessage().cancel());
            gMaterielMenu_SHOP_ROOT.open();
            gMaterielMenu_SHOP_ROOT.mode_ = MaterielMenu_SHOP_ROOT::SHOP_MESWAIT;
            gTownMenu_MESSAGE.addMessageWAITKEY();
            break;
    }
}

void MaterielMenu_SHOP_VALUE::checkHaveMoney()
{
    menu::MaterielMenuPlayerControl* control = menu::MaterielMenuPlayerControl::getSingleton();
    MaterielMenu_SHOP_MANAGER* manager = MaterielMenu_SHOP_MANAGER::getSingleton();
    int mes[3] = {0, 0, 0};
    for (int i = 0; i < 3; i++) {
        mes[i] = 0;
    }
    int partyCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    if (manager->sellItem(activeItem_, activeChara_, page_) == true) {
        if (manager->sellOK() == false) {
            manager->getMessage().sellEnd(true, mes);
            showMessage(mes[0], 0, 0);
            endMessage_ = mes[1];
            isEndMessage_ = 1;
        } else {
            manager->getMessage().sellEnd(false, mes);
            showMessage(mes[0], mes[1], 0);
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            control->activeItem_ = 0;
            control->activeItemPage_ = 0;
            close();
            gMaterielMenu_SHOP_WHO_SELL.open();
        }
    } else {
        int index;
        if (activeChara_ == partyCount) {
            int chara = 0;
            while (MenuStatusInfo::isPlayerCondition(chara, MenuStatusInfo::CONDITION_DEATH) == true) {
                chara++;
                if (chara > partyCount) {
                    chara = 0;
                    break;
                }
            }
            index = MenuStatusInfo::getPlayerIndex(chara);
        } else {
            index = MenuStatusInfo::getPlayerIndex(activeChara_);
        }
        TextAPI::setMACRO0(0x12, 0x50000000, index);
        manager->getMessage().overMoney(mes);
        showMessage(mes[0], mes[1], 0);
        endMessage_ = mes[2];
        isEndMessage_ = 1;
    }
    int index = activeItem_ + page_ * 6;
    bool over = false;
    if (activeChara_ == partyCount) {
        if (index >= MenuStatusInfo::getFukuroItemCount()) {
            over = true;
        }
    } else if (index >= MenuStatusInfo::getPlayerItemCount(activeChara_)) {
        over = true;
    }
    if (over == true) {
        activeItem_--;
        if (activeItem_ < 0) {
            activeItem_ = 0;
            page_--;
        }
        if (page_ < 0) {
            page_ = 0;
        }
    }
    control->activeItem_ = activeItem_;
    control->activeItemPage_ = page_;
}

void MaterielMenu_SHOP_VALUE::showMessage(int mes1, int mes2, int mes3)
{
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(mes1);
    if (mes2 != 0) {
        gTownMenu_MESSAGE.addMessage(mes2);
    }
    if (mes3 != 0) {
        gTownMenu_MESSAGE.addMessage(mes3);
    }
}

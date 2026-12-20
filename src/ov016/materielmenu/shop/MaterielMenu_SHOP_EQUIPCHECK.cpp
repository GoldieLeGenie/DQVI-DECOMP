#include "ov016/materielmenu/shop/MaterielMenu_SHOP_EQUIPCHECK.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_BUYMENU.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_ROOT.hpp"
#include "ov016/materielmenu/shop/MaterielMenu_SHOP_WHOSE.hpp"
#include "ov013/materielmenu/shop/MaterielMenu_SHOP_MANAGER.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

using menu::MenuStatusInfo;

void MaterielMenu_SHOP_EQUIPCHECK::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    mode_ = 0;
    haveItemOver_ = 0;
    getItemFlag_ = 0;
    ctrlID_ = cmn::g_cmnPartyInfo.ctrlID_;
    if (status::g_MenuStatusWork.contestAndOogoeShop_[1] != 0) {
        ctrlID_ = -1;
    }
}

void MaterielMenu_SHOP_EQUIPCHECK::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            yesAdmin();
            return;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            noAdmin();
        }
        return;
    }
    if (mode_ == 0) {
        messageSetup();
    }
}

void MaterielMenu_SHOP_EQUIPCHECK::yesAdmin()
{
    menu::MaterielMenuPlayerControl* control = menu::MaterielMenuPlayerControl::getSingleton();
    MaterielMenu_SHOP_MANAGER* manager = MaterielMenu_SHOP_MANAGER::getSingleton();
    int haveNoMoney = 0;
    if (MenuStatusInfo::getGold() == 0) {
        haveNoMoney = 1;
    }
    switch (mode_) {
        case 0:
            messageSetup();
            return;
        case 1:
            break;
        case 2: {
            int active = control->activeItem_;
            int chara = control->activeChara_;
            int mes[2] = {0, 0};
            for (int i = 0; i < 2; i++) {
                mes[i] = 0;
            }
            ItemType type = status::UseItem::getEquipItemType(manager->getItem(active));
            if (!manager->buyItem(active, chara)) {
                haveItemOver_ = 1;
            }
            int itemID = manager->getItem(active);
            int count = MenuStatusInfo::getPlayerItemCount(chara) - 1;
            MenuStatusInfo::setEquipItem(chara, count, type);
            TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(chara));
            TextAPI::setMACRO0(10, 0x40000000, itemID);
            manager->getMessage().equipItem(mes);
            if (ctrlID_ == -1) {
                cmn::g_talkSound.setOrderMessage(0x32);
            } else {
                cmn::g_talkSound.setOrderMessage(cmn::g_talkSound.getCharacterVoice(ctrlID_));
            }
            cmn::g_talkSound.setOrderMessage(0x30);
            cmn::g_talkSound.setMessageSound(2, ctrlID_);
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(mes[0], mes[1]);
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            if (ctrlID_ == -1) {
                ui_MsgSndSet(0x32);
            } else {
                ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID_));
            }
            getItemFlag_ = 1;
            mode_ = 5;
            return;
        }
        case 3:
            giveItem();
            return;
        case 4:
            break;
        case 5: {
            TextAPI::setMACRO0(0x58, 0xf0000000, manager->lostQuantity_);
            int mes[3] = {0, 0, 0};
            for (int i = 0; i < 3; i++) {
                mes[i] = 0;
            }
            int count = manager->getMessage().checkMoney(haveItemOver_, haveNoMoney, mes);
            checkMoneyMessage(mes, count, haveNoMoney);
            if (haveNoMoney == 1) {
                returnRoot();
                return;
            }
            mode_ = 6;
            return;
        }
        case 6:
            int itemCount = manager->getSellItemCount();
            for (int i = 0; i < itemCount; i++) {
                manager->setItemQuantity(i, 1);
            }
            if (haveNoMoney == 1) {
                returnRoot();
                return;
            }
            close();
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            control->activeItem_ = 0;
            gMaterielMenu_SHOP_BUYMENU.open();
            break;
    }
}

void MaterielMenu_SHOP_EQUIPCHECK::noAdmin()
{
    menu::MaterielMenuPlayerControl* control = menu::MaterielMenuPlayerControl::getSingleton();
    MaterielMenu_SHOP_MANAGER* manager = MaterielMenu_SHOP_MANAGER::getSingleton();
    int chara = menu::MaterielMenuPlayerControl::getSingleton()->activeChara_;
    int active = menu::MaterielMenuPlayerControl::getSingleton()->activeItem_;
    int mes[3] = {0, 0, 0};
    for (int i = 0; i < 3; i++) {
        mes[i] = 0;
    }
    switch (mode_) {
        case 0:
            messageSetup();
            return;
        case 1:
            break;
        case 2:
            giveItem();
            return;
        case 3: {
            TextAPI::setMACRO0(0x58, 0xf0000000, manager->lostQuantity_);
            int count = manager->getMessage().checkMoney(haveItemOver_, 0, mes);
            checkMoneyMessage(mes, count, 0);
            ItemType type = status::UseItem::getEquipItemType(manager->getItem(active));
            if (status::UseItem::isCurse(MenuStatusInfo::getPlayerEquipItemID(chara, type)) == true) {
                mode_ = 6;
                return;
            }
            int itemCount = manager->getSellItemCount();
            for (int i = 0; i < itemCount; i++) {
                manager->setItemQuantity(i, 1);
            }
            close();
            gMaterielMenu_SHOP_BUYMENU.open();
            return;
        }
        case 4: {
            if (!manager->buyItem(active, chara)) {
                haveItemOver_ = 1;
            }
            int itemID = manager->getItem(active);
            int count = MenuStatusInfo::getPlayerItemCount(chara) - 1;
            MenuStatusInfo::setEquipItem(chara, count, status::UseItem::getEquipItemType(itemID));
            TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(chara));
            TextAPI::setMACRO0(10, 0x40000000, itemID);
            manager->getMessage().equipItem(mes);
            if (ctrlID_ == -1) {
                cmn::g_talkSound.setOrderMessage(0x32);
            } else {
                cmn::g_talkSound.setOrderMessage(cmn::g_talkSound.getCharacterVoice(ctrlID_));
            }
            cmn::g_talkSound.setOrderMessage(0x30);
            cmn::g_talkSound.setMessageSound(2, ctrlID_);
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(mes[0], mes[1]);
            close();
            gMaterielMenu_SHOP_WHOSE.open();
            gMaterielMenu_SHOP_WHOSE.mode_ = 4;
            return;
        }
        case 5:
            break;
        case 6:
            int itemCount = manager->getSellItemCount();
            for (int i = 0; i < itemCount; i++) {
                manager->setItemQuantity(i, 1);
            }
            close();
            gMaterielMenu_SHOP_BUYMENU.open();
            break;
    }
}

void MaterielMenu_SHOP_EQUIPCHECK::giveItem()
{
    int chara = menu::MaterielMenuPlayerControl::getSingleton()->activeChara_;
    int active = menu::MaterielMenuPlayerControl::getSingleton()->activeItem_;
    int index = MenuStatusInfo::getPlayerIndex(chara);
    gTownMenu_MESSAGE.close();
    if (!MaterielMenu_SHOP_MANAGER::getSingleton()->buyItem(active, chara)) {
        haveItemOver_ = 1;
    }
    bool isBasha = MenuStatusInfo::isCarriagePosition(chara, MenuStatusInfo::POSITION_CARRIAGE_IN);
    int isDeath = MenuStatusInfo::isPlayerCondition(chara, MenuStatusInfo::CONDITION_DEATH);
    TextAPI::setMACRO0(0x12, 0x50000000, index);
    showMessage(MaterielMenu_SHOP_MANAGER::getSingleton()->getMessage().getItem(isBasha, isDeath));
    gTownMenu_MESSAGE.setMessageLastCursor(true);
    getItemFlag_ = 1;
    mode_ = 5;
}

void MaterielMenu_SHOP_EQUIPCHECK::messageSetup()
{
    bool equip;
    int chara = menu::MaterielMenuPlayerControl::getSingleton()->activeChara_;
    int active = menu::MaterielMenuPlayerControl::getSingleton()->activeItem_;
    int itemID = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(active);
    equip = MenuStatusInfo::isPlayerEquipEnable(chara, itemID);
    if (equip == true) {
        mode_ = 2;
    } else {
        mode_ = 3;
    }
    TextAPI::setMACRO0(10, 0x40000000, itemID);
    TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(chara));
    showMessage(MaterielMenu_SHOP_MANAGER::getSingleton()->getMessage().checkEquip(equip));
    gTownMenu_MESSAGE.setYesNo();
}

void MaterielMenu_SHOP_EQUIPCHECK::showMessage(int mes)
{
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(mes);
}

void MaterielMenu_SHOP_EQUIPCHECK::returnRoot()
{
    gTownMenu_MESSAGE.addMessageWAITKEY();
    close();
    gMaterielMenu_SHOP_ROOT.open();
    gMaterielMenu_SHOP_ROOT.mode_ = MaterielMenu_SHOP_ROOT::SHOP_MESWAIT;
}

void MaterielMenu_SHOP_EQUIPCHECK::checkMoneyMessage(int* mes, int mesCount, int haveNoMoney)
{
    gTownMenu_MESSAGE.openMessageForTALK();
    if (haveNoMoney) {
        if (mesCount == 1) {
            gTownMenu_MESSAGE.addMessageNOWAIT(mes[0]);
        } else {
            gTownMenu_MESSAGE.addMessage(mes[0]);
            gTownMenu_MESSAGE.addMessageNOWAIT(mes[1]);
        }
        gTownMenu_MESSAGE.addMessageWAITKEY();
        return;
    }
    if (mesCount == 1) {
        gTownMenu_MESSAGE.addMessage(mes[0]);
    } else {
        gTownMenu_MESSAGE.addMessage(mes[0]);
        gTownMenu_MESSAGE.addMessage(mes[1]);
    }
    gTownMenu_MESSAGE.setMessageLastCursor(true);
}

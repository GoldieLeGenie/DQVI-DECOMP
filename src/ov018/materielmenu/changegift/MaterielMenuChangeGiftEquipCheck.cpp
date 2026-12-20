#include "ov018/materielmenu/changegift/MaterielMenuChangeGiftEquipCheck.hpp"
#include "ov018/materielmenu/changegift/MaterielMenuChangeGiftSelectItem.hpp"
#include "ov018/materielmenu/changegift/MaterielMenuChangeGiftSelectChara.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov013/materielmenu/shop/MaterielMenu_SHOP_MANAGER.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on


namespace menu {

inline void MaterielMenuChangeGiftEquipCheck::menuExecute()
{
}

void MaterielMenuChangeGiftEquipCheck::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    mode_ = ITEM_NORMAL;
    fukuro_ = 0;
    activeChara_ = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    if (activeChara_ == MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL)) {
        fukuro_ = 1;
    }
    int active = MaterielMenuPlayerControl::getSingleton()->activeItem_;
    itemID_ = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(active);
}

void MaterielMenuChangeGiftEquipCheck::menuDraw()
{
    drawChangeGiftScreen();
}

void MaterielMenuChangeGiftEquipCheck::menuUpdate()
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
    if (mode_ == ITEM_NORMAL) {
        checkTarget();
    }
}

void MaterielMenuChangeGiftEquipCheck::checkTarget()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    MaterielMenuPlayerControl::getSingleton();
    if (fukuro_ == 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(activeChara_));
    }
    if (fukuro_ == 1) {
        getGift();
        openMessage(7, 0);
        mode_ = ITEM_COIN_CHECK;
        return;
    }
    if (MenuStatusInfo::getPlayerItemCount(activeChara_) == 12) {
        openMessage(8, 0);
        gTownMenu_MESSAGE.setYesNo();
        mode_ = ITEM_HAVEMAX;
        return;
    }
    checkEquipItem();
}

void MaterielMenuChangeGiftEquipCheck::selectYes()
{
    switch (mode_) {
        case ITEM_NORMAL:
            break;
        case ITEM_HAVEMAX:
            if (MenuStatusInfo::isPlayerItemSort(activeChara_) == true) {
                MenuStatusInfo::sortPlayerItem(activeChara_);
                openMessage(0xb, 0);
                mode_ = ITEM_SORT;
                return;
            }
            TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(activeChara_));
            openMessage(9, 10);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = ITEM_RETURN_CHARA;
            break;
        case ITEM_EQUIP: {
            ItemType type = status::UseItem::getEquipItemType(itemID_);
            MenuStatusInfo::getPlayerEquipItemID(activeChara_, type);
            getGift();
            int count = MenuStatusInfo::getPlayerItemCount(activeChara_) - 1;
            MenuStatusInfo::setEquipItem(activeChara_, count, type);
            if (fukuro_ == 0) {
                TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(activeChara_));
            }
            TextAPI::setMACRO0(10, 0x40000000, itemID_);
            int ctrlID = cmn::g_cmnPartyInfo.ctrlID_;
            cmn::g_talkSound.setOrderMessage(cmn::g_talkSound.getCharacterVoice(ctrlID));
            cmn::g_talkSound.setOrderMessage(0x30);
            cmn::g_talkSound.setMessageSound(2, ctrlID);
            openMessage(0xe, 0xf);
            ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(ctrlID));
            mode_ = ITEM_COIN_CHECK;
            break;
        }
        case ITEM_NOEQUIP:
            aliveCheck();
            break;
        case ITEM_SORT:
            checkEquipItem();
            break;
        case ITEM_RETURN_CHARA:
            close();
            gMaterielMenuChangeGiftSelectChara.open();
            break;
        case ITEM_RETURN_ITEM:
            openMessage(3, 0);
            MaterielMenuPlayerControl::getSingleton()->activeItem_ = 0;
            close();
            gMaterielMenuChangeGiftSelectItem.open();
            break;
        case ITEM_COIN_CHECK: {
            int price = MaterielMenu_SHOP_MANAGER::getSingleton()->getItemPrice(0);
            if (MenuStatusInfo::getCoin() >= price) {
                openMessage(0x13, 0);
                gTownMenu_MESSAGE.setYesNo();
                mode_ = ITEM_RETURN_ITEM;
                return;
            }
            openMessage(0x14, 0);
            mode_ = ITEM_END;
            break;
        }
        case ITEM_END:
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuChangeGiftEquipCheck);
            break;
    }
}

void MaterielMenuChangeGiftEquipCheck::selectNo()
{
    switch (mode_) {
        case ITEM_NORMAL:
            break;
        case ITEM_HAVEMAX:
            openMessage(10, 0);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = ITEM_RETURN_CHARA;
            break;
        case ITEM_EQUIP:
            aliveCheck();
            break;
        case ITEM_NOEQUIP:
        case ITEM_RETURN_CHARA:
            openMessage(0x13, 0);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = ITEM_RETURN_ITEM;
            break;
        case ITEM_SORT:
            break;
        case ITEM_RETURN_ITEM:
            openMessage(0x14, 0);
            mode_ = ITEM_END;
            break;
    }
}

void MaterielMenuChangeGiftEquipCheck::aliveCheck()
{
    getGift();
    if (fukuro_ == 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(activeChara_));
    }
    int mes;
    if (MenuStatusInfo::isCarriagePosition(activeChara_, MenuStatusInfo::POSITION_CARRIAGE_IN) == true) {
        mes = 0x10;
    } else if (MenuStatusInfo::isPlayerCondition(activeChara_, MenuStatusInfo::CONDITION_DEATH) == false) {
        mes = 0x11;
    } else {
        mes = 0x12;
    }
    openMessage(mes, 0);
    mode_ = ITEM_COIN_CHECK;
}

void MaterielMenuChangeGiftEquipCheck::getGift()
{
    int active = MaterielMenuPlayerControl::getSingleton()->activeItem_;
    int price = MaterielMenu_SHOP_MANAGER::getSingleton()->getItemPrice(active);
    if (fukuro_ == 1) {
        MenuStatusInfo::addFukuroItem(itemID_, 1);
    } else {
        MenuStatusInfo::addPlayerItem(activeChara_, itemID_);
    }
    MenuStatusInfo::setCoin(MenuStatusInfo::getCoin() - price);
}

void MaterielMenuChangeGiftEquipCheck::checkEquipItem()
{
    if (status::UseItem::getEquipItemType(itemID_) > ITEM_ACCESSORY) {
        aliveCheck();
        return;
    }
    if (MenuStatusInfo::isPlayerEquipEnable(activeChara_, itemID_) == false) {
        TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(activeChara_));
        openMessage(0xc, 0);
        gTownMenu_MESSAGE.setYesNo();
        mode_ = ITEM_NOEQUIP;
        return;
    }
    TextAPI::setMACRO0(10, 0x40000000, itemID_);
    openMessage(0xd, 0);
    gTownMenu_MESSAGE.setYesNo();
    mode_ = ITEM_EQUIP;
}

void MaterielMenuChangeGiftEquipCheck::openMessage(int mes1, int mes2)
{
    int m2 = MaterielMenuMessage::getMessageNo(mes2);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(mes1));
    if (m2 != 0) {
        gTownMenu_MESSAGE.addMessage(m2);
    }
}

}

#pragma ipa file
#include "ov019/townmenu/town_item/TownMenu_ITEM_EQUIPCHECK.hpp"
#include "ov019/townmenu/town_item/TownMenuItemSelectChara.hpp"
#include "ov019/townmenu/town_item/TownMenuItemSelectTargetChara.hpp"
#include "ov019/townmenu/town_item/TownMenuItemSelectTargetItem.hpp"
#include "ov019/townmenu/town_item/TownMenuItemCharaSelect.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

#pragma thumb on

inline void TownMenu_ITEM_EQUIPCHECK::showEquipMessage()
{
    gTownMenu_MESSAGE.openMessageForMENU();
    TextAPI::setMACRO0(1, 0x50000000, MenuStatusInfo::getPlayerIndex(target_));
    TextAPI::setMACRO0(10, 0x40000000, itemID_);
    if (MenuStatusInfo::isPlayerCondition(target_, MenuStatusInfo::CONDITION_DEATH) == true) {
        gTownMenu_MESSAGE.addMessage(0xc40f3);
    } else {
        gTownMenu_MESSAGE.addMessage(0xc40f1);
    }
}

inline void TownMenu_ITEM_EQUIPCHECK::menuExecute()
{
}

void TownMenu_ITEM_EQUIPCHECK::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    target_ = playerControl->targetChara_;
    if (playerControl->targetItem_ == -1) {
        targetItem_ = (char)(MenuStatusInfo::getPlayerItemCount(target_) - 1);
    } else {
        targetItem_ = playerControl->getTargetItemIndexToAll();
    }
    itemID_ = MenuStatusInfo::getPlayerItemID(target_, targetItem_);
    mode_ = 0;
    curseSound_ = 0;
    cmn::g_cmnSoundManager.initialize();
}

void TownMenu_ITEM_EQUIPCHECK::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    drawPartyStatusWindows();
}

void TownMenu_ITEM_EQUIPCHECK::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (curseSound_ == 1) {
        if (cmn::g_cmnSoundManager.isPlaySound_ == 1) {
            cmn::g_cmnSoundManager.execSound();
            return;
        }
        showEquipMessage();
        curseSound_ = 0;
        mode_ = 2;
        return;
    }
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            equipItem();
            return;
        } else if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            close();
            openItemRoot();
        }
        return;
    }
    if (mode_ == 2) {
        openItemRoot();
    }
}

void TownMenu_ITEM_EQUIPCHECK::equipItem()
{
    switch (mode_) {
        case 0:
            if (MenuStatusInfo::isPlayerEquipEnable(target_, itemID_)) {
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessage(0xc40fd);
                gTownMenu_MESSAGE.setYesNo();
                mode_ = 1;
            } else {
                openItemRoot();
            }
            break;
        case 1: {
            ItemType equipType = status::UseItem::getEquipItemType(itemID_);
            MenuStatusInfo::setEquipItem(target_, targetItem_, equipType);
            if (status::UseItem::isCurse(itemID_) == true) {
                curseSound_ = 1;
                cmn::g_cmnSoundManager.setPlaySound(0xb);
                return;
            }
            showEquipMessage();
            mode_ = 2;
            break;
        }
        case 2:
            openItemRoot();
            break;
    }
}

void TownMenu_ITEM_EQUIPCHECK::openItemRoot()
{
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    close();
    gTownMenuItemSelectTargetChara.close();
    gTownMenuItemSelectTargetItem.close();
    int count;
    if (playerControl->activeFukuro_) {
        count = MenuStatusInfo::getFukuroItemCount();
    } else {
        count = MenuStatusInfo::getPlayerItemCount(playerControl->activeChara_);
    }
    if (count == 0) {
        gTownMenuItemCharaSelect.open();
    } else {
        gTownMenuItemSelectChara.open();
    }
}

#pragma ipa file
#include "ov019/townmenu/town_operation/TownMenu_OPERATION_EQUIPITEM.hpp"
#include "ov019/townmenu/town_operation/TownMenu_OPERATION_EQUIP.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "ov019/townmenu/TownMenu_ROOT.hpp"
#include "ov019/townmenu/MenuTemplate_town.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuTemplate.hpp"
#include "main/status/HaveItem.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/UseItem.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

inline status::HaveItem& status::HaveStatusInfo::getHaveItem()
{
    return haveItem_;
}

inline void status::HaveItem::setSortEnable(bool flag)
{
    sortEnable_ = flag;
}

inline void TownMenuPlayerControl::setActiveItem(short item)
{
    activeItem_ = item;
}

inline char TownMenuPlayerControl::getActiveItemPage()
{
    return activeItemPage_;
}

inline void TownMenuPlayerControl::setActiveItemPage(char page)
{
    activeItemPage_ = page;
}

void TownMenu_OPERATION_EQUIPITEM::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    itemItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    removeItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    itemNavigator_.setupBase();
    removeNavigator_.setupBase();
    status::HaveItem::setSortEnable(true);
    curseSound_ = 0;
    itemType_ = ITEM_WEAPON;
    itemCount_ = 0;
    for (int i = 0; i < 12; i++) {
        itemPosList_[i] = 0;
    }
    setItemTypeList();
    itemNavigator_.setup(2, 3, itemCount_);
    cmn::g_cmnSoundManager.initialize();
}

void TownMenu_OPERATION_EQUIPITEM::menuExecute()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    setupItemIcon32Layout2x3(&itemItem_, itemNavigator_.getCountInPage(), itemItem_.active_);
    townMenuRemoveEquip(&removeItem_);
}

void TownMenu_OPERATION_EQUIPITEM::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (!gTownMenu_MESSAGE.isOpen()) {
        if (curseSound_ == 1) {
            drawTownCommandCursor(0x14, 0x18);
        } else {
            itemItem_.drawActive();
            removeItem_.drawActive();
        }
        drawEquipScreen(itemPosList_, itemCount_, itemType_);
    }
}

void TownMenu_OPERATION_EQUIPITEM::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (curseSound_ == 1) {
        if (cmn::g_cmnSoundManager.isPlaySound_ == 1) {
            cmn::g_cmnSoundManager.execSound();
            return;
        }
        itemType_++;
        setItemTypeList();
        itemItem_.active_ = 0;
        itemNavigator_.setPageNo(0);
        TownMenuPlayerControl::getSingleton()->activeItemPage_ = 0;
        curseSound_ = 0;
        redraw_ = 1;
        return;
    }
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
        }
        return;
    }
    itemNavigator_.setup(2, 3, itemCount_);
    int result = MenuUpdate_Assist::menuSelect(itemItem_, itemNavigator_);
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    if (result != 0) {
        playerControl->activeItemPage_ = itemNavigator_.getPageNo();
        playerControl->activeItem_ = itemPosList_[itemNavigator_.getIndex(itemItem_.active_)];
        if (result == 3) {
            itemType_--;
            if (itemType_ < 0) {
                close();
                gTownMenu_OPERATION_EQUIP.open();
                return;
            }
            setItemTypeList();
            itemItem_.active_ = 0;
            itemNavigator_.setPageNo(0);
            TownMenuPlayerControl::getSingleton()->activeItemPage_ = 0;
        }
        if (result == 2) {
            setEquip();
            if (itemType_ > ITEM_ACCESSORY) {
                close();
                gTownMenu_OPERATION_EQUIP.open();
            }
        }
        if (result == 4 || result == 5) {
            itemItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
            removeItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
            removeItem_.active_ = 0;
            playerControl->activeItem_ = -1;
        }
        redraw_ = 1;
        return;
    }
    removeNavigator_.setup(1, 1, 1);
    int removeResult = MenuUpdate_Assist::menuSelect(removeItem_, removeNavigator_);
    if (removeResult == 0) {
        return;
    }
    if (removeResult == 3) {
        itemType_--;
        if (itemType_ < 0) {
            close();
            gTownMenu_OPERATION_EQUIP.open();
            return;
        }
        setItemTypeList();
    }
    if (removeResult == 2) {
        MenuStatusInfo::resetEquipItem(playerControl->activeChara_, (ItemType)itemType_);
        itemType_++;
        setItemTypeList();
        if (itemType_ > ITEM_ACCESSORY) {
            close();
            gTownMenu_OPERATION_EQUIP.open();
            return;
        }
    }
    if (removeResult == 4 && itemCount_ != 0) {
        int active = 4;
        itemItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
        removeItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        while (active >= itemCount_ - itemNavigator_.getIndex(itemItem_.active_)) {
            active -= 2;
        }
        itemItem_.active_ = active;
        playerControl->activeItem_ = itemPosList_[itemNavigator_.getIndex(active)];
    }
    if (removeResult == 5 && itemCount_ != 0) {
        itemItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
        removeItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        itemItem_.active_ = 0;
        playerControl->activeItem_ = itemPosList_[itemNavigator_.getIndex(0)];
    }
    if (removeResult == 7 && itemCount_ > 6) {
        int page = playerControl->activeItemPage_ + 1 > 1 ? 0 : 1;
        playerControl->activeItemPage_ = page;
        removeNavigator_.setPageNo(page);
        itemNavigator_.setPageNo(page);
    }
    if (removeResult == 6 && itemCount_ > 6) {
        int page = playerControl->activeItemPage_ - 1 < 0 ? 1 : 0;
        playerControl->activeItemPage_ = page;
        removeNavigator_.setPageNo(page);
        itemNavigator_.setPageNo(page);
    }
    redraw_ = 1;
}

void TownMenu_OPERATION_EQUIPITEM::setItemTypeList()
{
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int activeChara = playerControl->activeChara_;
    int count = MenuStatusInfo::getPlayerItemCount(activeChara);
    int page = itemNavigator_.getPageNo();
    itemCount_ = 0;
    for (int i = 0; i < 12; i++) {
        itemPosList_[i] = 0;
    }
    for (int i = 0; i < count; i++) {
        if (itemType_ == status::UseItem::getEquipItemType(MenuStatusInfo::getPlayerItemID(activeChara, i))) {
            itemPosList_[itemCount_] = i;
            itemCount_++;
        }
    }
    if (itemCount_ == 0) {
        itemItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        removeItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
        playerControl->activeItem_ = -1;
    } else {
        itemItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
        removeItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        playerControl->activeItem_ = itemPosList_[0];
    }
}

void TownMenu_OPERATION_EQUIPITEM::setEquip()
{
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int activeChara = playerControl->activeChara_;
    int activeItem = itemPosList_[itemNavigator_.getIndex(itemItem_.active_)];
    int itemID = MenuStatusInfo::getPlayerItemID(activeChara, activeItem);
    if (MenuStatusInfo::setEquipItem(activeChara, activeItem, (ItemType)itemType_) == MenuStatusInfo::EQUIP_FAILED) {
        gTownMenu_MESSAGE.openMessageForMENU();
        TextAPI::setMACRO0(1, 0x50000000, MenuStatusInfo::getPlayerIndex(activeChara));
        TextAPI::setMACRO0(10, 0x40000000, itemID);
        gTownMenu_MESSAGE.addMessage(0xc40fb);
    } else if (status::UseItem::isCurse(itemID) == true) {
        curseSound_ = 1;
        cmn::g_cmnSoundManager.setPlaySound(0xb);
        return;
    } else {
        itemType_++;
        setItemTypeList();
    }
    itemItem_.active_ = 0;
    itemNavigator_.setPageNo(0);
    playerControl->activeItemPage_ = 0;
}

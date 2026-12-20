#include "ov019/townmenu/town_item/TownMenu_ITEM_USE.hpp"
#include "ov019/townmenu/town_item/TownMenuItemSelectChara.hpp"
#include "ov019/townmenu/town_item/TownMenuItemCharaSelect.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "ov019/townmenu/TownMenu_ROOT.hpp"
#include "ov019/townmenu/MenuTemplate_town.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "main/action/NormalActionFlowManager.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"
#include "main/window/MenuStateControl.hpp"

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

#pragma thumb on

inline void TownMenu_ITEM_USE_setUseItem(int itemID)
{
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    talk.setUseItem(itemID);
}

void TownMenu_ITEM_USE::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    activeItem_ = playerControl->getActiveItemIndexToAll();
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    navigator_.setup(2, 2, MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL));
    isUse_ = 0;
    isItemEmpty_ = 0;
    activeFukuro_ = playerControl->activeFukuro_;
    setActiveChara();
    if (activeFukuro_ == 1) {
        itemID_ = MenuStatusInfo::getFukuroItemID(playerControl->activeItem_, playerControl->activeItemPage_);
    } else {
        itemID_ = MenuStatusInfo::getPlayerItemID(activeChara_, activeItem_);
    }
    int page = playerControl->targetCharaPage_;
    menuItem_.active_ = dss::clamp<int>(playerControl->targetChara_ - page * 4, 0, 3);
    navigator_.setPageNo(page);
    useActionParam_.clear();
}

void TownMenu_ITEM_USE::menuExecute()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    townMenuPageTargetChara(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

void TownMenu_ITEM_USE::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    int open = gTownMenu_MESSAGE.isOpen();
    drawItemUseTargetScreen(open, itemID_, navigator_.getPageNo());
    if (!open) {
        menuItem_.drawActive();
    }
}

void TownMenu_ITEM_USE::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    if (isUse_ == 1) {
        if (action::NormalActionFlowManager::getSingleton()->execute() == 1) {
            if (action::ActionFlow::actionFlowState_ != 0) {
                redraw_ = 1;
            }
            return;
        }
        isUse_ = 0;
    }
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            if (activeFukuro_ == 1) {
                TownMenuPlayerControl::getSingleton()->setFukuroActiveItemByChangeMax();
                if (MenuStatusInfo::getFukuroItemCount() == 0) {
                    isItemEmpty_ = 1;
                }
            } else {
                TownMenuPlayerControl::getSingleton()->setPlayerActiveItemByChangeMax();
                if (MenuStatusInfo::getPlayerItemCount(activeChara_) == 0) {
                    isItemEmpty_ = 1;
                }
            }
            gTownMenu_MESSAGE.close();
            close();
            if (itemID_ == 0xd5) {
                gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
                cmn::GameManager::getSingleton().resetParty();
                status::g_MenuStatusWork.bookingFlag_ = 5;
                window::gMenuStateControl.townMenu_ = 2;
                TownMenuPlayerControl::getSingleton()->initializeLock_ = 1;
                return;
            }
            if (isItemEmpty_ == 1) {
                gTownMenuItemCharaSelect.open();
            } else {
                gTownMenuItemSelectChara.open();
            }
        }
        return;
    }
    navigator_.setup(2, 2, MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    playerControl->targetChara_ = navigator_.getIndex(menuItem_.active_);
    playerControl->targetCharaPage_ = navigator_.getPageNo();
    if (result == 3) {
        playerControl->targetChara_ = 0;
        playerControl->targetCharaPage_ = 0;
        close();
        gTownMenuItemSelectChara.open();
    }
    if (result == 2) {
        itemUse();
    }
    redraw_ = 1;
}

void TownMenu_ITEM_USE::setActiveChara()
{
    if (activeFukuro_ == 0) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        int player = MenuStatusInfo::getPlayerIndex(TownMenuPlayerControl::getSingleton()->activeChara_);
        MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
        int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
        for (int i = 0; i < count; i++) {
            if (MenuStatusInfo::isPlayerType(i, MenuStatusInfo::TYPE_NORMAL_NPC) != true && player == MenuStatusInfo::getPlayerIndex(i)) {
                activeChara_ = i;
                return;
            }
        }
    }
}

void TownMenu_ITEM_USE::itemUse()
{
    int target = navigator_.getIndex(menuItem_.active_);
    int actor = activeChara_;
    if (activeFukuro_ == 1) {
        if (itemID_ == 0xca) {
            actor = target;
            if (MenuStatusInfo::isPlayerCondition(target, MenuStatusInfo::CONDITION_DEATH) == true) {
                TextAPI::setMACRO0(1, 0x50000000, MenuStatusInfo::getPlayerIndex(target));
                TextAPI::setMACRO0(10, 0x40000000, 0xca);
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessage(0xc4128);
                return;
            }
        } else {
            actor = MenuStatusInfo::getLeadPc();
        }
    }
    status::g_MenuStatusWork.actorIndex_ = MenuStatusInfo::getPlayerIndex(actor);
    TownMenu_ITEM_USE_setUseItem(itemID_);
    if (status::g_MenuStatusWork.selectList(itemID_) == true) {
        status::g_MenuStatusWork.menuEventFlag_ = 1;
        close();
        gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        cmn::GameManager::getSingleton().playerManager_->setLock(true);
        return;
    }
    MenuStatusInfo::useItem(useActionParam_, actor, target, activeItem_, itemID_, activeFukuro_);
    isUse_ = 1;
}

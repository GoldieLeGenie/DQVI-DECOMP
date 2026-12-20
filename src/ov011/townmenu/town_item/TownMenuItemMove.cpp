#include "ov019/townmenu/town_item/TownMenuItemMove.hpp"
#include "ov019/townmenu/town_item/TownMenuItemSelectChara.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "ov019/townmenu/TownMenu_ROOT.hpp"
#include "ov019/townmenu/MenuTemplate_town.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "main/action/NormalActionFlowManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/menu/MenuDataCommon.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/status/MenuStatusWork.hpp"

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

#pragma thumb on

void TownMenuItemMove::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    townCount_ = 0;
    isUse_ = 0;
    for (int i = 1; i < 39; i++) {
        if (menu::MenuDataCommon::isRuraEnable(i) == true) {
            townList_[townCount_] = i;
            townCount_++;
        }
    }
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    if (playerControl->activeFukuro_ == 1) {
        itemID_ = MenuStatusInfo::getFukuroItemID(playerControl->activeItem_, playerControl->activeItemPage_);
    } else {
        itemID_ = MenuStatusInfo::getPlayerItemID(playerControl->activeChara_, playerControl->getActiveItemIndexToAll());
    }
    navigator_.setup(2, 4, townCount_);
    useActionParam_.clear();
}

void TownMenuItemMove::menuExecute()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    townMenuSelectMagic(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

void TownMenuItemMove::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    int open = gTownMenu_MESSAGE.isOpen();
    drawItemMoveScreen(open, navigator_.getPageNo());
    if (!open) {
        menuItem_.drawActive();
    }
}

void TownMenuItemMove::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (isUse_ == 1) {
        if (action::NormalActionFlowManager::getSingleton()->execute() == 1) {
            if (action::ActionFlow::actionFlowState_ != 0) {
                redraw_ = 1;
            }
            return;
        }
        isUse_ = 0;
    }
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
                TownMenuPlayerControl::getSingleton()->setFukuroActiveItemByChangeMax();
            } else {
                TownMenuPlayerControl::getSingleton()->setPlayerActiveItemByChangeMax();
            }
            gTownMenu_MESSAGE.close();
            close();
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            if (useActionParam_.unknown658_ == 1) {
                cmn::g_cmnPartyInfo.menuAction_ = 1;
                g_StageTemporary.setRuraTownID(townList_[navigator_.getIndex(menuItem_.active_)]);
                cmn::PartyTalk::getSingleton().resetPreMessage();
                return;
            }
            if (!status::g_StageAttribute.isRula() && !status::g_StageAttribute.isRulaDisable()) {
                cmn::g_cmnPartyInfo.menuAction_ = 2;
            }
        }
        return;
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    navigator_.setup(2, 4, townCount_);
    if (result == 0) {
        return;
    }
    if (result == 3) {
        close();
        gTownMenuItemSelectChara.open();
    }
    if (result == 2) {
        execRura();
    }
    redraw_ = 1;
}

void TownMenuItemMove::execRura()
{
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int actor = playerControl->activeChara_;
    int fukuro = playerControl->activeFukuro_;
    if (fukuro == 1) {
        actor = MenuStatusInfo::getLeadPc();
    }
    status::g_MenuStatusWork.actorIndex_ = MenuStatusInfo::getPlayerIndex(actor);
    if (status::g_MenuStatusWork.selectList(itemID_) == true) {
        status::g_MenuStatusWork.eventInnStart_ = 1;
        g_StageTemporary.setRuraTownID(townList_[navigator_.getIndex(menuItem_.active_)]);
        close();
        gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        cmn::GameManager::getSingleton().playerManager_->setLock(true);
        return;
    }
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (status::g_StageAttribute.isRulaDisable() == true && status::g_MenuStatusWork.luraMessage_[0] != 0) {
        for (int i = 0; i < 3; i++) {
            cmn::g_talkSound.setOrderMessage(status::g_MenuStatusWork.luraVoice_[i]);
        }
        cmn::g_talkSound.setMessageSound(3, -1);
        gTownMenu_MESSAGE.openMessageForTALK();
        cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
        talk.resetPreMessage();
        for (int i = 0; i < 3; i++) {
            int message = status::g_MenuStatusWork.luraMessage_[i];
            if (message != 0) {
                gTownMenu_MESSAGE.addMessage(message);
                talk.setPreMessageNo(message);
            }
        }
        return;
    }
    if (!status::g_StageAttribute.isRula() && !status::g_StageAttribute.isRulaDisable()) {
        MenuStatusInfo::resultMessageEnable_ = 0;
    }
    MenuStatusInfo::useItem(useActionParam_, actor, actor, playerControl->getActiveItemIndexToAll(), itemID_, fukuro);
    isUse_ = 1;
}

#include "ov019/townmenu/town_item/TownMenuItemSelectCommandUse.hpp"
#include "ov019/townmenu/town_item/TownMenuItemSelectChara.hpp"
#include "ov019/townmenu/town_item/TownMenuItemCharaSelect.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "ov019/townmenu/TownMenu_ROOT.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "main/action/NormalActionFlowManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/util/PartUtility.hpp"

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

#pragma thumb on

inline void TownMenuItemSelectCommandUse_setUseItem(int itemID)
{
    cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
    talk.setUseItem(itemID);
}

inline void TownMenuItemSelectCommandUse::menuExecute()
{
}

void TownMenuItemSelectCommandUse::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    if (playerControl->activeFukuro_ == 1) {
        itemID_ = MenuStatusInfo::getFukuroItemID(playerControl->activeItem_, playerControl->activeItemPage_);
    } else {
        int chara = playerControl->activeChara_;
        itemID_ = MenuStatusInfo::getPlayerItemID(chara, playerControl->getActiveItemIndexToAll());
    }
    useActionParam_.clear();
    useItemNoTarget();
}

void TownMenuItemSelectCommandUse::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    drawPartyStatusWindows();
}

void TownMenuItemSelectCommandUse::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (isUse_ == 1) {
        if (action::NormalActionFlowManager::getSingleton()->execute() == 1) {
            if (action::ActionFlow::actionFlowState_ != 0) {
                redraw_ = 1;
            }
            return;
        }
        action::NormalMessage::setOpenMenuOnce(false);
        isUse_ = 0;
    }
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (itemID_ == 0xf1 && useActionParam_.unknown658_ == 1) {
                cmn::g_cmnPartyInfo.menuAction_ = 0x12;
                close();
                gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
                return;
            }
            TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
            if (playerControl->activeFukuro_ == 1) {
                playerControl->setFukuroActiveItemByChangeMax();
            } else {
                playerControl->setPlayerActiveItemByChangeMax();
            }
            resultItem();
        }
    }
}

void TownMenuItemSelectCommandUse::useItemNoTarget()
{
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int actor = playerControl->activeChara_;
    int activeItem = playerControl->getActiveItemIndexToAll();
    int fukuro = playerControl->activeFukuro_;
    int target = -1;
    if (fukuro == 1) {
        actor = MenuStatusInfo::getLeadPc();
    }
    status::g_MenuStatusWork.actorIndex_ = MenuStatusInfo::getPlayerIndex(actor);
    TownMenuItemSelectCommandUse_setUseItem(itemID_);
    if (status::g_MenuStatusWork.selectList(itemID_) == true) {
        close();
        status::g_MenuStatusWork.menuEventFlag_ = 1;
        gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        cmn::GameManager::getSingleton().playerManager_->setLock(true);
        return;
    }
    if (itemID_ == 0xf1 && utl::PartUtility::isFieldPart() == true && fld::FieldPlayerManager::getSingleton().isGoToFieldSea() == true) {
        MenuStatusInfo::resultMessageEnable_ = 0;
    }
    if (itemID_ == 0xca) {
        target = actor;
    }
    MenuStatusInfo::useItem(useActionParam_, actor, target, activeItem, itemID_, fukuro);
    isUse_ = 1;
}

void TownMenuItemSelectCommandUse::closeMenuCheck()
{
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int count;
    if (playerControl->activeFukuro_ == 1) {
        count = MenuStatusInfo::getFukuroItemCount();
    } else {
        count = MenuStatusInfo::getPlayerItemCount(playerControl->activeChara_);
    }
    close();
    if (count == 0) {
        gTownMenuItemCharaSelect.open();
    } else {
        gTownMenuItemSelectChara.open();
    }
}

void TownMenuItemSelectCommandUse::resultItem()
{
    if (itemID_ == 0xd3) {
        close();
        gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        return;
    }
    int location = 0;
    switch (itemID_) {
        case 0xee:
            location = 0xe;
            break;
        case 0xf6:
            location = 0x10;
            break;
    }
    if (useActionParam_.unknown658_ == 1 && location != 0) {
        close();
        gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        cmn::g_cmnPartyInfo.menuAction_ = location;
        return;
    }
    closeMenuCheck();
}

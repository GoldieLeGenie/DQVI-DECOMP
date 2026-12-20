#include "ov019/townmenu/town_magic/TownMenu_MAGIC_MOVE.hpp"
#include "ov019/townmenu/town_magic/TownMenu_MAGIC_ROOT.hpp"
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
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/status/UseAction.hpp"

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

#pragma thumb on

void TownMenu_MAGIC_MOVE::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    townCount_ = 0;
    for (int i = 0; i < 38; i++) {
        moveTown_[i] = 0;
    }
    for (int i = 1; i < 39; i++) {
        if (menu::MenuDataCommon::isRuraEnable(i) == true) {
            moveTown_[townCount_] = i;
            townCount_++;
        }
    }
    navigator_.setup(2, 4, townCount_);
    useActionParam_.clear();
    isUse_ = 0;
}

void TownMenu_MAGIC_MOVE::menuExecute()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    townMenuSelectMagic(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

void TownMenu_MAGIC_MOVE::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    int open = gTownMenu_MESSAGE.isOpen();
    drawWarpTownSelectScreen(open, navigator_.getPageNo());
    if (!open) {
        menuItem_.drawActive();
    }
}

void TownMenu_MAGIC_MOVE::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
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
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            close();
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            if (useActionParam_.unknown658_ == 1) {
                cmn::g_cmnPartyInfo.menuAction_ = 1;
                g_StageTemporary.setRuraTownID(moveTown_[navigator_.getIndex(menuItem_.active_)]);
                cmn::PartyTalk::getSingleton().resetPreMessage();
                return;
            }
            if (menu::MenuDataCommon::getStatus(TownMenuPlayerControl::getSingleton()->activeChara_, menu::MenuDataCommon::NOWMP, 0) > 0 &&
                !status::g_StageAttribute.isRula() && !status::g_StageAttribute.isRulaDisable()) {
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
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    if (result == 3) {
        close();
        gTownMenu_MAGIC_ROOT.open();
    }
    if (result == 2) {
        moveTown();
    }
    redraw_ = 1;
}

void TownMenu_MAGIC_MOVE::moveTown()
{
    int actor = TownMenuPlayerControl::getSingleton()->activeChara_;
    status::g_MenuStatusWork.actorIndex_ = MenuStatusInfo::getPlayerIndex(actor);
    if (status::g_MenuStatusWork.menuEventMagic_ == 0xb3) {
        int useMp = status::UseAction::getUseMp(0xb3);
        useMp = MenuStatusInfo::getHaveStatusInfo(actor).getJobUseMp(useMp);
        int mp = MenuStatusInfo::getHaveStatusInfo(actor).getMp();
        MenuStatusInfo::getHaveStatusInfo(actor).setMp(mp - useMp);
        status::g_MenuStatusWork.menuEventFlag_ = 1;
        g_StageTemporary.setRuraTownID(moveTown_[navigator_.getIndex(menuItem_.active_)]);
        close();
        gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        cmn::GameManager::getSingleton().playerManager_->setLock(true);
        return;
    }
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
    if (menu::MenuDataCommon::getStatus(actor, menu::MenuDataCommon::NOWMP, 0) > 0 &&
        !status::g_StageAttribute.isRula() && !status::g_StageAttribute.isRulaDisable()) {
        MenuStatusInfo::resultMessageEnable_ = 0;
    }
    MenuStatusInfo::useMagic(useActionParam_, actor, actor, MenuStatusInfo::getPlayerActionIndex(actor, 0xb3, MenuStatusInfo::USE_TOWN), 0xb3);
    isUse_ = 1;
}

#include "ov019/townmenu/town_magic/TownMenu_MAGIC_CHARSELECT.hpp"
#include "ov019/townmenu/town_magic/TownMenu_MAGIC_ROOT.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "ov019/townmenu/TownMenu_ROOT.hpp"
#include "ov019/townmenu/MenuTemplate_town.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "main/action/NormalActionFlowManager.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/window/MenuStateControl.hpp"

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

#pragma thumb on

inline void TownMenuPlayerControl::setTargetChara(unsigned char target)
{
    targetChara_ = target;
}

inline void TownMenuPlayerControl::setTargetItemPage(char page)
{
    targetItemPage_ = page;
}

void TownMenu_MAGIC_CHARSELECT::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    menuItem_.active_ = playerControl->targetChara_;
    navigator_.setupBase();
    navigator_.setup(2, 2, MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL));
    navigator_.setPageNo(playerControl->targetItemPage_);
    magicID_ = MenuStatusInfo::getPlayerActionID(playerControl->activeChara_, playerControl->activeMagic_, MenuStatusInfo::USE_TOWN);
    isUse_ = 0;
}

void TownMenu_MAGIC_CHARSELECT::menuExecute()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    townMenuPageTargetChara(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

void TownMenu_MAGIC_CHARSELECT::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    int open = gTownMenu_MESSAGE.isOpen();
    drawMagicTargetSelectScreen(open, navigator_.getPageNo());
    if (!open) {
        menuItem_.drawActive();
    }
}

void TownMenu_MAGIC_CHARSELECT::menuUpdate()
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
            if (resultRebirth() == 1) {
                close();
                gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
                cmn::GameManager::getSingleton().resetParty();
                status::g_MenuStatusWork.bookingFlag_ = 5;
                window::gMenuStateControl.townMenu_ = 1;
                TownMenuPlayerControl::getSingleton()->initializeLock_ = 1;
                return;
            }
            gTownMenu_MESSAGE.close();
            close();
            gTownMenu_MAGIC_ROOT.open();
        }
        return;
    }
    navigator_.setup(2, 2, MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    if (result == 3) {
        close();
        gTownMenu_MAGIC_ROOT.open();
    }
    if (result == 2) {
        useMagic();
    }
    TownMenuPlayerControl::getSingleton()->setTargetChara(menuItem_.active_);
    TownMenuPlayerControl::getSingleton()->setTargetItemPage(navigator_.getPageNo());
    redraw_ = 1;
}

void TownMenu_MAGIC_CHARSELECT::useMagic()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    int actor = TownMenuPlayerControl::getSingleton()->activeChara_;
    int target = navigator_.getIndex(menuItem_.active_);
    int actionIndex = MenuStatusInfo::getPlayerActionIndex(actor, magicID_, MenuStatusInfo::USE_TOWN);
    MenuStatusInfo::useMagic(useActionParam_, actor, target, actionIndex, magicID_);
    isUse_ = 1;
}

int TownMenu_MAGIC_CHARSELECT::resultRebirth()
{
    if (magicID_ == 0xb1 || magicID_ == 0xb2) {
        return useActionParam_.unknown658_;
    }
    return 0;
}

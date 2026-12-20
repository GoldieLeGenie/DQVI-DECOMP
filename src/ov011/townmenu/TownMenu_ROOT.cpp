#pragma ipa file
#include "ov019/townmenu/TownMenu_ROOT.hpp"
#include "ov019/townmenu/TownMenu_PARTY_TALK.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "ov019/townmenu/MenuTemplate_town.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "ov019/townmenu/town_item/TownMenuItemCharaSelect.hpp"
#include "ov019/townmenu/town_magic/TownMenu_MAGIC_CASTERSELECT.hpp"
#include "ov019/townmenu/town_operation/TownMenu_OPERATION_ROOT.hpp"
#include "ov019/townmenu/town_status/TownMenu_STATUS.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"
#include "main/util/PartUtility.hpp"

#pragma thumb on

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

void TownMenu_ROOT::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = ROOT_TALK;
    TownMenuPlayerControl::getSingleton()->initialize();
    status::g_MenuStatusWork.bookingFlag_ = 0;
}

void TownMenu_ROOT::menuExecute()
{
    townMenuRoot(&menuItem_, menuItem_.active_);
}

void TownMenu_ROOT::menuDraw()
{
    int open = gTownMenu_MESSAGE.isOpen();
    drawRootMenuScreen(open);
    if (!open) {
        menuItem_.drawActive();
    }
}

void TownMenu_ROOT::menuUpdate()
{
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (menuItem_.active_ == ROOT_SEARCH || status::g_Story.chapter_ == 6) {
                close();
                stat_ = MENUBASE_STAT_OK;
            }
        }
        return;
    }
    navigator_.setup(2, 3, 6);
    if (frame_ < 2) {
        menuItem_.enableCancel_ = 0;
    } else {
        menuItem_.enableCancel_ = 1;
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        redraw_ = 1;
        if (result == 2) {
            executeCommand();
        }
        if (result == 3) {
            close();
            stat_ = MENUBASE_STAT_OK;
        }
    }
}

void TownMenu_ROOT::executeCommand()
{
    switch (menuItem_.active_) {
    case ROOT_TALK:
        if (utl::PartUtility::isTownPart() == 1 && twn::TownPlayerManager::getSingleton().checkTalkToCharacter() == true) {
            stat_ = MENUBASE_STAT_CANCEL;
            redraw_ = 1;
            cmn::g_cmnPartyInfo.menuAction_ = 6;
            return;
        }
        close();
        gTownMenu_PARTY_TALK.open();
        break;
    case ROOT_MAGIC:
        if (status::g_Story.chapter_ == 6) {
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(0xc423a);
            return;
        }
        openMagicMenu();
        break;
    case ROOT_ITEM:
        if (status::g_Story.chapter_ == 6) {
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(0xc423c);
            return;
        }
        close();
        gTownMenuItemCharaSelect.open();
        break;
    case ROOT_SEARCH: {
        if (status::g_Story.chapter_ == 6) {
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(0xc423e);
            return;
        }
        int alive = 0;
        int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
        for (int i = 0; i < count; i++) {
            if (!MenuStatusInfo::isPlayerCondition(i, MenuStatusInfo::CONDITION_DEATH)) {
                alive = 1;
            }
        }
        if (alive == 1) {
            stat_ = MENUBASE_STAT_CANCEL;
            redraw_ = 1;
            cmn::g_cmnPartyInfo.menuAction_ = 7;
        } else {
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(0xc44a2, 0xc44bd);
        }
        break;
    }
    case ROOT_STATUS:
        if (status::g_Story.chapter_ == 6) {
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(0xc4240);
            return;
        }
        close();
        gTownMenu_STATUS.open();
        break;
    case ROOT_OPERATION:
        if (status::g_Story.chapter_ == 6) {
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(0xc4242);
            return;
        }
        close();
        gTownMenu_OPERATION_ROOT.open();
        break;
    }
}

void TownMenu_ROOT::openMagicMenu()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    int playerIndex = 0;
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    for (int i = 0; i < count; i++) {
        if (MenuStatusInfo::getPlayerActionCount(i, MenuStatusInfo::USE_TOWN) > 0) {
            close();
            gTownMenu_MAGIC_CASTERSELECT.open();
            return;
        }
        if (playerIndex == 0) {
            playerIndex = MenuStatusInfo::getPlayerIndex(i);
        }
    }
    TextAPI::setMACRO0(1, 0x50000000, playerIndex);
    gTownMenu_MESSAGE.openMessageForMENU();
    gTownMenu_MESSAGE.addMessage(0xc4122);
}

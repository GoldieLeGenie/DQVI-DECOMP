#include "ov019/townmenu/town_operation/TownMenu_OPERATION_ROOT.hpp"
#include "ov019/townmenu/town_operation/TownMenu_OPERATION_ABORT.hpp"
#include "ov019/townmenu/town_operation/TownMenu_OPERATION_EQUIP.hpp"
#include "ov019/townmenu/town_operation/TownMenu_OPERATION_SETTING.hpp"
#include "ov019/townmenu/town_operation/TownMenu_OPERATION_SHIFT_PARTY.hpp"
#include "ov019/townmenu/town_operation/TownMenu_OPERATION_SORTITEM.hpp"
#include "ov019/townmenu/town_operation/TownMenu_OPERATION_TACTICS.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "ov019/townmenu/TownMenu_ROOT.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "ov019/townmenu/MenuTemplate_town.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/PartyStatusMantan.hpp"

#pragma thumb on

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

extern int g_trialMode;                       // 1: trial version (the last command is hidden)

inline unsigned char TownMenuPlayerControl::getActiveTactics()
{
    return activeTactics_;
}

inline void TownMenuPlayerControl::setActiveTactics(unsigned char tactics)
{
    activeTactics_ = tactics;
}

inline void TownMenu_OPERATION_SORTITEM::setSortMode(SORT_MODE mode)
{
    m_mode = mode;
}

void TownMenu_OPERATION_ROOT::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    menuItem_.active_ = TownMenuPlayerControl::getSingleton()->getActiveTactics();
    isMantan_ = 0;
    mantanDone_ = 0;
}

void TownMenu_OPERATION_ROOT::menuExecute()
{
    if (!gTownMenu_MESSAGE.isOpen()) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        if (g_trialMode == 1) {
            townMenuOperation(&menuItem_, menuItem_.active_, OP_EOF - 1);
        } else {
            townMenuOperation(&menuItem_, menuItem_.active_, OP_EOF);
        }
    }
}

void TownMenu_OPERATION_ROOT::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    int open = gTownMenu_MESSAGE.isOpen();
    drawOperationRootScreen(open);
    if (!open) {
        menuItem_.drawActive();
    }
}

void TownMenu_OPERATION_ROOT::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (isMantan_ == 1) {
        isMantan_ = status::PartyStatusMantan::getSingleton()->execute();
        if (status::PartyStatusMantan::isUpdate() == true) {
            redraw_ = 1;
        }
        return;
    }
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (menuItem_.active_ == OP_MANTAN && mantanDone_ == 1) {
                close();
                gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
                return;
            }
        }
        return;
    }
    if (g_trialMode == 1) {
        navigator_.setup(2, 4, OP_EOF - 1);
    } else {
        navigator_.setup(2, 4, OP_EOF);
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        if (result == 2) {
            TownMenuPlayerControl::getSingleton()->setActiveTactics(menuItem_.active_);
            switch (menuItem_.active_) {
                case OP_MANTAN:
                    if (status::PartyStatusMantan::getSingleton()->isEnable() == true) {
                        isMantan_ = 1;
                        mantanDone_ = 1;
                    } else {
                        gTownMenu_MESSAGE.openMessageForMENU();
                        gTownMenu_MESSAGE.addMessage(0xc41e5);
                    }
                    break;
                case OP_EQUIP:
                    close();
                    TownMenuPlayerControl::getSingleton()->activeChara_ = 0;
                    gTownMenu_OPERATION_EQUIP.open();
                    break;
                case OP_ARRAY:
                    boxUpArray();
                    break;
                case OP_TACTICS:
                    checkTactics();
                    break;
                case OP_SORTITEM:
                    close();
                    gTownMenu_OPERATION_SORTITEM.setSortMode(TownMenu_OPERATION_SORTITEM::SORT_ITEM);
                    gTownMenu_OPERATION_SORTITEM.open();
                    break;
                case OP_SORTFUKURO:
                    close();
                    gTownMenu_OPERATION_SORTITEM.setSortMode(TownMenu_OPERATION_SORTITEM::SORT_SACK);
                    gTownMenu_OPERATION_SORTITEM.open();
                    break;
                case OP_SETTING:
                    close();
                    gTownMenu_OPERATION_SETTING.open();
                    break;
                case OP_ABORT:
                    close();
                    gTownMenu_OPERATION_ABORT.open();
                    break;
            }
        }
        if (result == 3) {
            close();
            gTownMenu_ROOT.open();
            gTownMenu_ROOT.menuItem_.active_ = TownMenu_ROOT::ROOT_OPERATION;
        }
        redraw_ = 1;
    }
}

void TownMenu_OPERATION_ROOT::boxUpArray()
{
    MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
    if (MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) == 1) {
        gTownMenu_MESSAGE.openMessageForMENU();
        gTownMenu_MESSAGE.addMessage(0xc410e);
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    } else {
        close();
        gTownMenu_OPERATION_SHIFT_PARTY.open();
    }
}

void TownMenu_OPERATION_ROOT::checkTactics()
{
    int partyCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int count = 0;
    for (int i = 0; i < partyCount; i++) {
        if (!MenuStatusInfo::isPlayerType(i, MenuStatusInfo::TYPE_NORMAL_NPC) && !MenuStatusInfo::isPlayerType(i, (MenuStatusInfo::PLAYER_TYPE)4)) {
            count++;
        }
    }
    if (count == 1) {
        gTownMenu_MESSAGE.openMessageForMENU();
        gTownMenu_MESSAGE.addMessage(0xc410c);
    } else {
        TownMenuPlayerControl::getSingleton()->activeChara_ = 0;
        close();
        gTownMenu_OPERATION_TACTICS.open();
    }
}

#include "ov019/townmenu/town_status/TownMenu_STATUS.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "ov019/townmenu/TownMenu_ROOT.hpp"
#include "ov019/townmenu/MenuTemplate_town.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/StoryStatus.hpp"

#pragma thumb on

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

inline void TownMenuPlayerControl::setActiveChara(unsigned char chara)
{
    activeChara_ = chara;
}

void TownMenu_STATUS::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    mode_ = 0;
    navigator_.setupBase();
    navigator_.setup(5, 1, MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) + 1);
    playMinute_ = (status::g_Game.getPlayTime() % 216000) / 3600;
}

void TownMenu_STATUS::menuExecute()
{
    townMenuStatusChara(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

void TownMenu_STATUS::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    switch (mode_) {
        case 0:
            drawStatusMainPage();
            break;
        case 1:
            drawStatusSecondPage();
            break;
        case 2:
            drawStatusSpellPage(1);
            break;
        case 3:
            drawStatusSpellPage(0);
            break;
        case 4:
            drawStatusMoneyScreen();
            break;
        case 5:
            drawStatusPartySummaryScreen(-2, 1);
            break;
        case 6:
            drawStatusPartySummaryScreen(-2, 0);
            break;
    }
    menuItem_.drawActive();
}

void TownMenu_STATUS::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    if (mode_ == 4) {
        char minute = (status::g_Game.getPlayTime() % 216000) / 3600;
        if (playMinute_ != minute) {
            redraw_ = 1;
            playMinute_ = minute;
        }
    }
    int prevIndex = navigator_.getIndex(menuItem_.active_);
    navigator_.setup(5, 1, MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) + 1);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    int index = navigator_.getIndex(menuItem_.active_);
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int fukuro = 0;
    if (index == MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL)) {
        fukuro = 1;
    }
    int battleCount;
    int townCount;
    townCount = 0;
    battleCount = 0;
    int page = playerControl->activeItemPage_;
    playerControl->setActiveChara(index);
    playerControl->activeCharaPage_ = navigator_.getPageNo();
    if (fukuro == 0) {
        townCount = MenuStatusInfo::getPlayerActionCount(index, MenuStatusInfo::USE_TOWN);
        battleCount = MenuStatusInfo::getPlayerActionCount(index, MenuStatusInfo::USE_BATTLE);
    }
    if (result == 3) {
        if (mode_ == 2 || mode_ == 3) {
            if (page - 1 >= 0) {
                playerControl->activeItemPage_ = page - 1;
                redraw_ = 1;
                return;
            }
        }
        playerControl->activeItemPage_ = 0;
        mode_--;
        if (fukuro == 1 && mode_ >= 4) {
            redraw_ = 1;
            return;
        }
        if (fukuro == 0 && mode_ >= 0) {
            if (mode_ == 1 && status::g_Story.isDamaVisited() == 0 && status::g_Story.isJobOpened() == 0) {
                mode_--;
            }
            if (mode_ >= 0) {
                redraw_ = 1;
                return;
            }
        }
        close();
        gTownMenu_ROOT.open();
        gTownMenu_ROOT.menuItem_.active_ = TownMenu_ROOT::ROOT_STATUS;
        return;
    }
    if (result == 2) {
        if (fukuro == 1) {
            mode_++;
            if (mode_ > 6) {
                mode_ = 4;
            }
        } else {
            int mode = mode_;
            if (mode == 2 && page < (townCount - 1) / 24) {
                playerControl->activeItemPage_ = page + 1;
                redraw_ = 1;
                return;
            }
            if (mode == 3 && page < (battleCount - 1) / 24) {
                playerControl->activeItemPage_ = page + 1;
                redraw_ = 1;
                return;
            }
            mode_++;
            if (mode_ == 1 && status::g_Story.isDamaVisited() == 0 && status::g_Story.isJobOpened() == 0) {
                mode_++;
            }
            if (mode_ == 2 || mode_ == 3) {
                playerControl->activeItemPage_ = 0;
            }
            if (mode_ > 3) {
                mode_ = 0;
            }
        }
    }
    if (result == 8 || result == 9) {
        if (mode_ == 3) {
            townCount = battleCount;
        }
        if (result == 8) {
            if (page > 0) {
                page--;
            } else if (page <= 0) {
                page = (townCount - 1) / 24;
            }
        } else {
            if (page < (townCount - 1) / 24) {
                page++;
            } else if (page >= (townCount - 1) / 24) {
                page = 0;
            }
        }
        playerControl->activeItemPage_ = page;
    }
    int chara = playerControl->activeChara_;
    if (prevIndex != chara) {
        if (chara == MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL)) {
            mode_ = 4;
        } else {
            mode_ = 0;
        }
    }
    redraw_ = 1;
}

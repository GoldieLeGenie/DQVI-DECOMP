#pragma ipa file
#include "ov019/townmenu/town_item/TownMenuItemSelectChara.hpp"
#include "ov019/townmenu/town_item/TownMenuItemSelectCommand.hpp"
#include "ov019/townmenu/town_item/TownMenuItemCharaSelect.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MenuTemplate.hpp"
#include "main/status/MenuStatusWork.hpp"

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

#pragma thumb on

inline void TownMenuPlayerControl::setActiveItem(short item)
{
    activeItem_ = item;
}

inline void TownMenuPlayerControl::setActiveItemPage(char page)
{
    activeItemPage_ = page;
}

void TownMenuItemSelectChara::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = TownMenuPlayerControl::getSingleton()->activeItem_;
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int activeChara = playerControl->activeChara_;
    activeFukuro_ = playerControl->activeFukuro_;
    navigator_.setupBase();
    if (activeFukuro_ == 1) {
        navigator_.setup(2, 3, MenuStatusInfo::getFukuroItemCount());
    } else {
        navigator_.setup(2, 3, MenuStatusInfo::getPlayerItemCount(activeChara));
    }
    navigator_.setPageNo(playerControl->activeItemPage_);
}

void TownMenuItemSelectChara::menuExecute()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    setupItemIcon32Layout2x3(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

void TownMenuItemSelectChara::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    drawItemSelectScreen(0, navigator_.getPageNo());
    menuItem_.drawActive();
}

void TownMenuItemSelectChara::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    if (activeFukuro_ == 1) {
        navigator_.setup(2, 3, MenuStatusInfo::getFukuroItemCount());
    } else {
        navigator_.setup(2, 3, MenuStatusInfo::getPlayerItemCount(playerControl->activeChara_));
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        if (result == 3) {
            if (activeFukuro_ == 0) {
                playerControl->setActiveItem(0);
                playerControl->setActiveItemPage(0);
            }
            close();
            gTownMenuItemCharaSelect.open();
        }
        if (result == 2) {
            close();
            gTownMenuItemSelectCommand.open();
        }
        if (activeFukuro_ == 1) {
            int active = menuItem_.active_;
            if (result == 9) {
                menuItem_.active_ = navigator_.pageNext(active);
            }
            if (result == 8) {
                menuItem_.active_ = navigator_.pageBack(active);
            }
        }
        playerControl->setActiveItem((unsigned char)menuItem_.active_);
        playerControl->setActiveItemPage(navigator_.getPageNo());
        if (activeFukuro_ == 1) {
            status::g_MenuStatusWork.sackActive_ = menuItem_.active_;
            status::g_MenuStatusWork.sackActivePage_ = navigator_.getPageNo();
        }
        redraw_ = 1;
    }
}

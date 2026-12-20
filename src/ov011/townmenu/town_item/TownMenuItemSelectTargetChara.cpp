#pragma ipa file
#include "ov019/townmenu/town_item/TownMenuItemSelectTargetChara.hpp"
#include "ov019/townmenu/town_item/TownMenu_ITEM_CHECKTARGET.hpp"
#include "ov019/townmenu/town_item/TownMenuItemSelectCommand.hpp"
#include "ov019/townmenu/town_item/TownMenuItemSelectTargetItem.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "ov019/townmenu/MenuTemplate_town.hpp"
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"

#pragma thumb on

using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

inline int menu::MenuItem::getActive()
{
    return active_;
}

inline void TownMenuPlayerControl::setTargetChara(unsigned char target)
{
    targetChara_ = target;
}

void TownMenuItemSelectTargetChara::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = playerControl->targetChara_;
    navigator_.setupBase();
    charaCount_ = playerControl->getDrawCharaCount(menu::TOWN_MENU_ITEM);
}

void TownMenuItemSelectTargetChara::menuExecute()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (charaCount_ <= 5) {
        townMenuItemSelectHalfChara(&menuItem_, charaCount_, menuItem_.active_);
    } else {
        townMenuItemSelectChara(&menuItem_, charaCount_, menuItem_.active_);
    }
}

void TownMenuItemSelectTargetChara::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    int open = gTownMenu_MESSAGE.isOpen();
    drawItemTargetCharaScreen(open);
    if (!open) {
        menuItem_.drawActive();
    }
}

void TownMenuItemSelectTargetChara::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    navigator_.setup(5, 2, charaCount_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    playerControl->targetFukuro_ = menuItem_.getActive() == MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) ? 1 : 0;
    playerControl->setTargetChara(menuItem_.active_);
    if (result == 3) {
        playerControl->targetChara_ = 0;
        playerControl->targetFukuro_ = 0;
        close();
        gTownMenuItemSelectCommand.open();
        return;
    }
    if (result == 2) {
        if (playerControl->targetFukuro_ == 1) {
            close();
            gTownMenu_ITEM_CHECKTARGET.open();
            return;
        }
        int itemCount = MenuStatusInfo::getPlayerItemCount(menuItem_.active_);
        if (itemCount < 12) {
            if (itemCount == 6) {
                playerControl->targetItem_ = 0;
                playerControl->targetItemPage_ = 1;
            } else {
                playerControl->targetItemPage_ = itemCount / 6;
                if (itemCount > 6) {
                    itemCount -= 6;
                }
                playerControl->targetItem_ = (unsigned char)itemCount;
            }
        } else {
            playerControl->targetItem_ = 5;
            playerControl->targetItemPage_ = 1;
        }
        close();
        gTownMenuItemSelectTargetItem.open();
        return;
    }
    redraw_ = 1;
}

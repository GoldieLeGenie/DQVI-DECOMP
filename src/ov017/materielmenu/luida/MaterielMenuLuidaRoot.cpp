#include "ov017/materielmenu/luida/MaterielMenuLuidaRoot.hpp"
#include "ov017/materielmenu/luida/MaterielMenuLuidaAddPlayer.hpp"
#include "ov017/materielmenu/luida/MaterielMenuLuidaStatus.hpp"
#include "ov017/materielmenu/luida/MaterielMenuLuidaLeaveMessage.hpp"
#include "ov017/materielmenu/luida/MaterielMenuLuidaLeavePlayer.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/MenuStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on


namespace menu {

void MaterielMenuLuidaRoot::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    status::g_MenuStatusWork.ruidaMode_ = 0;
    MaterielMenuPlayerControl::getSingleton()->initialize();
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = active_;
    navigator_.setupBase();
    mode_ = MODE_START;
    isOpenSubmenu_ = 0;
    if (status::g_MenuStatusWork.returnMenuType_ == 2) {
        close();
        gMaterielMenuLuidaAddPlayer.open();
        return;
    }
    if (status::g_MenuStatusWork.returnMenuType_ == 3) {
        close();
        gMaterielMenuLuidaLeaveMessage.open();
    }
}

void MaterielMenuLuidaRoot::menuExecute()
{
    rootSelect();
}

void MaterielMenuLuidaRoot::menuDraw()
{
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == true && mode_ != MODE_OPEN_DRAW && mode_ != MODE_START) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        drawLuidaRootCommands();
        menuItem_.drawActive();
    }
}

void MaterielMenuLuidaRoot::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        if (gTownMenu_MESSAGE.isMessageWAITPROG()) {
            if (mode_ == MODE_START || mode_ == MODE_OPEN_DRAW) {
                mode_ = MODE_SELECT;
                redraw_ = 1;
                return;
            }
            if (mode_ == MODE_SELECT) {
                navigator_.setup(1, 4, 4);
                int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
                if (result != 0) {
                    if (result == 3) {
                        selectYameru();
                    }
                    if (result == 2) {
                        switch (menuItem_.active_) {
                            case 1:
                                selectKuwaeru();
                                break;
                            case 0:
                                openMessage(5, 0);
                                isOpenSubmenu_ = 1;
                                break;
                            case 2:
                                selectList();
                                break;
                            case 3:
                                selectYameru();
                                break;
                        }
                    }
                    redraw_ = 1;
                }
            }
        }
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (menuItem_.active_ == 3) {
                status::g_MenuStatusWork.bookingFlag_ = BOOKING_NONE;
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuLuidaRoot);
                return;
            }
            if (mode_ == MODE_CHANGE_MENU) {
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x22));
                gTownMenu_MESSAGE.addMessageWAITKEY();
                mode_ = MODE_OPEN_DRAW;
                return;
            }
            if (isOpenSubmenu_ == 1) {
                close();
                switch (menuItem_.active_) {
                    case 0:
                        gMaterielMenuLuidaLeavePlayer.fromRoot_ = 1;
                        gMaterielMenuLuidaLeavePlayer.open();
                        return;
                    case 1:
                        gMaterielMenuLuidaAddPlayer.open();
                        return;
                    case 2:
                        gMaterielMenuLuidaStatus.open();
                        return;
                    case 3:
                        return;
                }
            }
        }
        return;
    }
    if (mode_ == MODE_OPEN) {
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(4));
        gTownMenu_MESSAGE.addMessageWAITKEY();
        mode_ = MODE_OPEN_DRAW;
    }
    if (mode_ == MODE_START) {
        openMessage(1, 2);
        if (status::g_Story.isLuidaVisited() == false) {
            status::g_Story.setLuidaVisited(true);
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(3));
        }
        gTownMenu_MESSAGE.setMessageLastCursor(true);
        mode_ = MODE_OPEN;
    }
}

void MaterielMenuLuidaRoot::selectKuwaeru()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    if (MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) == 8) {
        openMessage(0x14, 0x15);
        mode_ = MODE_CHANGE_MENU;
    } else if (status::PlayerDataAll::getPlayerCountInRuida() == 0) {
        openMessage(0x17, 0);
        mode_ = MODE_CHANGE_MENU;
    } else {
        openMessage(0x16, 0);
        isOpenSubmenu_ = 1;
    }
    if (isOpenSubmenu_ == 0) {
        gTownMenu_MESSAGE.setMessageLastCursor(true);
    }
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
}

void MaterielMenuLuidaRoot::selectList()
{
    if (status::PlayerDataAll::getPlayerCountInRuida() == 0) {
        openMessage(0x1f, 0);
        gTownMenu_MESSAGE.setMessageLastCursor(true);
        mode_ = MODE_CHANGE_MENU;
    } else {
        openMessage(0x1e, 0);
        isOpenSubmenu_ = 1;
    }
}

void MaterielMenuLuidaRoot::selectYameru()
{
    openMessage(0x23, 0);
    menuItem_.active_ = 3;
}

void MaterielMenuLuidaRoot::openMessage(int mes1, int mes2)
{
    int m2 = MaterielMenuMessage::getMessageNo(mes2);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(mes1));
    if (m2 != 0) {
        gTownMenu_MESSAGE.addMessage(m2);
    }
}

}

#include "ov020/materielmenu/tagmode/MaterielMenuTagModeRoot.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamActor.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamDelete.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamWarp.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/MenuStatus.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuTagModeRoot::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    open_ = 0;
    back_ = 0;
    command_ = 0;
    status::g_MenuStatusWork.bookingFlag_ = BOOKING_NONE;
    if (status::g_MenuStatusWork.dreamMakeMode_ != 0) {
        back_ = 1;
        menuItem_.active_ = status::g_MenuStatusWork.dreamMakeMode_ - 1;
    }
    status::g_MenuStatusWork.dreamMakeMode_ = 0;
}

void MaterielMenuTagModeRoot::menuExecute()
{
    rootSelect();
}

void MaterielMenuTagModeRoot::menuDraw()
{
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == true && open_ == 0 && back_ == 0) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        drawTagModeRootMenu();
        menuItem_.drawActive();
    }
}

void MaterielMenuTagModeRoot::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen()) {
        if (gTownMenu_MESSAGE.isMessageWAITPROG()) {
            if (open_ == 1 || back_ == 1) {
                redraw_ = 1;
                open_ = 0;
                back_ = 0;
                return;
            }
            navigator_.setup(1, 5, 5);
            int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
            if (result == 0) {
                return;
            }
            if (result == 2) {
                gTownMenu_MESSAGE.clearMessageWAITPROG();
                selectCommand();
            }
            if (result == 3) {
                gTownMenu_MESSAGE.clearMessageWAITPROG();
                gTownMenu_MESSAGE.close();
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x25));
                command_ = 4;
            }
            redraw_ = 1;
            return;
        }
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            selectYes();
            return;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            selectNo();
            return;
        }
    } else {
        if (open_ == 1 || back_ == 1) {
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x26));
            gTownMenu_MESSAGE.addMessageWAITKEY();
            return;
        }
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0xf));
        gTownMenu_MESSAGE.addMessageWAITKEY();
        open_ = 1;
    }
}

void MaterielMenuTagModeRoot::selectYes()
{
    switch (command_) {
        case 0:
            break;
        case 1:
            status::g_MenuStatusWork.dreamMakeMode_ = 2;
            MaterielMenuPlayerControl::getSingleton()->activeChara_ = 0;
            MaterielMenuPlayerControl::getSingleton()->activeCharaPage_ = 0;
            close();
            gMaterielMenuTagModeDreamActor.open();
            break;
        case 2:
            if (open_ == 0) {
                status::g_MenuStatusWork.dreamMakeMode_ = 3;
                close();
                gMaterielMenuTagModeDreamDelete.open();
            }
            break;
        case 3:
            status::g_MenuStatusWork.dreamPlaceActive_ = 0;
            status::g_MenuStatusWork.dreamPlacePage_ = 0;
            status::g_MenuStatusWork.dreamMakeMode_ = 4;
            close();
            gMaterielMenuTagModeDreamWarp.open();
            break;
        case 4:
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuTagModeRoot);
            break;
        case 5:
            break;
    }
}

void MaterielMenuTagModeRoot::selectNo()
{
    switch (command_) {
        case 0:
            break;
        case 1:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x13));
            gTownMenu_MESSAGE.setYesNo();
            command_ = 5;
            break;
        case 2:
            open_ = 1;
            break;
        case 3:
        case 4:
            break;
        case 5:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x25));
            command_ = 4;
            break;
    }
}

void MaterielMenuTagModeRoot::selectCommand()
{
    gTownMenu_MESSAGE.close();
    command_ = menuItem_.active_;
    switch (command_) {
        case 0:
            if (status::g_DreamStatus.getBlankDreamNo() == -1) {
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x10), MaterielMenuMessage::getMessageNo(0x11));
                open_ = 1;
                return;
            }
            status::g_MenuStatusWork.dreamMakeMode_ = 1;
            status::g_MenuStatusWork.bookingFlag_ = 9;
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuTagModeRoot);
            break;
        case 1:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x12));
            gTownMenu_MESSAGE.setYesNo();
            break;
        case 2:
            gTownMenu_MESSAGE.openMessageForTALK();
            if (status::g_DreamStatus.getDreamCount() == 0) {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x1f));
                open_ = 1;
                return;
            }
            gTownMenu_MESSAGE.addMessageCount(MaterielMenuMessage::getMessageNo(0x1c), 3);
            break;
        case 3:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x24));
            break;
        case 4:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x25));
            break;
    }
}

}

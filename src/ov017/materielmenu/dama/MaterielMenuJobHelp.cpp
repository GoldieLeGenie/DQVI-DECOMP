#include "ov017/materielmenu/dama/MaterielMenuJobHelp.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/GameFlag.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuJobHelp::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    openMessage(1, 2, 0, 0);
    gTownMenu_MESSAGE.setYesNo();
    mode_ = MODE_ASK;
    hasDragon_ = MenuStatusInfo::isExperienceDoragon();
    hasHagure_ = MenuStatusInfo::isExperienceHagure();
    cmn::PartyTalk::getSingleton().resetPreMessage();
    int mes = MaterielMenuMessage::getMessageNo(1);
    cmn::PartyTalk::getSingleton().setPreMessageNo(mes);
    g_GlobalFlag.remove(0x322);
}

void MaterielMenuJobHelp::menuExecute()
{
    jobSelect(&menuItem_, menuItem_.active_, 9);
}

void MaterielMenuJobHelp::menuDraw()
{
    if (!gTownMenu_MESSAGE.isOpen()) {
        drawJobHelpScreen();
        menuItem_.drawActive();
    }
}

void MaterielMenuJobHelp::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            if (mode_ == MODE_ASK) {
                mode_ = MODE_LIST;
                return;
            }
            if (mode_ == MODE_END) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuJobHelp);
            }
        } else if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if ((unsigned char)mode_ <= MODE_LIST) {
                openMessage(7, 0, 0, 0);
                if (mode_ == MODE_ASK) {
                    g_GlobalFlag.set(0x322);
                }
                mode_ = MODE_END;
            }
        }
        return;
    }
    navigator_.setup(1, 9, 0x12);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int active = menuItem_.active_;
        MaterielMenuPlayerControl::getSingleton()->activeItem_ = active;
        int page = navigator_.getPageNo();
        MaterielMenuPlayerControl::getSingleton()->activeItemPage_ = page;
        if (result == 2) {
            int job = navigator_.getIndex(menuItem_.active_) + 1;
            if ((job == 0x11 && hasDragon_ == 0) || (job == 0x12 && hasHagure_ == 0)) {
                openMessage(3, 4, 5, 6);
            } else {
                openMessage(6, 0, 0, 0);
            }
            gTownMenu_MESSAGE.setYesNo();
        } else if (result == 3) {
            openMessage(6, 0, 0, 0);
            gTownMenu_MESSAGE.setYesNo();
        }
        redraw_ = 1;
    }
}

void MaterielMenuJobHelp::openMessage(int index1, int index2, int index3, int index4)
{
    int mes2 = MaterielMenuMessage::getMessageNo(index2);
    int mes3 = MaterielMenuMessage::getMessageNo(index3);
    int mes4 = MaterielMenuMessage::getMessageNo(index4);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(index1));
    if (mes2 != 0) {
        gTownMenu_MESSAGE.addMessage(mes2);
    }
    if (mes3 != 0) {
        gTownMenu_MESSAGE.addMessage(mes3);
    }
    if (mes4 != 0) {
        gTownMenu_MESSAGE.addMessage(mes4);
    }
}

}

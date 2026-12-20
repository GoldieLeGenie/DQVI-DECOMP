#include "ov017/materielmenu/luida/MaterielMenuLuidaLeavePlayer.hpp"
#include "ov017/materielmenu/luida/MaterielMenuLuidaLeaveMessage.hpp"
#include "ov017/materielmenu/luida/MaterielMenuLuidaRoot.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuLuidaLeavePlayer::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(5, 1, MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL));
    mode_ = MODE_SELECT;
}

void MaterielMenuLuidaLeavePlayer::menuExecute()
{
    int active = menuItem_.active_;
    MenuTemplate_materiel::MATERIEL_RUIDA_MEMBER(&menuItem_, active, navigator_.getCountInPage(), -8);
}

void MaterielMenuLuidaLeavePlayer::menuDraw()
{
    if (gTownMenu_MESSAGE.isOpen() != true) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        int page = navigator_.getPageNo();
        int pageMax = navigator_.getPageMaxCount() - 1;
        drawMemberChangeScreen(page, pageMax, 0, 1);
        menuItem_.drawActive();
    }
}

void MaterielMenuLuidaLeavePlayer::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (mode_ == MODE_END) {
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x22));
                gTownMenu_MESSAGE.addMessageWAITKEY();
                close();
                gMaterielMenuLuidaRoot.active_ = 0;
                gMaterielMenuLuidaRoot.open();
            }
        }
        return;
    }
    navigator_.setup(5, 1, MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int active = menuItem_.active_;
        int page = navigator_.getPageNo();
        active = navigator_.getIndex(active);
        MaterielMenuPlayerControl::getSingleton()->activeChara_ = active;
        MaterielMenuPlayerControl::getSingleton()->activeCharaPage_ = page;
        if (result == 3) {
            if (fromRoot_ == 1) {
                mode_ = MODE_END;
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x21));
            } else {
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x22));
                gTownMenu_MESSAGE.addMessageWAITKEY();
                close();
                gMaterielMenuLuidaRoot.active_ = 0;
                gMaterielMenuLuidaRoot.open();
            }
        }
        if (result == 2) {
            close();
            gMaterielMenuLuidaLeaveMessage.open();
        }
        redraw_ = 1;
    }
}

}

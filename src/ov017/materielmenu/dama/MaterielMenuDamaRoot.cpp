#include "ov017/materielmenu/dama/MaterielMenuDamaRoot.hpp"
#include "ov017/materielmenu/dama/MaterielMenuDamaSelectChara.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/StoryStatus.hpp"

#pragma thumb on


namespace menu {

void MaterielMenuDamaRoot::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    MaterielMenuPlayerControl::getSingleton()->initialize();
    mode_ = MODE_START;
    gTownMenu_MESSAGE.openMessageForTALK();
    if (returned_ == 1) {
        gTownMenu_MESSAGE.addMessageNOWAIT(getMessage(0x15));
        gTownMenu_MESSAGE.addMessageWAITKEY();
        mode_ = MODE_OPEN;
        return;
    }
    gTownMenu_MESSAGE.addMessage(getMessage(1), getMessage(2));
    if (status::g_Story.isDamaVisited() == false) {
        status::g_Story.setDamaVisited(1);
        gTownMenu_MESSAGE.addMessage(getMessage(3));
    }
    gTownMenu_MESSAGE.setMessageLastCursor(true);
}

void MaterielMenuDamaRoot::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_COMMAND3(&menuItem_, menuItem_.active_);
}

void MaterielMenuDamaRoot::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == true && mode_ != MODE_OPEN) {
        drawDamaRootScreen();
        menuItem_.drawActive();
    }
}

void MaterielMenuDamaRoot::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() != true) {
        return;
    }
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == true) {
        if (mode_ == MODE_OPEN) {
            redraw_ = 1;
            mode_ = MODE_SELECT;
        }
        navigator_.setup(1, 3, 3);
        int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
        if (result == 0) {
            return;
        }
        if (result == 3) {
            gTownMenu_MESSAGE.clearMessageWAITPROG();
            gTownMenu_MESSAGE.close();
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(getMessage(0x16), getMessage(0x17));
            mode_ = MODE_END;
        }
        if (result == 2) {
            int active = menuItem_.active_;
            MaterielMenuPlayerControl::getSingleton()->activeMagic_ = active;
            MaterielMenuPlayerControl::getSingleton()->activeChara_ = 0;
            gTownMenu_MESSAGE.clearMessageWAITPROG();
            gTownMenu_MESSAGE.close();
            switch (active) {
                case 0:
                case 1:
                    close();
                    gMaterielMenuDamaSelectChara.open();
                    break;
                case 2:
                    gTownMenu_MESSAGE.openMessageForTALK();
                    gTownMenu_MESSAGE.addMessage(getMessage(0x16), getMessage(0x17));
                    mode_ = MODE_END;
                    break;
            }
        }
        redraw_ = 1;
        return;
    }
    int stat = gTownMenu_MESSAGE.stat_;
    if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
        gTownMenu_MESSAGE.close();
        if (mode_ == MODE_START) {
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessageNOWAIT(getMessage(4));
            gTownMenu_MESSAGE.addMessageWAITKEY();
            mode_ = MODE_OPEN;
            return;
        }
        if (mode_ == MODE_END) {
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuDamaRoot);
        }
    }
}

int MaterielMenuDamaRoot::getMessage(int index)
{
    return MaterielMenuMessage::getMessageNo(index);
}

}

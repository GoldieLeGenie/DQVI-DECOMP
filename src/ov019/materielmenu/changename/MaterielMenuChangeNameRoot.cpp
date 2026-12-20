#include "ov019/materielmenu/changename/MaterielMenuChangeNameRoot.hpp"
#include "ov019/materielmenu/changename/MaterielMenuChangeNameEdit.hpp"
#include "ov019/materielmenu/changename/MaterielMenuChangeNameSelectChara.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on


namespace menu {

void MaterielMenuChangeNameRoot::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = MaterielMenuPlayerControl::getSingleton()->activeMagic_;
    navigator_.setupBase();
    if (status::g_MenuStatusWork.returnMenuType_ == 1) {
        close();
        gMaterielMenuChangeNameEdit.open();
        return;
    }
    gTownMenu_MESSAGE.openMessageForTALK();
    if (returned_ == 0) {
        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(1));
        if (status::g_Story.isChangeNameVisited() == false) {
            status::g_Story.setChangeNameVisited(true);
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(2));
        }
        gTownMenu_MESSAGE.setMessageLastCursor(true);
        mode_ = MODE_START;
        return;
    }
    gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x25));
    gTownMenu_MESSAGE.addMessageWAITKEY();
    mode_ = MODE_OPEN;
}

void MaterielMenuChangeNameRoot::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_COMMAND3(&menuItem_, menuItem_.active_);
}

void MaterielMenuChangeNameRoot::menuDraw()
{
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == true && mode_ != MODE_OPEN) {
        drawCommandListWindow(2);
        menuItem_.drawActive();
    }
}

void MaterielMenuChangeNameRoot::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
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
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x26));
            mode_ = MODE_END;
        }
        if (result == 2) {
            int active = menuItem_.active_;
            MaterielMenuPlayerControl::getSingleton()->activeChara_ = 0;
            MaterielMenuPlayerControl::getSingleton()->activeMagic_ = active;
            gTownMenu_MESSAGE.clearMessageWAITPROG();
            gTownMenu_MESSAGE.close();
            switch (active) {
                case 0:
                case 1:
                    close();
                    gMaterielMenuChangeNameSelectChara.open();
                    break;
                case 2:
                    gTownMenu_MESSAGE.openMessageForTALK();
                    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x26));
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
            gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(3));
            gTownMenu_MESSAGE.addMessageWAITKEY();
            mode_ = MODE_OPEN;
            return;
        }
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuChangeNameRoot);
    }
}

}

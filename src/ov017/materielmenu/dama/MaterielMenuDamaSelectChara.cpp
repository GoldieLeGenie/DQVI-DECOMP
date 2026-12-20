#include "ov017/materielmenu/dama/MaterielMenuDamaSelectChara.hpp"
#include "ov017/materielmenu/dama/MaterielMenuDamaChangeJob.hpp"
#include "ov017/materielmenu/dama/MaterielMenuDamaRetireJob.hpp"
#include "ov017/materielmenu/dama/MaterielMenuDamaRoot.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on


namespace menu {

void MaterielMenuDamaSelectChara::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    charaCount_ = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    navigator_.setup(5, 1, charaCount_);
}

void MaterielMenuDamaSelectChara::menuExecute()
{
    int active = menuItem_.active_;
    MenuTemplate_materiel::MATERIEL_RUIDA_MEMBER(&menuItem_, active, navigator_.getCountInPage(), 0);
}

void MaterielMenuDamaSelectChara::menuDraw()
{
    if (!gTownMenu_MESSAGE.isOpen()) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        drawDamaSelectCharaScreen();
        menuItem_.drawActive();
    }
}

void MaterielMenuDamaSelectChara::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            if (closeWindow_ == 1) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuDamaSelectChara);
            } else {
                close();
                gMaterielMenuDamaRoot.returned_ = 1;
                gMaterielMenuDamaRoot.open();
            }
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x17));
            closeWindow_ = 1;
        }
        return;
    }
    navigator_.setup(5, 1, charaCount_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int chara = navigator_.getIndex(menuItem_.active_);
        MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
        control->activeChara_ = chara;
        control->activeCharaPage_ = navigator_.getPageNo();
        if (result == 3) {
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x14));
            gTownMenu_MESSAGE.setMessageLastCursor(true);
        }
        if (result == 2) {
            if (MenuStatusInfo::isPlayerCondition(chara, MenuStatusInfo::CONDITION_DEATH) == true) {
                TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(chara));
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x18), MaterielMenuMessage::getMessageNo(0x19));
                gTownMenu_MESSAGE.setMessageLastCursor(true);
                closeWindow_ = 0;
            } else {
                close();
                if (control->activeMagic_ == 0) {
                    gMaterielMenuDamaChangeJob.open();
                } else {
                    gMaterielMenuDamaRetireJob.open();
                }
            }
        }
        redraw_ = 1;
    }
}

}

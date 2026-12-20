#include "ov018/materielmenu/changegift/MaterielMenuChangeGiftSelectChara.hpp"
#include "ov018/materielmenu/changegift/MaterielMenuChangeGiftEquipCheck.hpp"
#include "ov018/materielmenu/changegift/MaterielMenuChangeGiftRoot.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuChangeGiftSelectChara::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    charaCount_ = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) + 1;
    navigator_.setupBase();
}

void MaterielMenuChangeGiftSelectChara::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_ICON32_5x2(&menuItem_, menuItem_.active_, charaCount_);
}

void MaterielMenuChangeGiftSelectChara::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    drawShopWhoseScreen(1);
    menuItem_.drawActive();
}

void MaterielMenuChangeGiftSelectChara::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
        }
        return;
    }
    navigator_.setup(5, 2, charaCount_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
        control->activeChara_ = (signed char)menuItem_.active_;
        int active = menuItem_.active_;
        control->activeFukuro_ = active == MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) ? 1 : 0;
        if (result == 3) {
            cancelChange();
        }
        if (result == 2) {
            close();
            gMaterielMenuChangeGiftEquipCheck.open();
        }
        redraw_ = 1;
    }
}

void MaterielMenuChangeGiftSelectChara::cancelChange()
{
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x13));
    gTownMenu_MESSAGE.setYesNo();
    close();
    gMaterielMenuChangeGiftRoot.open();
    gMaterielMenuChangeGiftRoot.mode_ = MaterielMenuChangeGiftRoot::CHANGEGIFT_BACK;
}

}

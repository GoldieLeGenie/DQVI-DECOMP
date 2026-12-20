#include "ov018/materielmenu/blacksmith/MaterielMenuBlackSmithSelectChara.hpp"
#include "ov018/materielmenu/blacksmith/MaterielMenuBlackSmithSelectItem.hpp"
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

void MaterielMenuBlackSmithSelectChara::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    menuItem_.active_ = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    selectItem_ = 0;
    closeWindow_ = 0;
    charaCount_ = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL) + 1;
}

void MaterielMenuBlackSmithSelectChara::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_ICON32_5x2(&menuItem_, menuItem_.active_, charaCount_);
}

void MaterielMenuBlackSmithSelectChara::menuDraw()
{
    if (gTownMenu_MESSAGE.isOpen() != true) {
        drawShopWhoSellScreen();
        menuItem_.drawActive();
    }
}

void MaterielMenuBlackSmithSelectChara::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (closeWindow_ == 1) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuBlackSmithSelectChara);
                return;
            }
            if (selectItem_ == 1) {
                close();
                gMaterielMenuBlackSmithSelectItem.open();
            }
        }
        return;
    }
    navigator_.setup(5, 2, charaCount_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int chara = menuItem_.active_;
        MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
        control->activeChara_ = chara;
        int active = menuItem_.active_;
        if (active == MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL)) {
            control->activeFukuro_ = 1;
        } else {
            control->activeFukuro_ = 0;
        }
        if (result == 2) {
            int mes[2] = {0, 0};
            for (int i = 0; i < 2; i++) {
                mes[i] = 0;
            }
            if (control->activeFukuro_ == 1) {
                if (MenuStatusInfo::getFukuroItemCount() == 0) {
                    mes[0] = 6;
                    mes[1] = 3;
                } else {
                    mes[0] = 4;
                    selectItem_ = 1;
                }
            } else if (MenuStatusInfo::getPlayerItemCount(chara) == 0) {
                mes[0] = 5;
                mes[1] = 3;
                TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(chara));
            } else {
                mes[0] = 4;
                selectItem_ = 1;
            }
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(mes[0]));
            if (mes[1] != 0) {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(mes[1]));
            }
        } else if (result == 3) {
            int mes1 = MaterielMenuMessage::getMessageNo(0x17);
            int mes2 = MaterielMenuMessage::getMessageNo(0x18);
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(mes1, mes2);
            closeWindow_ = 1;
        }
        redraw_ = 1;
    }
}

}

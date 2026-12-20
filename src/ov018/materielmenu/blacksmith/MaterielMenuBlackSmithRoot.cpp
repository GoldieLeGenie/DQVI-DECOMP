#include "ov018/materielmenu/blacksmith/MaterielMenuBlackSmithRoot.hpp"
#include "ov018/materielmenu/blacksmith/MaterielMenuBlackSmithSelectChara.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuBlackSmithRoot::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    gTownMenu_MESSAGE.openMessageForTALK();
    int mes1 = MaterielMenuMessage::getMessageNo(1);
    int mes2 = MaterielMenuMessage::getMessageNo(2);
    gTownMenu_MESSAGE.addMessage(mes1, mes2);
    gTownMenu_MESSAGE.setYesNo();
    mode_ = 0;
}

void MaterielMenuBlackSmithRoot::menuDraw()
{
    drawMoneyAndPartyWindows();
}

void MaterielMenuBlackSmithRoot::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            switch (mode_) {
                case 0:
                    gTownMenu_MESSAGE.openMessageForTALK();
                    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(3));
                    mode_ = 1;
                    break;
                case 1:
                    close();
                    gMaterielMenuBlackSmithSelectChara.open();
                    break;
                case 3:
                    MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuBlackSmithRoot);
                    break;
            }
        } else if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x18));
            mode_ = 3;
        }
    }
}

}

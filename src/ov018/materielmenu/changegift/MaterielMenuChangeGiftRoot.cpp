#include "ov018/materielmenu/changegift/MaterielMenuChangeGiftRoot.hpp"
#include "ov018/materielmenu/changegift/MaterielMenuChangeGiftSelectItem.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on


namespace menu {

inline void MaterielMenuChangeGiftRoot::menuExecute()
{
}

void MaterielMenuChangeGiftRoot::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    MaterielMenuPlayerControl::getSingleton()->initialize();
    mode_ = CHANGEGIFT_FIRST;
}

void MaterielMenuChangeGiftRoot::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    drawChangeGiftScreen();
}

void MaterielMenuChangeGiftRoot::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            selectYes();
            return;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (mode_ == CHANGEGIFT_CHANGE || mode_ == CHANGEGIFT_BACK) {
                openMessage(0x14, 0, 0);
                mode_ = CHANGEGIFT_END;
            }
        }
        return;
    }
    if (mode_ == CHANGEGIFT_FIRST) {
        if (MenuStatusInfo::getCoin() == 0) {
            openMessage(1, 0x15, 0x16);
            mode_ = CHANGEGIFT_END;
        } else {
            TextAPI::setMACRO0(0x2a, 0xf0000000, MenuStatusInfo::getCoin());
            openMessage(1, 2, 0);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = CHANGEGIFT_CHANGE;
        }
        resetCaptureOffset();
    }
}

void MaterielMenuChangeGiftRoot::selectYes()
{
    gTownMenu_MESSAGE.close();
    switch (mode_) {
        case CHANGEGIFT_FIRST:
            break;
        case CHANGEGIFT_CHECK:
            if (MenuStatusInfo::getCoin() == 0) {
                openMessage(0x15, 0x16, 0);
                mode_ = CHANGEGIFT_END;
                return;
            }
            TextAPI::setMACRO0(0x2a, 0xf0000000, MenuStatusInfo::getCoin());
            openMessage(2, 0, 0);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = CHANGEGIFT_CHANGE;
            break;
        case CHANGEGIFT_CHANGE:
        case CHANGEGIFT_BACK:
            openMessage(3, 0, 0);
            mode_ = CHANGEGIFT_SELECT;
            break;
        case CHANGEGIFT_SELECT:
            close();
            gMaterielMenuChangeGiftSelectItem.open();
            break;
        case CHANGEGIFT_END:
            resetCaptureOffset();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuChangeGiftRoot);
            break;
    }
}

void MaterielMenuChangeGiftRoot::openMessage(int index1, int index2, int index3)
{
    int mes2 = MaterielMenuMessage::getMessageNo(index2);
    int mes3 = MaterielMenuMessage::getMessageNo(index3);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(index1));
    if (mes2 != 0) {
        gTownMenu_MESSAGE.addMessage(mes2);
    }
    if (mes3 != 0) {
        gTownMenu_MESSAGE.addMessage(mes3);
    }
}

}

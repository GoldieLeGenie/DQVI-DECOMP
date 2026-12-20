#include "ov020/materielmenu/contest/MaterielMenuContestChara.hpp"
#include "ov020/materielmenu/contest/MaterielMenuContestRoot.hpp"
#include "ov001/town/TownContestManager.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov013/materielmenu/MaterielMenu_ARENA_ENTRY.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuContestChara::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    mode_ = 0;
    charaCount_ = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    navigator_.setupBase();
}

void MaterielMenuContestChara::menuExecute()
{
    MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
    MenuTemplate_materiel::MATERIEL_RUIDA_MEMBER(&menuItem_, menuItem_.active_, charaCount_, 0);
}

void MaterielMenuContestChara::menuDraw()
{
    if (gTownMenu_MESSAGE.isOpen() == false) {
        MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
        drawArenaParty();
        menuItem_.drawActive();
    }
}

void MaterielMenuContestChara::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::SHIFT_MEMBER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            selectYes();
        } else if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            selectNo();
        }
    } else {
    navigator_.setup(5, 1, charaCount_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    int index = navigator_.getIndex(menuItem_.active_);
    MaterielMenuPlayerControl::getSingleton()->activeChara_ = index;
    if (result == 3) {
        showMessage(0x19, 0x1a, 0);
        gTownMenu_MESSAGE.setYesNo();
        mode_ = 1;
    }
    if (result == 2) {
        int playerIndex = MenuStatusInfo::getPlayerIndex(index);
        if (MenuStatusInfo::isPlayerCondition(index, MenuStatusInfo::CONDITION_DEATH) == 1) {
            TextAPI::setMACRO0(0x12, 0x50000000, playerIndex);
            showMessage(4, 8, 0);
        } else {
            int sex = MenuStatusInfo::getHaveStatusInfo(index).haveStatus_.getSex();
            int limitation = twn::TownContestManager::getSingleton().getContestLimitation(true);
            int ng = 0;
            switch (limitation) {
                case 0:
                    break;
                case 1:
                    if (sex != 0) {
                        ng = 1;
                    }
                    if (MenuStatusInfo::isPlayerType(index, (MenuStatusInfo::PLAYER_TYPE)5)) {
                        ng = 1;
                    }
                    break;
                case 2:
                    if (sex != 1) {
                        ng = 1;
                    }
                    if (MenuStatusInfo::isPlayerType(index, (MenuStatusInfo::PLAYER_TYPE)5)) {
                        ng = 1;
                    }
                    break;
                case 3:
                    if (MenuStatusInfo::isPlayerType(index, (MenuStatusInfo::PLAYER_TYPE)5) == false) {
                        ng = 1;
                    }
                    break;
            }
            if (ng == 1) {
                TextAPI::setMACRO0(0xe3, 0x90000000, 0x12c + limitation);
                showMessage(5, 8, 0);
            } else {
                TextAPI::setMACRO0(0x12, 0x50000000, playerIndex);
                showMessage(6, 7, 0);
                status::g_MenuStatusWork.contestAndOogoeShop_[0] = 1;
                twn::TownContestManager::getSingleton().setContestPlayer(playerIndex);
                MenuStatusInfo::reorder(index, -1, -1, -1);
                mode_ = 4;
            }
        }
    }
    redraw_ = 1;
    }
}

void MaterielMenuContestChara::selectYes()
{
    switch (mode_) {
        case 0:
            break;
        case 1:
            showMessage(0x1b, 0, 0);
            status::g_MenuStatusWork.contestAndOogoeShop_[0] = 0;
            mode_ = 4;
            break;
        case 2:
            showMessage(0x1e, 0x1f, 0x20);
            status::g_MenuStatusWork.contestAndOogoeShop_[0] = 2;
            mode_ = 4;
            break;
        case 3:
            close();
            gMaterielMenuContestRoot.returned_ = 1;
            gMaterielMenuContestRoot.open();
            break;
        case 4:
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuContestChara);
            break;
    }
}

void MaterielMenuContestChara::selectNo()
{
    switch (mode_) {
        case 0:
            break;
        case 1:
            showMessage(0x1c, 0, 0);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = 2;
            break;
        case 2:
            showMessage(0x1d, 0, 0);
            mode_ = 3;
            break;
        case 3:
        case 4:
            break;
    }
}

void MaterielMenuContestChara::showMessage(int message1, int message2, int message3)
{
    int no1 = MaterielMenuMessage::getMessageNo(message1);
    int no2 = MaterielMenuMessage::getMessageNo(message2);
    int no3 = MaterielMenuMessage::getMessageNo(message3);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(no1);
    if (no2 != 0) {
        gTownMenu_MESSAGE.addMessage(no2);
    }
    if (no3 != 0) {
        gTownMenu_MESSAGE.addMessage(no3);
    }
}

}

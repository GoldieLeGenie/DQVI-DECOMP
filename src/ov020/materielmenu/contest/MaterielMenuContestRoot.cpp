#include "ov020/materielmenu/contest/MaterielMenuContestRoot.hpp"
#include "ov020/materielmenu/contest/MaterielMenuContestChara.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "main/leveldata/DresserRankList.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

inline dq6::level::DresserRankList* dq6::level::DresserRankList::getRecord(int index)
{
    return (DresserRankList*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

namespace menu {

void MaterielMenuContestRoot::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    MaterielMenuPlayerControl::getSingleton()->initialize();
    mode_ = 0;
    if (returned_ == 0) {
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessage(getMessageNo(1));
        if (g_AreaFlag.check(0x209) == false) {
            gTownMenu_MESSAGE.addMessage(getMessageNo(2));
        }
        gTownMenu_MESSAGE.setMessageLastCursor(true);
    }
    returned_ = 0;
}

void MaterielMenuContestRoot::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_CHURCH_ROOT(&menuItem_, 5, menuItem_.active_);
}

void MaterielMenuContestRoot::menuDraw()
{
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == true && mode_ != 1) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        drawContestRootMenu();
        menuItem_.drawActive();
    }
}

void MaterielMenuContestRoot::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        if (gTownMenu_MESSAGE.isMessageWAITPROG() == true) {
            if (mode_ == 1) {
                redraw_ = 1;
                mode_ = 2;
            }
            navigator_.setup(1, 5, 5);
            int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
            if (result == 0) {
                return;
            }
            if (result == 3) {
                gTownMenu_MESSAGE.clearMessageWAITPROG();
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessage(getMessageNo(0x19), getMessageNo(0x1a));
                gTownMenu_MESSAGE.setYesNo();
                mode_ = 3;
            }
            if (result == 2) {
                gTownMenu_MESSAGE.clearMessageWAITPROG();
                switch (menuItem_.active_) {
                    case 0:
                        gTownMenu_MESSAGE.close();
                        close();
                        gMaterielMenuContestChara.open();
                        break;
                    case 1:
                        gTownMenu_MESSAGE.openMessageForTALK();
                        for (int i = 0; i < 5; i++) {
                            gTownMenu_MESSAGE.addMessage(getMessageNo(i + 9));
                        }
                        mode_ = 0;
                        break;
                    case 2:
                        gTownMenu_MESSAGE.openMessageForTALK();
                        for (int i = 0; i < 6; i++) {
                            gTownMenu_MESSAGE.addMessage(getMessageNo(i + 0xe));
                        }
                        mode_ = 0;
                        break;
                    case 3:
                        dq6::level::DresserRankList::setup();
                        TextAPI::setMACRO1(10, 0x40000000, dq6::level::DresserRankList::getRecord(1)->item);
                        TextAPI::setMACRO2(10, 0x40000000, dq6::level::DresserRankList::getRecord(2)->item);
                        TextAPI::setMACRO3(10, 0x40000000, dq6::level::DresserRankList::getRecord(3)->item);
                        TextAPI::setMACRO4(10, 0x40000000, dq6::level::DresserRankList::getRecord(4)->item);
                        TextAPI::setMACRO5(10, 0x40000000, dq6::level::DresserRankList::getRecord(5)->item);
                        TextAPI::setMACRO6(10, 0x40000000, dq6::level::DresserRankList::getRecord(6)->item);
                        TextAPI::setMACRO7(10, 0x40000000, dq6::level::DresserRankList::getRecord(7)->item);
                        dq6::level::DresserRankList::cleanup();
                        gTownMenu_MESSAGE.openMessageForTALK();
                        for (int i = 0; i < 5; i++) {
                            gTownMenu_MESSAGE.addMessage(getMessageNo(i + 0x14));
                        }
                        mode_ = 0;
                        break;
                    case 4:
                        gTownMenu_MESSAGE.openMessageForTALK();
                        gTownMenu_MESSAGE.addMessage(getMessageNo(0x19), getMessageNo(0x1a));
                        gTownMenu_MESSAGE.setYesNo();
                        mode_ = 3;
                        break;
                }
            }
            redraw_ = 1;
            return;
        }
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            if (mode_ == 3) {
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessage(getMessageNo(0x1b));
                status::g_MenuStatusWork.contestAndOogoeShop_[0] = 0;
                mode_ = 5;
                return;
            }
            if (mode_ == 4) {
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessage(getMessageNo(0x1e), getMessageNo(0x1f), getMessageNo(0x20));
                status::g_MenuStatusWork.contestAndOogoeShop_[0] = 2;
                mode_ = 5;
                return;
            }
            if (mode_ == 5) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuContestRoot);
            }
        } else if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (mode_ == 3) {
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessage(getMessageNo(0x1c));
                gTownMenu_MESSAGE.setYesNo();
                mode_ = 4;
                return;
            }
            if (mode_ == 4) {
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessage(getMessageNo(0x1d));
                mode_ = 0;
            }
        }
    } else if (mode_ == 0) {
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessageNOWAIT(getMessageNo(3));
        gTownMenu_MESSAGE.addMessageWAITKEY();
        mode_ = 1;
        redraw_ = 1;
    }
}

int MaterielMenuContestRoot::getMessageNo(int index)
{
    return MaterielMenuMessage::getMessageNo(index);
}

}

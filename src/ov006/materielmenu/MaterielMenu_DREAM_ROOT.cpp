#pragma ipa file
#include "ov006/materielmenu/MaterielMenu_DREAM_ROOT.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov006/materielmenu/MaterielMenu_DREAM_LIST.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/MenuStatusWork.hpp"

void drawDreamRootCommands();

#pragma thumb on

void MaterielMenu_DREAM_ROOT::menuSetup()
{
    menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    first_ = 1;
}

void MaterielMenu_DREAM_ROOT::menuExecute()
{
    setMenuItem();
}

void MaterielMenu_DREAM_ROOT::menuDraw()
{
    if (gTownMenu_MESSAGE.isMessageWAITPROG() && first_ == 0) {
        menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
        drawDreamRootCommands();
        menuItem_.drawActive();
    }
}

void MaterielMenu_DREAM_ROOT::menuUpdate()
{
    menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen()) {
        if (gTownMenu_MESSAGE.isMessageWAITPROG()) {
            if (first_ == 1) {
                redraw_ = 1;
                first_ = 0;
                return;
            }
            navigator_.setup(1, 3, 3);
            int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
            if (result == 0) {
                return;
            }
            if (result == 2) {
                switch (menuItem_.active_) {
                case 0:
                    gTownMenu_MESSAGE.clearMessageWAITPROG();
                    gTownMenu_MESSAGE.close();
                    if (status::g_DreamStatus.getDreamCount() == 0) {
                        gTownMenu_MESSAGE.openMessageForTALK();
                        gTownMenu_MESSAGE.addMessage(menu::MaterielMenuMessage::getMessageNo(0x30));
                    } else {
                        status::g_MenuStatusWork.eventMenuFlags_[0] = 0;
                        close();
                        gMaterielMenu_DREAM_LIST.open();
                    }
                    break;
                case 1: {
                    gTownMenu_MESSAGE.clearMessageWAITPROG();
                    gTownMenu_MESSAGE.close();
                    status::g_MenuStatusWork.eventMenuFlags_[0] = 1;
                    dss::Fix32Vector3 pos(0, 0, 0);
                    cmn::g_BasicMapLink.setDirectLinkTownPosition(0x64a, pos, 0);
                    status::g_MenuStatusWork.dreamWarp_ = 2;
                    cmn::g_cmnSoundManager.setFadeOut(0x1e);
                    close();
                    break;
                }
                case 2: {
                    gTownMenu_MESSAGE.clearMessageWAITPROG();
                    gTownMenu_MESSAGE.close();
                    dss::Fix32Vector3 pos(0, 0, 0);
                    cmn::g_BasicMapLink.setDirectLinkTownPosition(0x4b5, pos, -0x8000);
                    break;
                }
                }
            }
            if (result == 3) {
                gTownMenu_MESSAGE.close();
                dss::Fix32Vector3 pos(0, 0, 0);
                cmn::g_BasicMapLink.setDirectLinkTownPosition(0x4b5, pos, -0x8000);
            }
            redraw_ = 1;
        } else if (gTownMenu_MESSAGE.stat_ == MENUBASE_STAT_OK || gTownMenu_MESSAGE.stat_ == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            first_ = 1;
        }
    } else if (first_ == 1) {
        gTownMenu_MESSAGE.openMessageForMENU();
        gTownMenu_MESSAGE.addMessageNOWAIT(menu::MaterielMenuMessage::getMessageNo(0x27));
        gTownMenu_MESSAGE.addMessageWAITKEY();
    }
}

void MaterielMenu_DREAM_ROOT::setMenuItem()
{
    static MENUITEM_DATA s_menu[4] = {
        {1, 2, 0x10, 0x14, 0x80, 0x10},
        {1, 2, 0x10, 0x26, 0x80, 0x10},
        {1, 2, 0x10, 0x38, 0x80, 0x10},
        {-1, -1, 0, 0, 0, 0},
    };
    menuItem_.setMenuItem(s_menu, 1, 3, 3);
}

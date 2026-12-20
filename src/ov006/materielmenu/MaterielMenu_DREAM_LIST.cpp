#pragma ipa file
#include "ov006/materielmenu/MaterielMenu_DREAM_LIST.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov006/materielmenu/MaterielMenu_DREAM_ROOT.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"


#pragma thumb on

void MaterielMenu_DREAM_LIST::menuSetup()
{
    menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
    count_ = status::g_DreamStatus.getDreamCount();
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(6, 2, count_);
    menu::MaterielMenuPlayerControl::getSingleton()->activeChara_ = 0;
    first_ = 1;
}

void MaterielMenu_DREAM_LIST::menuExecute()
{
    setMenuItem();
}

void MaterielMenu_DREAM_LIST::menuDraw()
{
    menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == true && first_ == 0) {
        drawReceivedDreamList(navigator_.getPageNo(), navigator_.getPageMaxCount());
        menuItem_.drawActive();
    }
}

void MaterielMenu_DREAM_LIST::menuUpdate()
{
    menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen()) {
        if (gTownMenu_MESSAGE.isMessageWAITPROG()) {
            if (first_ == 1) {
                redraw_ = 1;
                first_ = 0;
                return;
            }
            navigator_.setup(6, 2, count_);
            int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
            if (result == 0) {
                return;
            }
            int index = navigator_.getIndex(menuItem_.active_);
            menu::MaterielMenuPlayerControl::getSingleton()->activeChara_ = index;
            if (result == 2) {
                int dream = navigator_.getIndex(menuItem_.active_);
                gTownMenu_MESSAGE.close();
                status::g_MenuStatusWork.dreamIndex_ = dream;
                dss::Fix32Vector3 pos(0, 0, 0);
                cmn::g_BasicMapLink.setDirectLinkTownPosition(0x64a, pos, 0);
                status::g_MenuStatusWork.dreamWarp_ = 2;
                cmn::g_cmnSoundManager.setFadeOut(0x1e);
            }
            if (result == 3) {
                gTownMenu_MESSAGE.close();
                close();
                gMaterielMenu_DREAM_ROOT.open();
                gMaterielMenu_DREAM_ROOT.menuItem_.active_ = 0;
            }
            redraw_ = 1;
        }
    } else if (first_ == 1) {
        gTownMenu_MESSAGE.openMessageForMENU();
        gTownMenu_MESSAGE.addMessageNOWAIT(menu::MaterielMenuMessage::getMessageNo(0x28));
        gTownMenu_MESSAGE.addMessageWAITKEY();
    }
}

void MaterielMenu_DREAM_LIST::setMenuItem()
{
    static MENUITEM_DATA s_menu[13] = {
        {1, 2, 12, 48, 32, 24},
        {1, 2, 52, 48, 32, 24},
        {1, 2, 92, 48, 32, 24},
        {1, 2, 132, 48, 32, 24},
        {1, 2, 172, 48, 32, 24},
        {1, 2, 212, 48, 32, 24},
        {1, 2, 12, 88, 32, 24},
        {1, 2, 52, 88, 32, 24},
        {1, 2, 92, 88, 32, 24},
        {1, 2, 132, 88, 32, 24},
        {1, 2, 172, 88, 32, 24},
        {1, 2, 212, 88, 32, 24},
        {-1, -1, 0, 0, 0, 0},
    };
    menuItem_.setMenuItem(s_menu, 6, 2, navigator_.getCountInPage());
}

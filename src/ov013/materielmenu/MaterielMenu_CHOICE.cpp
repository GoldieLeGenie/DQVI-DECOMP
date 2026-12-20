#include "ov013/materielmenu/MaterielMenu_CHOICE.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"

using menu::MenuStatusInfo;
using menu::MenuTemplate_materiel;

#pragma thumb on

void MaterielMenu_CHOICE::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    cursor_.setupBase();
    waitMessage_ = 0;
    started_ = 0;
    count_ = status::g_MenuStatusWork.choiceCount_;
    type_ = status::g_MenuStatusWork.choiceType_;
    int message = status::g_MenuStatusWork.choiceMessage_;
    if (message != 0) {
        cmn::g_talkSound.setOrderMessage(status::g_MenuStatusWork.ownerVoice_);
        cmn::g_talkSound.setMessageSound(1, -1);
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessageNOWAIT(message);
        gTownMenu_MESSAGE.addMessageWAITKEY();
        waitMessage_ = 1;
    }
}

void MaterielMenu_CHOICE::menuExecute()
{
    switch (type_) {
    case 1:
        MenuTemplate_materiel::MATERIEL_SCRIPT_CHOICE_TYPE1(&menuItem_, menuItem_.active_);
        break;
    case 2:
    case 3:
    case 4:
        MenuTemplate_materiel::MATERIEL_SCRIPT_CHOICE_TYPE2(&menuItem_, menuItem_.active_);
        break;
    case 5:
        MenuTemplate_materiel::MATERIEL_SCRIPT_CHOICE_TYPE5(&menuItem_, menuItem_.active_);
        break;
    case 6:
        MenuTemplate_materiel::MATERIEL_SCRIPT_CHOICE_TYPE6(&menuItem_, menuItem_.active_);
        break;
    case 7:
        MenuTemplate_materiel::MATERIEL_SCRIPT_CHOICE_TYPE7(&menuItem_, menuItem_.active_);
        break;
    case 8:
        MenuTemplate_materiel::MATERIEL_SCRIPT_CHOICE_TYPE8(&menuItem_, menuItem_.active_);
        break;
    }
}

void MaterielMenu_CHOICE::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if ((gTownMenu_MESSAGE.isMessageWAITPROG() == true || waitMessage_ == 0) && started_ == 1) {
        drawScriptChoice();
        menuItem_.drawActive();
    }
}

void MaterielMenu_CHOICE::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == true || waitMessage_ == 0) {
        if (started_ == 0) {
            started_ = 1;
            redraw_ = 1;
        }
        cursor_.setup(1, 4, count_);
        int result = MenuUpdate_Assist::menuSelect(menuItem_, cursor_);
        if (result) {
            if (result == 2) {
                if (gTownMenu_MESSAGE.isOpen() == true) {
                    gTownMenu_MESSAGE.close();
                }
                int count = status::g_MenuStatusWork.choiceCount_;
                for (int i = 0; i < count; i++) {
                    g_GlobalFlag.remove(status::g_MenuStatusWork.choiceFlag_[i]);
                }
                g_GlobalFlag.set(status::g_MenuStatusWork.choiceFlag_[menuItem_.active_]);
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_CHOICE);
            }
            redraw_ = 1;
        }
    }
}

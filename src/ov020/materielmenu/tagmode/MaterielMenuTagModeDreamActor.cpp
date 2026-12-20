#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamActor.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeRoot.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeList.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on


namespace menu {

void MaterielMenuTagModeDreamActor::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    navigator_.setupBase();
    navigator_.setup(6, 2, 0x3c);
    navigator_.setPageNo(MaterielMenuPlayerControl::getSingleton()->activeCharaPage_);
    mode_ = 0;
    open_ = 1;
    status::g_DreamStatus.saveDream();
    status::g_DreamStatus.playerDream_.initialize();
}

void MaterielMenuTagModeDreamActor::menuExecute()
{
    int active = menuItem_.active_;
    actorSelect(&menuItem_, active, navigator_.getCountInPage());
}

void MaterielMenuTagModeDreamActor::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isMessageWAITPROG() && open_ == 0) {
        drawDreamActorList(navigator_.getPageNo());
        menuItem_.drawActive();
    }
}

void MaterielMenuTagModeDreamActor::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen()) {
        if (gTownMenu_MESSAGE.isMessageWAITPROG()) {
            if (open_ == 1) {
                redraw_ = 1;
                open_ = 0;
                return;
            }
            navigator_.setup(6, 2, 0x3c);
            int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
            if (result == 0) {
                return;
            }
            int index = navigator_.getIndex(menuItem_.active_);
            int active = menuItem_.active_;
            MaterielMenuPlayerControl::getSingleton()->activeChara_ = active;
            int page = navigator_.getPageNo();
            MaterielMenuPlayerControl::getSingleton()->activeCharaPage_ = page;
            if (result == 2 && status::g_DreamStatus.characterFlag_[index] == 1) {
                status::g_DreamStatus.playerDream_.actor_ = index + 1;
                gTownMenu_MESSAGE.clearMessageWAITPROG();
                gTownMenu_MESSAGE.close();
                close();
                gMaterielMenuTagModeList.open();
            }
            if (result == 3) {
                gTownMenu_MESSAGE.clearMessageWAITPROG();
                if (status::g_MenuStatusWork.dreamMakeMode_ == 2) {
                    gTownMenu_MESSAGE.openMessageForTALK();
                    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x13));
                    gTownMenu_MESSAGE.setYesNo();
                    mode_ = 2;
                } else {
                    gTownMenu_MESSAGE.openMessageForTALK();
                    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(6));
                    gTownMenu_MESSAGE.setYesNo();
                    mode_ = 3;
                }
            }
            redraw_ = 1;
            return;
        }
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            selectYes();
            return;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            selectNo();
            return;
        }
    } else if (open_ == 1) {
        gTownMenu_MESSAGE.openMessageForTALK();
        if (status::g_MenuStatusWork.dreamMakeMode_ == 2) {
            gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x12) + 1);
        } else {
            gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(5));
        }
        gTownMenu_MESSAGE.addMessageWAITKEY();
    }
}

void MaterielMenuTagModeDreamActor::selectYes()
{
    gTownMenu_MESSAGE.close();
    switch (mode_) {
        case 0:
        case 1:
            break;
        case 2:
            close();
            gMaterielMenuTagModeRoot.open();
            status::g_DreamStatus.recoveryDream();
            status::g_DreamStatus.resetSaveDream();
            break;
        case 3:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessageCount(MaterielMenuMessage::getMessageNo(2), 10);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = 4;
            break;
        case 4:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(3));
            mode_ = 5;
            break;
        case 5:
            status::g_MenuStatusWork.dreamMakeMode_ = 0;
            status::g_DreamStatus.recoveryDream();
            status::g_DreamStatus.resetSaveDream();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuTagModeDreamActor);
            break;
    }
}

void MaterielMenuTagModeDreamActor::selectNo()
{
    gTownMenu_MESSAGE.close();
    switch (mode_) {
        case 0:
        case 1:
            break;
        case 2:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x14));
            mode_ = 5;
            break;
        case 3:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(4));
            mode_ = 5;
            break;
        case 4:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(1));
            gTownMenu_MESSAGE.setYesNo();
            mode_ = 3;
            break;
        case 5:
            break;
    }
}

}

#include "ov020/materielmenu/tagmode/MaterielMenuTagModeList.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeRoot.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamActor.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamMessage.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on


namespace menu {

void MaterielMenuTagModeList::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(2, 4, 0x40);
    type_ = TYPE_WORD1;
    mode_ = 0;
}

void MaterielMenuTagModeList::menuExecute()
{
    int active = menuItem_.active_;
    listSelect(&menuItem_, active, navigator_.getCountInPage());
}

void MaterielMenuTagModeList::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    int kind = 1;
    if (type_ == TYPE_WORD1) {
        kind = 2;
    }
    if (type_ == TYPE_WORD2) {
        kind = 3;
    }
    if (type_ == TYPE_ACTOR) {
        kind = 4;
    }
    int open = gTownMenu_MESSAGE.isOpen();
    drawDreamMakeScreen(kind, navigator_.getPageNo(), open);
    if (open == 0) {
        menuItem_.drawActive();
    }
}

void MaterielMenuTagModeList::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            selectYes();
            return;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            selectNo();
            return;
        }
    } else {
        if (type_ == TYPE_ACTOR) {
            navigator_.setup(2, 4, 0x20);
        } else {
            navigator_.setup(2, 4, 0x40);
        }
        int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
        if (result == 0) {
            return;
        }
        int index = navigator_.getIndex(menuItem_.active_);
        if (type_ == TYPE_ACTOR) {
            MaterielMenuPlayerControl::getSingleton()->activeChara_ = index;
        }
        if (result == 2) {
            switch (type_) {
                case TYPE_WORD3:
                    type_ = TYPE_ACTOR;
                    status::g_DreamStatus.playerDream_.hobby_ = index + 1;
                    menuItem_.active_ = 0;
                    navigator_.setPageNo(0);
                    break;
                case TYPE_WORD1:
                    type_ = TYPE_WORD2;
                    status::g_DreamStatus.playerDream_.disposition_ = index + 1;
                    menuItem_.active_ = 0;
                    navigator_.setPageNo(0);
                    break;
                case TYPE_WORD2:
                    type_ = TYPE_WORD3;
                    status::g_DreamStatus.playerDream_.occupation_ = index + 1;
                    menuItem_.active_ = 0;
                    navigator_.setPageNo(0);
                    MaterielMenuPlayerControl::getSingleton()->activeChara_ = 0;
                    break;
                case TYPE_ACTOR:
                    gTownMenu_MESSAGE.openMessageForTALK();
                    if (isTagMode() == true) {
                        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x15), MaterielMenuMessage::getMessageNo(0x16));
                    } else {
                        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(7), MaterielMenuMessage::getMessageNo(8));
                    }
                    gTownMenu_MESSAGE.setYesNo();
                    status::g_DreamStatus.playerDream_.speechStyle_ = index + 1;
                    break;
            }
        }
        if (result == 3) {
            switch (type_) {
                case TYPE_WORD3:
                    back(2);
                    status::g_DreamStatus.playerDream_.hobby_ = 0;
                    break;
                case TYPE_WORD1:
                    back(4);
                    status::g_DreamStatus.playerDream_.disposition_ = 0;
                    break;
                case TYPE_WORD2:
                    back(1);
                    status::g_DreamStatus.playerDream_.occupation_ = 0;
                    break;
                case TYPE_ACTOR:
                    back(0);
                    status::g_DreamStatus.playerDream_.speechStyle_ = 0;
                    break;
            }
        }
        redraw_ = 1;
    }
}

void MaterielMenuTagModeList::back(int step)
{
    switch (step) {
        case 0:
            type_ = TYPE_WORD3;
            menuItem_.active_ = (status::g_DreamStatus.playerDream_.hobby_ - 1) % 8;
            navigator_.setPageNo((status::g_DreamStatus.playerDream_.hobby_ - 1) / 8);
            status::g_DreamStatus.playerDream_.hobby_ = 0;
            break;
        case 1:
            type_ = TYPE_WORD1;
            menuItem_.active_ = (status::g_DreamStatus.playerDream_.disposition_ - 1) % 8;
            navigator_.setPageNo((status::g_DreamStatus.playerDream_.disposition_ - 1) / 8);
            status::g_DreamStatus.playerDream_.disposition_ = 0;
            break;
        case 2:
            type_ = TYPE_WORD2;
            menuItem_.active_ = (status::g_DreamStatus.playerDream_.occupation_ - 1) % 8;
            navigator_.setPageNo((status::g_DreamStatus.playerDream_.occupation_ - 1) / 8);
            status::g_DreamStatus.playerDream_.occupation_ = 0;
            break;
        case 3:
            break;
        case 4: {
            short actor = status::g_DreamStatus.playerDream_.actor_ - 1;
            MaterielMenuPlayerControl::getSingleton()->activeChara_ = actor % 12;
            MaterielMenuPlayerControl::getSingleton()->activeCharaPage_ = actor / 12;
            status::g_DreamStatus.recoveryDream();
            status::g_DreamStatus.resetSaveDream();
            close();
            gMaterielMenuTagModeDreamActor.open();
            break;
        }
    }
}

void MaterielMenuTagModeList::selectYes()
{
    gTownMenu_MESSAGE.close();
    switch (mode_) {
        case 0:
            gTownMenu_MESSAGE.openMessageForTALK();
            if (isTagMode() == true) {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x17));
            } else {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(9));
            }
            mode_ = 1;
            break;
        case 1: {
            short actor = status::g_DreamStatus.playerDream_.actor_ - 1;
            MaterielMenuPlayerControl::getSingleton()->activeChara_ = actor % 12;
            MaterielMenuPlayerControl::getSingleton()->activeCharaPage_ = actor / 12;
            close();
            gMaterielMenuTagModeDreamMessage.open();
            break;
        }
        case 2: {
            short actor = status::g_DreamStatus.playerDream_.actor_ - 1;
            MaterielMenuPlayerControl::getSingleton()->activeChara_ = actor % 12;
            MaterielMenuPlayerControl::getSingleton()->activeCharaPage_ = actor / 12;
            status::g_DreamStatus.playerDream_.initialize();
            close();
            gMaterielMenuTagModeDreamActor.open();
            break;
        }
        case 3:
            status::g_MenuStatusWork.dreamMakeMode_ = 0;
            status::g_DreamStatus.recoveryDream();
            status::g_DreamStatus.resetSaveDream();
            close();
            gMaterielMenuTagModeRoot.open();
            break;
        case 4:
            status::g_MenuStatusWork.dreamMakeMode_ = 0;
            status::g_DreamStatus.recoveryDream();
            status::g_DreamStatus.resetSaveDream();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuTagModeList);
            break;
    }
}

void MaterielMenuTagModeList::selectNo()
{
    gTownMenu_MESSAGE.close();
    switch (mode_) {
        case 0:
            gTownMenu_MESSAGE.openMessageForTALK();
            if (isTagMode() == true) {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x13));
                gTownMenu_MESSAGE.setYesNo();
                mode_ = 3;
                return;
            }
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xa));
            mode_ = 2;
            break;
        case 1:
        case 2:
            break;
        case 3:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x14));
            mode_ = 4;
            break;
    }
}

bool MaterielMenuTagModeList::isTagMode()
{
    if (status::g_MenuStatusWork.dreamMakeMode_ == 2) {
        return true;
    }
    return false;
}

}

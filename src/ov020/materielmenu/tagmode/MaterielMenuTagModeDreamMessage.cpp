#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamMessage.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamActor.hpp"
#include "ov020/materielmenu/tagmode/MaterielMenuTagModeDreamPlace.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MaterielMenu_NameEdit.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on

namespace menu {

inline void MaterielMenuTagModeDreamMessage::menuExecute()
{
}

void MaterielMenuTagModeDreamMessage::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    mode_ = 0;
    shown_ = 0;
    gMaterielMenu_NameEdit.open();
    gMaterielMenu_NameEdit.clearName();
    gMaterielMenu_NameEdit.setMessageMode();
}

void MaterielMenuTagModeDreamMessage::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (shown_ == 0) {
        int confirm = 0;
        if (mode_ == 2) {
            confirm = 1;
        }
        drawDreamMessageScreen(confirm);
    }
}

void MaterielMenuTagModeDreamMessage::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            selectYes();
        } else if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            selectNo();
        }
        shown_ = 0;
        return;
    }
    switch (MaterielMenu_NameEdit::status_) {
        case MaterielMenu_NameEdit::EDIT_INIT:
        case MaterielMenu_NameEdit::EXEC:
            break;
        case MaterielMenu_NameEdit::ERROR_S:
            shown_ = 1;
            gTownMenu_MESSAGE.openMessageForMENU();
            if (isTagMode() == true) {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x18));
            } else {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xb));
            }
            ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(cmn::g_cmnPartyInfo.ctrlID_));
            return;
        case MaterielMenu_NameEdit::COMPLETE:
            status::g_DreamStatus.playerDream_.setDreamMessage(gMaterielMenu_NameEdit.getNameUTF8());
            gTownMenu_MESSAGE.openMessageForTALK();
            if (isTagMode() == true) {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x19));
            } else {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xc));
            }
            gTownMenu_MESSAGE.setYesNo();
            mode_ = 2;
            return;
        case MaterielMenu_NameEdit::CANCEL:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xa));
            mode_ = 1;
            break;
    }
}

void MaterielMenuTagModeDreamMessage::selectYes()
{
    switch (mode_) {
        case 0:
            gMaterielMenu_NameEdit.open();
            gMaterielMenu_NameEdit.clearName();
            gMaterielMenu_NameEdit.setMessageMode();
            break;
        case 1:
            status::g_DreamStatus.recoveryDream();
            status::g_DreamStatus.resetSaveDream();
            close();
            gMaterielMenuTagModeDreamActor.open();
            break;
        case 2:
            gTownMenu_MESSAGE.openMessageForTALK();
            if (isTagMode() == true) {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x1a));
            } else {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xd));
            }
            status::g_DreamStatus.playerDream_.isDream_ = 1;
            mode_ = 3;
            break;
        case 3:
            close();
            gMaterielMenuTagModeDreamPlace.open();
            break;
        case 4:
            status::g_MenuStatusWork.dreamMakeMode_ = 0;
            status::g_DreamStatus.recoveryDream();
            status::g_DreamStatus.resetSaveDream();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuTagModeDreamMessage);
            break;
    }
}

void MaterielMenuTagModeDreamMessage::selectNo()
{
    if (mode_ == 2) {
        gTownMenu_MESSAGE.openMessageForTALK();
        if (isTagMode() == true) {
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x1b));
        } else {
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xe));
        }
        mode_ = 0;
    }
}

bool MaterielMenuTagModeDreamMessage::isTagMode()
{
    if (status::g_MenuStatusWork.dreamMakeMode_ == 2) {
        return true;
    }
    return false;
}

}

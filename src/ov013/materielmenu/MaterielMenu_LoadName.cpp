#include "ov013/materielmenu/MaterielMenu_LoadName.hpp"
#include "ov013/materielmenu/MaterielMenu_LOAD.hpp"
#include "main/leveldata/LoadMessage.hpp"
#include "main/menu/MaterielMenu_NameEdit.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/StoryStatus.hpp"

#pragma thumb on

inline void MaterielMenu_NameEdit::setInputType(INPUT_TYPE type)
{
    inputType_ = type;
}

inline int* dq6::level::LoadMessage::getRecord(int index) { return (int*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

void MaterielMenu_LoadName::menuSetup()
{
    if (!gMaterielMenu_NameEdit.isOpen()) {
        gMaterielMenu_NameEdit.open();
        gMaterielMenu_NameEdit.clearName();
    }
    gMaterielMenu_NameEdit.setInputType(MaterielMenu_NameEdit::TYPE_NAME_EDIT);
}

void MaterielMenu_LoadName::menuExecute()
{
}

void MaterielMenu_LoadName::menuDraw()
{
}

void MaterielMenu_LoadName::menuUpdate()
{
    if (gTownMenu_MESSAGE.isOpen()) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            if (!gMaterielMenu_NameEdit.isOpen()) {
                gMaterielMenu_NameEdit.open();
            }
        }
        return;
    }
    switch (MaterielMenu_NameEdit::status_) {
        case MaterielMenu_NameEdit::EDIT_INIT:
        case MaterielMenu_NameEdit::EXEC:
            break;
        case MaterielMenu_NameEdit::ERROR_S:
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(*dq6::level::LoadMessage::getRecord(7));
            break;
        case MaterielMenu_NameEdit::COMPLETE:
            if (MenuAPI::judgeReserveWord(gMaterielMenu_NameEdit.getNameUTF8()) == true
                || MenuAPI::judgeRepeatWord((unsigned char*)gMaterielMenu_NameEdit.getNameUTF8()) == true) {
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessage(*dq6::level::LoadMessage::getRecord(7));
                break;
            }
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessageNOWAIT(*dq6::level::LoadMessage::getRecord(4));
            gTownMenu_MESSAGE.addMessageWAITKEY();
            status::PlayerDataAll::playerData_[1].setNameString(gMaterielMenu_NameEdit.getNameUTF8());
            status::g_Story.setDefaultHeroName(gMaterielMenu_NameEdit.getNameUTF8());
            gMaterielMenu_LOAD.open();
            gMaterielMenu_LOAD.changeStatus(MaterielMenu_LOAD::LOAD_WRITECHECK);
            close();
            break;
        case MaterielMenu_NameEdit::CANCEL:
            gMaterielMenu_LOAD.open();
            gMaterielMenu_LOAD.changeStatus(MaterielMenu_LOAD::LOAD_MODESELECT);
            close();
            break;
    }
}

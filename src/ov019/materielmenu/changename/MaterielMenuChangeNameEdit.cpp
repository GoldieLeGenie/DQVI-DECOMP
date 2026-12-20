#include "ov019/materielmenu/changename/MaterielMenuChangeNameEdit.hpp"
#include "ov019/materielmenu/changename/MaterielMenuChangeNameRoot.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MaterielMenu_NameEdit.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/HaveItemSack.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"
#include "ov001/town/shop/TownCurseSpotLight.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuChangeNameEdit::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    mode_ = MODE_EDIT;
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    playerIndex_ = 0;
    if (chara != -1) {
        playerIndex_ = MenuStatusInfo::getPlayerIndex(chara);
    }
    if (status::g_MenuStatusWork.returnMenuType_ != 0) {
        status::g_MenuStatusWork.bookingFlag_ = 0;
        status::g_MenuStatusWork.returnMenuType_ = 0;
        int target = status::g_MenuStatusWork.actorIndex_;
        if (target == -1) {
            playerIndex_ = 0;
        } else {
            playerIndex_ = MenuStatusInfo::getPlayerIndex(target);
        }
        setTargetMacro();
        TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
        openMessage(0x1a, 0x1b, 0);
        gTownMenu_MESSAGE.setMessageLastCursor(true);
        mode_ = MODE_RETURN;
        if (target == -1) {
            MenuStatusInfo::setFukuroName(status::g_MenuStatusWork.name_);
            MenuStatusInfo::getHaveItemSack().cursedName_ = 1;
        } else {
            MenuStatusInfo::getPlayerData(target).setNameString(status::g_MenuStatusWork.name_);
            MenuStatusInfo::getPlayerData(target).nameChanged_ = 1;
            if (MenuStatusInfo::getPlayerIndex(chara) == 1 && status::g_DreamStatus.playerDream_.isDream_ == 1) {
                status::g_DreamStatus.playerDream_.setDreamAuthor(status::g_MenuStatusWork.name_);
            }
        }
        status::g_MenuStatusWork.actorIndex_ = 0;
        return;
    }
    gMaterielMenu_NameEdit.open();
    gMaterielMenu_NameEdit.clearName();
    if (chara == -1) {
        gMaterielMenu_NameEdit.setDefaultName(MenuStatusInfo::getFukuroName());
        return;
    }
    gMaterielMenu_NameEdit.setDefaultName(MenuStatusInfo::getPlayerData(chara).name_);
}

void MaterielMenuChangeNameEdit::menuDraw()
{
    if (gTownMenu_MESSAGE.isOpen() != true) {
        MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
        drawCharaIconFrame(MaterielMenuPlayerControl::getSingleton()->activeChara_, 0);
    }
}

void MaterielMenuChangeNameEdit::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            selectYes();
            return;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            selectNo();
            return;
        }
        return;
    }
    switch (MaterielMenu_NameEdit::status_) {
        case MaterielMenu_NameEdit::EDIT_INIT:
        case MaterielMenu_NameEdit::EXEC:
            break;
        case MaterielMenu_NameEdit::ERROR_S:
            if (gMaterielMenu_NameEdit.getNameUTF8()[0] == 0) {
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x28));
                ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(cmn::g_cmnPartyInfo.ctrlID_));
                mode_ = MODE_EDIT;
                return;
            }
            TextAPI::setUserString(0, gMaterielMenu_NameEdit.getNameUTF8());
            TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
            openMessage(0xc, 0xd, 0);
            mode_ = MODE_RETRY;
            return;
        case MaterielMenu_NameEdit::COMPLETE: {
            TextAPI::setUserString(0, gMaterielMenu_NameEdit.getNameUTF8());
            setTargetMacro();
            TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
            int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
            char name[0x19] = {0};
            for (int i = 0; i < 0x19; i++) {
                name[i] = 0;
            }
            if (chara == -1) {
                dss::strcpy_s(name, 0x19, MenuStatusInfo::getFukuroName());
                chara = 0x1f;
            } else {
                dss::strcpy_s(name, 0x19, MenuStatusInfo::getPlayerData(chara).name_);
                chara = MenuStatusInfo::getPlayerIndex(chara);
            }
            if (dss::strcmp(name, gMaterielMenu_NameEdit.getNameUTF8()) == 0) {
                openMessage(0x24, 0, 0);
                mode_ = MODE_RETURN;
                return;
            }
            if (MenuAPI::judgePartyName(gMaterielMenu_NameEdit.getNameUTF8(), chara) == 1) {
                openMessage(0xe, 0, 0);
                gTownMenu_MESSAGE.setYesNo();
                mode_ = MODE_PARTY_NAME;
                return;
            }
            if (MenuAPI::judgeReserveWord(gMaterielMenu_NameEdit.getNameUTF8()) == true ||
                MenuAPI::judgePartyName(gMaterielMenu_NameEdit.getNameUTF8(), 1) != 0) {
                openMessage(0xc, 0xd, 0);
                mode_ = MODE_RETRY;
                return;
            }
            if (MenuAPI::judgeOverlapWord((unsigned char*)gMaterielMenu_NameEdit.getNameUTF8()) == true) {
                openMessage(0xf, 0x10, 0);
                mode_ = MODE_RETRY;
                return;
            }
            if (MenuAPI::judgeRepeatWord((unsigned char*)gMaterielMenu_NameEdit.getNameUTF8()) == true) {
                openMessage(0x12, 0, 0);
                gTownMenu_MESSAGE.setYesNo();
                mode_ = MODE_REPEAT;
                return;
            }
            openMessage(0x15, 0, 0);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = MODE_CONFIRM;
            return;
        }
        case MaterielMenu_NameEdit::CANCEL:
            openMessage(0x24, 0, 0);
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            mode_ = MODE_RETURN;
            break;
    }
}

void MaterielMenuChangeNameEdit::selectYes()
{
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    switch (mode_) {
        case MODE_EDIT:
            gMaterielMenu_NameEdit.open();
            gMaterielMenu_NameEdit.clearName();
            if (chara == -1) {
                gMaterielMenu_NameEdit.setDefaultName(MenuStatusInfo::getFukuroName());
            } else {
                gMaterielMenu_NameEdit.setDefaultName(MenuStatusInfo::getPlayerData(chara).name_);
            }
            redraw_ = 1;
            break;
        case MODE_RETRY:
            openMessage(0x23, 0, 0);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = MODE_EDIT;
            break;
        case MODE_RETURN:
            close();
            gMaterielMenuChangeNameRoot.returned_ = 1;
            gMaterielMenuChangeNameRoot.open();
            break;
        case MODE_CHECK_3:
        case MODE_REPEAT:
        case MODE_REPEAT_CHECK:
            openMessage(0x18, 0, 0);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = MODE_SAVE_CHECK;
            break;
        case MODE_CONFIRM:
            setTargetMacro();
            TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
            openMessage(0x16, 0x17, 0);
            mode_ = MODE_RETURN;
            if (chara == -1) {
                MenuStatusInfo::setFukuroName(gMaterielMenu_NameEdit.getNameUTF8());
                return;
            }
            MenuStatusInfo::getPlayerData(chara).setNameString(gMaterielMenu_NameEdit.getNameUTF8());
            if (MenuStatusInfo::getPlayerIndex(chara) == 1 && status::g_DreamStatus.playerDream_.isDream_ == 1) {
                status::g_DreamStatus.playerDream_.setDreamAuthor(gMaterielMenu_NameEdit.getNameUTF8());
            }
            break;
        case MODE_PARTY_NAME:
            setTargetMacro();
            TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
            openMessage(9, 10, 0xb);
            if (chara == -1) {
                MenuStatusInfo::setFukuroName(gMaterielMenu_NameEdit.getNameUTF8());
            } else {
                MenuStatusInfo::getPlayerData(chara).setNameString(gMaterielMenu_NameEdit.getNameUTF8());
                if (MenuStatusInfo::getPlayerIndex(chara) == 1) {
                    status::g_DreamStatus.playerDream_.setDreamAuthor(gMaterielMenu_NameEdit.getNameUTF8());
                }
            }
            mode_ = MODE_RETURN;
            break;
        case MODE_SAVE_CHECK:
            TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
            openMessage(0x19, 0, 0);
            mode_ = MODE_SAVE;
            break;
        case MODE_SAVE:
            close();
            status::g_MenuStatusWork.bookingFlag_ = 6;
            status::g_MenuStatusWork.returnMenuType_ = 1;
            status::g_MenuStatusWork.curseEffectStart_ = 1;
            status::g_MenuStatusWork.actorIndex_ = MaterielMenuPlayerControl::getSingleton()->activeChara_;
            status::g_MenuStatusWork.setName(gMaterielMenu_NameEdit.getNameUTF8());
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuChangeNameEdit);
            twn::TownCurseSpotLight::getSingleton().setup();
            break;
    }
}

void MaterielMenuChangeNameEdit::selectNo()
{
    switch (mode_) {
        case MODE_EDIT:
        case MODE_RETRY:
        case MODE_RETURN:
        case MODE_SAVE_CHECK:
            close();
            gMaterielMenuChangeNameRoot.returned_ = 1;
            gMaterielMenuChangeNameRoot.open();
            break;
        case MODE_CHECK_3:
        case MODE_CONFIRM:
        case MODE_PARTY_NAME:
            openMessage(0x23, 0, 0);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = MODE_EDIT;
            break;
        case MODE_REPEAT:
            openMessage(0x13, 0, 0);
            gTownMenu_MESSAGE.setYesNo();
            mode_ = MODE_REPEAT_CHECK;
            break;
        case MODE_REPEAT_CHECK:
            setTargetMacro();
            openMessage(0x14, 0, 0);
            mode_ = MODE_EDIT;
            break;
    }
}

void MaterielMenuChangeNameEdit::setTargetMacro()
{
    if (playerIndex_ == 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, 0x1f);
        return;
    }
    TextAPI::setMACRO0(0x12, 0x50000000, playerIndex_);
}

void MaterielMenuChangeNameEdit::openMessage(int index1, int index2, int index3)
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

#include "ov019/materielmenu/changename/MaterielMenuChangeNameSelectChara.hpp"
#include "ov019/materielmenu/changename/MaterielMenuChangeNameEdit.hpp"
#include "ov019/materielmenu/changename/MaterielMenuChangeNameRoot.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on


namespace menu {

void MaterielMenuChangeNameSelectChara::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
    charaCount_ = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    for (int i = 0; i < charaCount_; i++) {
        if (MenuStatusInfo::isPlayerType(i, MenuStatusInfo::TYPE_NORMAL_NPC) != true &&
            MenuStatusInfo::isPlayerType(i, (MenuStatusInfo::PLAYER_TYPE)4) != true) {
            charaList_[i] = i;
        }
    }
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    navigator_.setupBase();
    navigator_.setup(6, 2, charaCount_);
    MaterielMenuPlayerControl::getSingleton()->activeChara_ = 0;
    cmn::g_cmnSoundManager.initialize();
    mode_ = MODE_SELECT;
}

void MaterielMenuChangeNameSelectChara::menuExecute()
{
    charaSelect();
}

void MaterielMenuChangeNameSelectChara::menuDraw()
{
    if (mode_ != MODE_END) {
        MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_AND_CARRIAGE_MODE);
        if (cmn::g_cmnSoundManager.isPlaySound_ == 1) {
            int active = menuItem_.active_;
            drawCommandCursor(active % 6 * 40 + 12, active / 6 * 40 + 0x4c);
        } else {
            if (mode_ == MODE_PAY) {
                drawMoneyWindow(-1, -1, 0);
                return;
            }
            if (!gTownMenu_MESSAGE.isOpen()) {
                menuItem_.drawActive();
            }
        }
        int edit = 0;
        if (mode_ == MODE_EDIT || mode_ == MODE_RESET_CHECK) {
            edit = 1;
        }
        drawChangeNameSelectScreen(edit);
    }
}

void MaterielMenuChangeNameSelectChara::menuUpdate()
{
    if (cmn::g_cmnSoundManager.isPlaySound_ == 1) {
        cmn::g_cmnSoundManager.execSound();
        return;
    }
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
    if (mode_ == MODE_PAY) {
        openMessage(0x1c, 0x1d, 0x1e, 0);
        gTownMenu_MESSAGE.setYesNo();
        return;
    }
    navigator_.setup(6, 2, charaCount_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result == 0) {
        return;
    }
    int active = menuItem_.active_;
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    signed char* chara = &charaList_[active];
    control->activeChara_ = *chara;
    if (result == 3) {
        openMessage(0x24, 0, 0, 0);
        gTownMenu_MESSAGE.setMessageLastCursor(true);
        mode_ = MODE_END;
    }
    if (result == 2) {
        char name[0x200];
        for (int i = 0; i < 0x200; i++) {
            name[i] = 0;
        }
        getDefaultName(name);
        TextAPI::setUserString(0, name);
        if (MenuStatusInfo::getPlayerData(*chara).nameChanged_ == 1) {
            mode_ = MODE_PAY;
            cmn::g_cmnSoundManager.setPlaySound(0xb);
        } else {
            setTargetMacro();
            if (control->activeMagic_ == 1) {
                TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
                openMessage(8, 0, 0, 0);
                gTownMenu_MESSAGE.setYesNo();
                mode_ = MODE_RESET_CHECK;
            } else {
                openMessage(4, 0, 0, 0);
                mode_ = MODE_EDIT;
            }
        }
    }
    redraw_ = 1;
}

void MaterielMenuChangeNameSelectChara::selectYes()
{
    setTargetMacro();
    switch (mode_) {
        case MODE_SELECT:
            break;
        case MODE_EDIT:
            close();
            gMaterielMenuChangeNameEdit.open();
            return;
        case MODE_PAY: {
            if (MenuStatusInfo::getGold() < 5000) {
                openMessage(0x22, 0, 0, 0);
                gTownMenu_MESSAGE.setMessageLastCursor(true);
                mode_ = MODE_END;
                return;
            }
            int active = menuItem_.active_;
            MenuStatusInfo::setGold(MenuStatusInfo::getGold() - 5000);
            int voice = cmn::g_talkSound.getCharacterVoice(cmn::g_cmnPartyInfo.ctrlID_);
            cmn::g_talkSound.setOrderMessage(0x30);
            for (int i = 0; i < 3; i++) {
                cmn::g_talkSound.setOrderMessage(voice);
            }
            cmn::g_talkSound.setMessageSound(4, -1);
            signed char* chara = &charaList_[active];
            MenuStatusInfo::getPlayerData(*chara).nameChanged_ = 0;
            if (MaterielMenuPlayerControl::getSingleton()->activeMagic_ == 0) {
                openMessage(0x20, 0x21, 0, 0);
                mode_ = MODE_EDIT;
            } else {
                TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
                openMessage(0x20, 0x27, 10, 0xb);
                gTownMenu_MESSAGE.setMessageLastCursor(true);
                char name[0x200];
                for (int i = 0; i < 0x200; i++) {
                    name[i] = 0;
                }
                getDefaultName(name);
                MenuStatusInfo::getPlayerData(*chara).setNameString(name);
                if (MenuStatusInfo::getPlayerIndex(*chara) == 1 && status::g_DreamStatus.playerDream_.isDream_ == 1) {
                    status::g_DreamStatus.playerDream_.setDreamAuthor(name);
                }
                mode_ = MODE_END;
            }
            ui_MsgSndSet(voice);
            return;
        }
        case MODE_NONE:
            break;
        case MODE_RESET_CHECK: {
            int active = menuItem_.active_;
            TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
            openMessage(9, 10, 0xb, 0);
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            char name[0x200];
            for (int i = 0; i < 0x200; i++) {
                name[i] = 0;
            }
            getDefaultName(name);
            MenuStatusInfo::getPlayerData(charaList_[active]).setNameString(name);
            if (MenuStatusInfo::getPlayerIndex(charaList_[active]) == 1 && status::g_DreamStatus.playerDream_.isDream_ == 1) {
                status::g_DreamStatus.playerDream_.setDreamAuthor(name);
            }
            mode_ = MODE_END;
            return;
        }
        case MODE_END:
            close();
            gMaterielMenuChangeNameRoot.returned_ = 1;
            gMaterielMenuChangeNameRoot.open();
            break;
    }
}

void MaterielMenuChangeNameSelectChara::selectNo()
{
    if (mode_ == MODE_RESET_CHECK) {
        close();
        gMaterielMenuChangeNameRoot.returned_ = 1;
        gMaterielMenuChangeNameRoot.open();
        return;
    }
    openMessage(0x1f, 0, 0, 0);
    gTownMenu_MESSAGE.setMessageLastCursor(true);
    mode_ = MODE_END;
}

void MaterielMenuChangeNameSelectChara::openMessage(int index1, int index2, int index3, int index4)
{
    int mes2 = MaterielMenuMessage::getMessageNo(index2);
    int mes3 = MaterielMenuMessage::getMessageNo(index3);
    int mes4 = MaterielMenuMessage::getMessageNo(index4);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(index1));
    if (mes2 != 0) {
        gTownMenu_MESSAGE.addMessage(mes2);
    }
    if (mes3 != 0) {
        gTownMenu_MESSAGE.addMessage(mes3);
    }
    if (mes4 != 0) {
        gTownMenu_MESSAGE.addMessage(mes4);
    }
}

void MaterielMenuChangeNameSelectChara::setTargetMacro()
{
    TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(charaList_[menuItem_.active_]));
}

void MaterielMenuChangeNameSelectChara::getDefaultName(char* name)
{
    int index = MenuStatusInfo::getPlayerIndex(charaList_[menuItem_.active_]);
    if (index == 1) {
        for (int i = 0; i < 0x1a; i++) {
            name[i] = 0;
        }
        dss::strcpy_s(name, 0x1a, status::g_Story.heroName_);
        return;
    }
    TextAPI::extractText(name, 0x200, 0x50000000, index + 0x1f4);
}

}

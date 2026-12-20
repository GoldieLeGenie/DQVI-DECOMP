#include "ov017/materielmenu/luida/MaterielMenuLuidaAddPlayer.hpp"
#include "ov017/materielmenu/luida/MaterielMenuLuidaRoot.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/MenuStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuLuidaAddPlayer::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    MaterielMenuPlayerControl::getSingleton()->initialize();
    int partyCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    status::g_MenuStatusWork.ruidaMode_ = 1;
    int luidaCount = status::PlayerDataAll::getPlayerCountInRuida();
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(5, 1, luidaCount);
    mode_ = MODE_OPEN;
    if (status::g_MenuStatusWork.bookingFlag_ == BOOKING_RETURN) {
        status::g_MenuStatusWork.bookingFlag_ = BOOKING_NONE;
        status::g_MenuStatusWork.returnMenuType_ = 0;
        if (partyCount < 8 && luidaCount > 0) {
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x1d));
            mode_ = MODE_OPEN;
            return;
        }
        mode_ = MODE_BOOKING;
        returnRoot();
    }
}

void MaterielMenuLuidaAddPlayer::menuExecute()
{
    int active = menuItem_.active_;
    MenuTemplate_materiel::MATERIEL_RUIDA_MEMBER(&menuItem_, active, navigator_.getCountInPage(), -8);
}

void MaterielMenuLuidaAddPlayer::menuDraw()
{
    if (gTownMenu_MESSAGE.isOpen() != true && mode_ == MODE_OPEN) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        int page = navigator_.getPageNo();
        int pageMax = navigator_.getPageMaxCount() - 1;
        drawMemberChangeScreen(page, pageMax, 1, 0);
        menuItem_.drawActive();
    }
}

void MaterielMenuLuidaAddPlayer::menuUpdate()
{
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            messageUpdate();
        }
        return;
    }
    if (mode_ != MODE_OPEN) {
        return;
    }
    navigator_.setup(5, 1, MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL));
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        int index = navigator_.getIndex(menuItem_.active_);
        MaterielMenuPlayerControl::getSingleton()->activeChara_ = index;
        if (result == 3) {
            returnRoot();
        }
        if (result == 2) {
            int mes[4] = {0, 0, 0, 0};
            for (int i = 0; i < 4; i++) {
                mes[i] = 0;
            }
            int count = 3;
            TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(index));
            mes[0] = MaterielMenuMessage::getMessageNo(0x18);
            mes[1] = MaterielMenuMessage::getMessageNo(0x19);
            mes[2] = MaterielMenuMessage::getMessageNo(0x1a);
            int death = MenuStatusInfo::isPlayerCondition(index, MenuStatusInfo::CONDITION_DEATH);
            status::g_MenuStatusWork.ruidaMode_ = 0;
            if (MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT) == 4) {
                if (death == 1) {
                    mes[3] = MaterielMenuMessage::getMessageNo(0x1c);
                } else {
                    mes[3] = MaterielMenuMessage::getMessageNo(0x1b);
                }
                count = 4;
            }
            if (status::PlayerDataAll::getPlayerCountInRuida() > 0) {
                status::g_MenuStatusWork.ruidaMode_ = 1;
            }
            int ctrlID = cmn::g_cmnPartyInfo.ctrlID_;
            int voice = cmn::g_talkSound.getCharacterVoice(ctrlID);
            int voices[4] = {voice, voice, 0x30, 0x30};
            for (int i = 0; i < count; i++) {
                cmn::g_talkSound.setOrderMessage(voices[i]);
            }
            cmn::g_talkSound.setMessageSound(count, ctrlID);
            gTownMenu_MESSAGE.openMessageForTALK();
            for (int i = 0; i < count; i++) {
                gTownMenu_MESSAGE.addMessage(mes[i]);
            }
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            mode_ = MODE_RETURN;
        }
        redraw_ = 1;
    }
}

void MaterielMenuLuidaAddPlayer::messageUpdate()
{
    gTownMenu_MESSAGE.close();
    switch (mode_) {
        case MODE_RETURN: {
            int ctrl = status::PlayerDataAll::getPlayerCtrlInRuida(navigator_.getIndex(menuItem_.active_));
            MenuStatusInfo::addPlayer(ctrl);
            status::PlayerDataAll::setRuidaFlag(ctrl, false);
            cmn::GameManager::getSingleton().resetParty();
            status::g_MenuStatusWork.bookingFlag_ = 7;
            status::g_MenuStatusWork.returnMenuType_ = 2;
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuLuidaAddPlayer);
            break;
        }
        case MODE_BOOKING:
            returnRoot();
            break;
    }
}

void MaterielMenuLuidaAddPlayer::returnRoot()
{
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x22));
    gTownMenu_MESSAGE.addMessageWAITKEY();
    close();
    gMaterielMenuLuidaRoot.active_ = 1;
    gMaterielMenuLuidaRoot.open();
}

}

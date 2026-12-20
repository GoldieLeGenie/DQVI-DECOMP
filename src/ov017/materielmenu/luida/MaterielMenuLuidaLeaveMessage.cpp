#include "ov017/materielmenu/luida/MaterielMenuLuidaLeaveMessage.hpp"
#include "ov017/materielmenu/luida/MaterielMenuLuidaLeavePlayer.hpp"
#include "ov017/materielmenu/luida/MaterielMenuLuidaRoot.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/MenuStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

namespace menu {

int MaterielMenuLuidaLeaveMessage::target_;

void MaterielMenuLuidaLeaveMessage::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    mode_ = MODE_END;
    if (status::g_MenuStatusWork.bookingFlag_ == BOOKING_RETURN) {
        status::g_MenuStatusWork.bookingFlag_ = BOOKING_NONE;
        status::g_MenuStatusWork.returnMenuType_ = 0;
        returnMenuMessage();
        return;
    }
    activeChara_ = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    activeCharaIndex_ = MenuStatusInfo::getPlayerIndex(activeChara_);
    int mes1;
    int mes2 = 0;
    int yesno = 0;
    target_ = activeCharaIndex_;
    TextAPI::setMACRO0(0x12, 0x50000000, activeCharaIndex_);
    gTownMenu_MESSAGE.openMessageForTALK();
    if (activeCharaIndex_ == 1) {
        mes1 = MaterielMenuMessage::getMessageNo(6);
    } else if (activeCharaIndex_ == 5) {
        mes1 = MaterielMenuMessage::getMessageNo(7);
    } else if (MenuStatusInfo::isCarriagePosition(activeChara_, MenuStatusInfo::POSITION_CARRIAGE_OUT) == true &&
               MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT) == 1) {
        mes1 = MaterielMenuMessage::getMessageNo(8);
    } else if (MenuStatusInfo::isPlayerCondition(activeChara_, MenuStatusInfo::CONDITION_DEATH) == true) {
        mes1 = MaterielMenuMessage::getMessageNo(0xd);
        mes2 = MaterielMenuMessage::getMessageNo(0xe);
        yesno = 1;
        mode_ = MODE_DEATH_CHECK;
    } else if (isAllDeath() == true) {
        mes1 = MaterielMenuMessage::getMessageNo(8);
    } else {
        mes1 = MaterielMenuMessage::getMessageNo(9);
        yesno = 1;
        mode_ = MODE_LEAVE_CHECK;
    }
    gTownMenu_MESSAGE.addMessage(mes1);
    if (mes2 != 0) {
        gTownMenu_MESSAGE.addMessage(mes2);
    }
    if (yesno == 1) {
        gTownMenu_MESSAGE.setYesNo();
    } else {
        gTownMenu_MESSAGE.setMessageLastCursor(true);
    }
}

void MaterielMenuLuidaLeaveMessage::menuUpdate()
{
    if (gTownMenu_MESSAGE.isOpen() == true) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            selectYes();
            return;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            selectNo();
        }
    }
}

void MaterielMenuLuidaLeaveMessage::selectYes()
{
    switch (mode_) {
        case MODE_LEAVE_CHECK:
            TextAPI::setMACRO0(0x12, 0x50000000, activeCharaIndex_);
            gTownMenu_MESSAGE.openMessageForTALK();
            if (MenuStatusInfo::isCarriagePosition(activeChara_, MenuStatusInfo::POSITION_CARRIAGE_OUT) == true) {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xa));
            } else {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xb), MaterielMenuMessage::getMessageNo(0xc));
            }
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            status::g_MenuStatusWork.targetIndex_ = activeCharaIndex_;
            mode_ = MODE_LEAVE;
            break;
        case MODE_DEATH_CHECK:
            TextAPI::setMACRO0(0x12, 0x50000000, activeCharaIndex_);
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xf));
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            mode_ = MODE_LEAVE;
            break;
        case MODE_LEAVE:
            leavePlayer();
            break;
        case MODE_RETURN:
            MaterielMenuPlayerControl::getSingleton()->activeChara_ = 0;
            close();
            gMaterielMenuLuidaLeavePlayer.open();
            break;
        case MODE_END:
            returnRoot();
            break;
    }
}

void MaterielMenuLuidaLeaveMessage::selectNo()
{
    switch (mode_) {
        case MODE_LEAVE_CHECK:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x21));
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            mode_ = MODE_END;
            break;
        case MODE_DEATH_CHECK:
            TextAPI::setMACRO0(0x12, 0x50000000, activeCharaIndex_);
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x10));
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            mode_ = MODE_END;
            break;
        case MODE_LEAVE:
        case MODE_RETURN:
            break;
        case MODE_END:
            returnRoot();
            break;
    }
}

void MaterielMenuLuidaLeaveMessage::leavePlayer()
{
    int equipCount = 0;
    int itemCount = MenuStatusInfo::getPlayerItemCount(activeChara_);
    for (int i = 0; i < itemCount; i++) {
        if (MenuStatusInfo::isPlayerEquipItemIndex(activeChara_, i) == true) {
            equipCount++;
        }
    }
    if (equipCount == itemCount) {
        status::g_MenuStatusWork.playerItemFlag_ = 1;
    }
    status::PartyStatusUtility::giveNotEquipItemToSack(MenuStatusInfo::getPlayerIndex(activeChara_));
    MenuStatusInfo::delPlayer(activeChara_);
    status::PlayerDataAll::setRuidaFlag(activeCharaIndex_, true);
    cmn::GameManager::getSingleton().resetParty();
    status::g_MenuStatusWork.bookingFlag_ = 7;
    status::g_MenuStatusWork.returnMenuType_ = 3;
    MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuLuidaLeaveMessage);
}

void MaterielMenuLuidaLeaveMessage::returnMenuMessage()
{
    TextAPI::setMACRO0(0x12, 0x50000000, target_);
    bool returnSelectPlayer = false;
    int playerCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    if (playerCount > 1) {
        for (int i = 0; i < playerCount; i++) {
            int index = MenuStatusInfo::getPlayerIndex(i);
            if (index != 1 && index != 5) {
                returnSelectPlayer = true;
                break;
            }
        }
    }
    if (status::g_MenuStatusWork.playerItemFlag_ == 1) {
        status::g_MenuStatusWork.playerItemFlag_ = 0;
        if (returnSelectPlayer == true) {
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x13));
            mode_ = MODE_RETURN;
        } else {
            returnRoot();
        }
    } else {
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x11));
        if (status::g_Story.isLuidaLeaveExplained() == false) {
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x12));
            status::g_Story.setLuidaLeaveExplained(true);
        }
        if (returnSelectPlayer == true) {
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x13));
            mode_ = MODE_RETURN;
        } else {
            mode_ = MODE_END;
        }
    }
    status::g_MenuStatusWork.targetIndex_ = 0;
}

void MaterielMenuLuidaLeaveMessage::returnRoot()
{
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x22));
    gTownMenu_MESSAGE.addMessageWAITKEY();
    close();
    gMaterielMenuLuidaRoot.active_ = 0;
    gMaterielMenuLuidaRoot.open();
}

bool MaterielMenuLuidaLeaveMessage::isAllDeath()
{
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
    for (int i = 0; i < count; i++) {
        if (i != activeChara_) {
            if (MenuStatusInfo::isPlayerCondition(i, MenuStatusInfo::CONDITION_DEATH) == false) {
                return false;
            }
        }
    }
    return true;
}

void MaterielMenuLuidaLeaveMessage::menuDraw()
{
}

void MaterielMenuLuidaLeaveMessage::menuExecute()
{
}

}

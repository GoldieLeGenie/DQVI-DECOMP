#include "ov019/materielmenu/church/MaterielMenuChurchMiracle.hpp"
#include "ov019/materielmenu/church/MaterielMenuChurchRoot.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuDataCommon.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/MenuStatus.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuChurchMiracle::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    charaCount_ = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    navigator_.setup(5, 2, charaCount_);
    miracle_ = -1;
    miracleStatus_ = MIRACLE_NONE;
    m_bOpen = 1;
    soundType_ = 1;
    MaterielMenuChurchRoot::setTalkSound();
    for (int i = 0; i < 2; i++) {
        miracleAmount_[i] = 0;
    }
    if (status::g_MenuStatusWork.bookingFlag_ == BOOKING_RETURN) {
        miracleStatus_ = MIRACLE_ISEND;
        MaterielMenuChurchRoot::setupSexType();
    }
}

void MaterielMenuChurchMiracle::menuExecute()
{
    miracleSelect();
}

void MaterielMenuChurchMiracle::menuDraw()
{
    if (gTownMenu_MESSAGE.isMessageWAITPROG() && miracleStatus_ != MIRACLE_ISEND && miracleStatus_ != MIRACLE_SOUND &&
        miracleStatus_ != MIRACLE_SOUNDEND) {
        MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
        drawChurchMiracleScreen();
        menuItem_.drawActive();
        return;
    }
    drawChurchScreen(0, 0);
}

void MaterielMenuChurchMiracle::menuUpdate()
{
    if (cmn::g_cmnSoundManager.isPlaySound_ == 1) {
        cmn::g_cmnSoundManager.execSound();
        return;
    }
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    if (messageUpdate() == false) {
        listUpdate();
    }
}

void MaterielMenuChurchMiracle::execMiracle()
{
    status::HaveStatusInfo& statusInfo = MenuStatusInfo::getHaveStatusInfo(activeChara_);
    if (miracle_ == MIRACLE_ORDER_REVIVAL) {
        statusInfo.rebirth();
        cmn::GameManager::getSingleton().resetParty();
    } else if (miracle_ == MIRACLE_ORDER_ANTIDOTE) {
        statusInfo.statusChange_.cleanup(dq6::level::ActionParam::ACTIONTYPE_DOKU);
        statusInfo.statusChange_.cleanup(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU);
    }
}

void MaterielMenuChurchMiracle::makePayment()
{
    int miracle = miracle_;
    if (MenuStatusInfo::getGold() >= miracleAmount_[miracle]) {
        if (miracle == MIRACLE_ORDER_REVIVAL) {
            selectRevival();
        } else if (miracle == MIRACLE_ORDER_ANTIDOTE) {
            selectAntidote();
        }
    } else {
        gTownMenu_MESSAGE.close();
        selectCheckNG();
    }
}

bool MaterielMenuChurchMiracle::messageUpdate()
{
    int stat = gTownMenu_MESSAGE.stat_;
    if (gTownMenu_MESSAGE.isOpen() == false && miracleStatus_ != MIRACLE_ISEND) {
        return false;
    }
    switch (miracleStatus_) {
        case MIRACLE_NONE:
            if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
                gTownMenu_MESSAGE.close();
                redraw_ = 1;
            }
            break;
        case MIRACLE_CHECK:
            if (stat == MENUBASE_STAT_OK) {
                makePayment();
                redraw_ = 1;
            } else if (stat == MENUBASE_STAT_CANCEL) {
                gTownMenu_MESSAGE.close();
                selectNG();
                redraw_ = 1;
            }
            break;
        case MIRACLE_SOUND:
            if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL || gTownMenu_MESSAGE.isMessageWAITPROG()) {
                MaterielMenuChurchRoot::setTalkSound();
                gTownMenu_MESSAGE.close();
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x26));
                gTownMenu_MESSAGE.addMessageWAITKEY();
                openRootMenu();
            }
            return true;
        case MIRACLE_ISEND:
            if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL || gTownMenu_MESSAGE.isMessageWAITPROG()) {
                gTownMenu_MESSAGE.close();
                selectRevivaled();
                redraw_ = 1;
            }
            return true;
        case MIRACLE_SOUNDEND:
            if (gTownMenu_MESSAGE.isMessageWAITPROG()) {
                cmn::g_cmnSoundManager.setFadeOut(10);
                cmn::g_cmnSoundManager.setPlaySound(3);
                if (miracle_ == MIRACLE_ORDER_REVIVAL) {
                    miracleStatus_ = MIRACLE_ISEND;
                } else {
                    miracleStatus_ = MIRACLE_SOUND;
                }
                execMiracle();
            }
            return true;
    }
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == false) {
        return true;
    }
    return false;
}

void MaterielMenuChurchMiracle::calcCost()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    int level = MenuDataCommon::getStatus(activeChara_, MenuDataCommon::LEVEL, 0);
    miracleAmount_[0] = (level * level + 10) / 10 * 10;
    miracleAmount_[1] = 5;
}

void MaterielMenuChurchMiracle::selectUpdate()
{
    redraw_ = 1;
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    int active = menuItem_.active_;
    int playerIndex = MenuStatusInfo::getPlayerIndex(active);
    switch (isMiracle(active, miracle_)) {
        case HEAL_ENABLE:
            activeChara_ = active;
            miracleStatus_ = MIRACLE_CHECK;
            calcCost();
            selectGoldCheck();
            break;
        case HEAL_NEEDLESS:
            gTownMenu_MESSAGE.openMessageForTALK();
            TextAPI::setMACRO0(0x12, 0x50000000, playerIndex);
            gTownMenu_MESSAGE.addMessage(getMiracleMessageNo(2));
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            miracleStatus_ = MIRACLE_SOUND;
            break;
        case HEAL_DISABLE:
            break;
    }
}

bool MaterielMenuChurchMiracle::listUpdate()
{
    if (gTownMenu_MESSAGE.isMessageWAITPROG() == false) {
        return false;
    }
    if (m_bOpen) {
        m_bOpen = 0;
        redraw_ = 1;
        return false;
    }
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    navigator_.setup(5, 2, charaCount_);
    if (result != 0) {
        if (result == 2) {
            selectUpdate();
            return true;
        }
        if (result == 3) {
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x25));
            miracleStatus_ = MIRACLE_SOUND;
            redraw_ = 1;
            return true;
        }
        activeChara_ = menuItem_.active_;
        int chara = activeChara_;
        MaterielMenuPlayerControl::getSingleton()->activeChara_ = chara;
        redraw_ = 1;
        return true;
    }
    return false;
}

void MaterielMenuChurchMiracle::selectRevival()
{
    gTownMenu_MESSAGE.close();
    int playerIndex = MenuStatusInfo::getPlayerIndex(activeChara_);
    gTownMenu_MESSAGE.openMessageForTALK();
    TextAPI::setMACRO0(0x12, 0x50000000, playerIndex);
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x16));
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x17));
    gTownMenu_MESSAGE.addMessageWAITKEY();
    status::g_MenuStatusWork.bookingFlag_ = 4;
    status::g_MenuStatusWork.revivalPlayer_ = playerIndex;
    status::g_MenuStatusWork.eventMenuFlags_[3] = 1;
    miracleStatus_ = MIRACLE_SOUNDEND;
}

void MaterielMenuChurchMiracle::selectRevivaled()
{
    gTownMenu_MESSAGE.close();
    if (status::g_MenuStatusWork.bookingFlag_ == 4) {
        redraw_ = 1;
        payOutMiracle();
        close();
        cmn::GameManager::getSingleton().playerManager_->setLock(true);
        cmn::GameManager::getSingleton().playerManager_->charaColl_ = 0;
        BillboardCharacter::setAllCharaAnim(false);
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuChurchMiracle);
        return;
    }
    cmn::GameManager::getSingleton().playerManager_->setLock(false);
    cmn::GameManager::getSingleton().playerManager_->charaColl_ = 1;
    BillboardCharacter::setAllCharaAnim(true);
    int playerIndex = status::g_MenuStatusWork.revivalPlayer_;
    gTownMenu_MESSAGE.openMessageForMENU();
    TextAPI::setMACRO0(0x12, 0x50000000, playerIndex);
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x18));
    status::g_MenuStatusWork.bookingFlag_ = BOOKING_NONE;
    miracleStatus_ = MIRACLE_SOUND;
}

void MaterielMenuChurchMiracle::selectAntidote()
{
    gTownMenu_MESSAGE.close();
    int playerIndex = MenuStatusInfo::getPlayerIndex(activeChara_);
    gTownMenu_MESSAGE.openMessageForTALK();
    TextAPI::setMACRO0(0x12, 0x50000000, playerIndex);
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x1c));
    gTownMenu_MESSAGE.addMessageWAITKEY();
    payOutMiracle();
    miracleStatus_ = MIRACLE_SOUNDEND;
}

void MaterielMenuChurchMiracle::selectGoldCheck()
{
    int playerIndex = MenuStatusInfo::getPlayerIndex(activeChara_);
    gTownMenu_MESSAGE.openMessageForTALK();
    TextAPI::setMACRO0(0x12, 0x50000000, playerIndex);
    TextAPI::setMACRO0(0x41, 0xf0000000, miracleAmount_[0]);
    TextAPI::setMACRO0(0x40, 0xf0000000, miracleAmount_[1]);
    TextAPI::setMACRO0(0x28, 0xf0000000, miracleAmount_[2]);
    gTownMenu_MESSAGE.addMessage(getMiracleMessageNo(0));
    gTownMenu_MESSAGE.setYesNo();
}

void MaterielMenuChurchMiracle::selectCheckNG()
{
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x24));
    miracleStatus_ = MIRACLE_SOUND;
}

void MaterielMenuChurchMiracle::selectNG()
{
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x23));
    miracleStatus_ = MIRACLE_SOUND;
}

MaterielMenuChurchMiracle::HEAL_RESULT MaterielMenuChurchMiracle::isMiracle(int index, int miracle)
{
    status::HaveStatusInfo& statusInfo = MenuStatusInfo::getHaveStatusInfo(index);
    switch (miracle) {
        case MIRACLE_ORDER_REVIVAL:
            if (statusInfo.isDeath()) {
                return HEAL_ENABLE;
            }
            break;
        case MIRACLE_ORDER_ANTIDOTE:
            if (statusInfo.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_DOKU) ||
                statusInfo.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU)) {
                return HEAL_ENABLE;
            }
            break;
    }
    return HEAL_NEEDLESS;
}

void MaterielMenuChurchMiracle::payOutMiracle()
{
    MenuStatusInfo::setGold(MenuStatusInfo::getGold() - miracleAmount_[miracle_]);
}

void MaterielMenuChurchMiracle::openRootMenu()
{
    close();
    gMaterielMenuChurchRoot.open();
    gMaterielMenuChurchRoot.menuItem_.active_ = 0;
    gMaterielMenuChurchRoot.firstFlag_ = 0;
}

int MaterielMenuChurchMiracle::getMiracleMessageNo(int index)
{
    int mesIndex = 0;
    switch (index) {
        case 0:
            if (miracle_ == MIRACLE_ORDER_REVIVAL) {
                mesIndex = 0x15;
            }
            if (miracle_ == MIRACLE_ORDER_ANTIDOTE) {
                mesIndex = 0x1b;
            }
            if (miracle_ == 2) {
                mesIndex = 0x21;
            }
            break;
        case 1:
            if (miracle_ == MIRACLE_ORDER_REVIVAL) {
                mesIndex = 0x15;
            }
            if (miracle_ == MIRACLE_ORDER_ANTIDOTE) {
                mesIndex = 0x1b;
            }
            if (miracle_ == 2) {
                mesIndex = 0x21;
            }
            break;
        case 2:
            if (miracle_ == MIRACLE_ORDER_REVIVAL) {
                mesIndex = 0x14;
            }
            if (miracle_ == MIRACLE_ORDER_ANTIDOTE) {
                mesIndex = 0x1a;
            }
            if (miracle_ == 2) {
                mesIndex = 0x1e;
            }
            break;
    }
    return MaterielMenuMessage::getMessageNo(mesIndex);
}

}

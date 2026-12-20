#include "ov019/materielmenu/church/MaterielMenuChurchRoot.hpp"
#include "ov019/materielmenu/church/MaterielMenuChurchMiracle.hpp"
#include "ov019/materielmenu/church/MaterielMenuChurchOmen.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov013/materielmenu/MaterielMenu_SAVE.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/MapChurch.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/MenuStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/MenuStatusWork.hpp"

#pragma thumb on

extern int g_trialMode;                       // trial version: no save

inline dq6::level::MapChurch* dq6::level::MapChurch::getRecord(int index)
{
    return (MapChurch*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline char dq6::level::MapChurch::getChurchman()
{
    return byte_1 & 1;
}

namespace menu {

int MaterielMenuChurchRoot::sexType_ = 1;
int MaterielMenuChurchRoot::voiceType_;

void MaterielMenuChurchRoot::menuSetup()
{
    status::g_Party.setBattleMode();
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    MaterielMenuPlayerControl::getSingleton()->initialize();
    activeCommand_ = -1;
    firstFlag_ = 1;
    m_bOpen = 1;
    navigator_.setupBase();
    menuItem_.active_ = 0;
    setupSexType();
    timeType_ = status::g_StageInfo.getTimeZone();
    if (status::g_MenuStatusWork.contestAndOogoeShop_[1] == 6) {
        churchType_ = status::ShopList::NoPray;
        status::g_MenuStatusWork.bookingFlag_ = BOOKING_NONE;
    } else {
        churchType_ = status::g_Shop.getChurchType(false);
    }
    if (status::g_MenuStatusWork.bookingFlag_ == BOOKING_RETURN) {
        activeCommand_ = 6;
    }
    if (status::g_MenuStatusWork.contestAndOogoeShop_[1] != 6 && g_trialMode == 1) {
        status::g_StageInfo.setChurchMapNameId(g_Global.nextMapNameId);
    }
}

void MaterielMenuChurchRoot::setupSexType()
{
    int record = 1;
    if (status::g_MenuStatusWork.contestAndOogoeShop_[1] != 6) {
        record = dq6::level::g_LevelDataUtility.getChurchRecordNo();
    }
    dq6::level::MapChurch::setup();
    sexType_ = dq6::level::MapChurch::getRecord(record)->getChurchman() ? 0 : 1;
    dq6::level::MapChurch::cleanup();
    voiceType_ = sexType_ == 0 ? 1 : 0;
    setTalkSound();
}

void MaterielMenuChurchRoot::menuExecute()
{
    commandNum_ = churchType_ == status::ShopList::Exist ? 5 : 4;
    int commandNum = commandNum_;
    MaterielMenuPlayerControl::getSingleton()->churchCommandNum_ = commandNum;
    MenuTemplate_materiel::MATERIEL_CHURCH_ROOT(&menuItem_, commandNum_, menuItem_.active_);
}

void MaterielMenuChurchRoot::menuDraw()
{
    if (activeCommand_ != 6) {
        drawChurchScreen(activeCommand_, firstFlag_);
        if (activeCommand_ == -1 && firstFlag_ == 0 && gTownMenu_MESSAGE.isMessageWAITPROG()) {
            menuItem_.drawActive();
        }
    }
}

void MaterielMenuChurchRoot::menuUpdate()
{
    if (firstFlag_) {
        firstFlag_ = 0;
        firstMessage();
    }
    if (rootUpdate() == false) {
        commandUpdate();
    }
}

bool MaterielMenuChurchRoot::rootUpdate()
{
    int stat = gTownMenu_MESSAGE.stat_;
    switch (activeCommand_) {
        case -1:
            if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
                gTownMenu_MESSAGE.close();
                redraw_ = 1;
                return true;
            }
            break;
        case 6:
            return true;
        case 5:
            if (stat == MENUBASE_STAT_OK) {
                gTownMenu_MESSAGE.close();
                activeCommand_ = -1;
                redraw_ = 1;
            } else if (stat == MENUBASE_STAT_CANCEL) {
                gTownMenu_MESSAGE.close();
                selectEnd();
            }
            break;
        case 4:
            if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
                gTownMenu_MESSAGE.close();
                activeCommand_ = -1;
                status::g_MenuStatusWork.bookingFlag_ = BOOKING_NONE;
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuChurchRoot);
            }
            break;
    }
    return false;
}

bool MaterielMenuChurchRoot::commandUpdate()
{
    if (gTownMenu_MESSAGE.isOpen() && gTownMenu_MESSAGE.isMessageWAITPROG()) {
        if (m_bOpen) {
            m_bOpen = 0;
            redraw_ = 1;
            return false;
        }
        int offset = 5 - commandNum_;
        navigator_.setup(1, 5, commandNum_);
        int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
        if (result != 0) {
            if (result == 2) {
                switch (offset + menuItem_.active_) {
                    case 0:
                        if (g_trialMode == 0) {
                            close();
                            gTownMenu_MESSAGE.close();
                            gMaterielMenu_SAVE.open();
                            gMaterielMenu_SAVE.saveType_ = 0;
                            status::g_MenuStatusWork.saveMenuType_ = 0;
                            redraw_ = 1;
                        } else {
                            gTownMenu_MESSAGE.openMessageForTALK();
                            gTownMenu_MESSAGE.addMessage(0x30d41);
                            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x26));
                            gTownMenu_MESSAGE.addMessageWAITKEY();
                            close();
                            gMaterielMenuChurchRoot.open();
                            gMaterielMenuChurchRoot.menuItem_.active_ = 0;
                            gMaterielMenuChurchRoot.firstFlag_ = 0;
                        }
                        break;
                    case 1:
                        close();
                        gTownMenu_MESSAGE.clearMessageWAITPROG();
                        gTownMenu_MESSAGE.close();
                        gMaterielMenuChurchOmen.open();
                        break;
                    case 2:
                        gTownMenu_MESSAGE.openMessageForTALK();
                        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x13));
                        gTownMenu_MESSAGE.addMessageWAITKEY();
                        close();
                        gMaterielMenuChurchMiracle.open();
                        gMaterielMenuChurchMiracle.menuItem_.active_ = 0;
                        gMaterielMenuChurchMiracle.miracle_ = MaterielMenuChurchMiracle::MIRACLE_ORDER_REVIVAL;
                        break;
                    case 3:
                        gTownMenu_MESSAGE.openMessageForTALK();
                        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x19));
                        gTownMenu_MESSAGE.addMessageWAITKEY();
                        close();
                        gMaterielMenuChurchMiracle.open();
                        gMaterielMenuChurchMiracle.menuItem_.active_ = 0;
                        gMaterielMenuChurchMiracle.miracle_ = MaterielMenuChurchMiracle::MIRACLE_ORDER_ANTIDOTE;
                        break;
                    case 4:
                        redraw_ = 1;
                        activeCommand_ = 4;
                        selectEnd();
                        return true;
                }
                redraw_ = 1;
                return true;
            }
            if (result == 3) {
                redraw_ = 1;
                if (activeCommand_ == -1) {
                    selectEnd();
                    return true;
                }
            }
        }
    }
    return false;
}

void MaterielMenuChurchRoot::selectEnd()
{
    oneMessage(0x27);
    activeCommand_ = 4;
}

void MaterielMenuChurchRoot::firstMessage()
{
    gTownMenu_MESSAGE.openMessageForTALK();
    if (activeCommand_ != 6) {
        if (status::g_StageInfo.getTimeZone() == 4) {
            gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(2));
            gTownMenu_MESSAGE.addMessageWAITKEY();
            return;
        }
        gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(1));
        gTownMenu_MESSAGE.addMessageWAITKEY();
        return;
    }
    ui_MsgSndSet(0x30);
    gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0xf));
    gTownMenu_MESSAGE.addMessageWAITKEY();
}

void MaterielMenuChurchRoot::oneMessage(int mes)
{
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(mes));
}

void MaterielMenuChurchRoot::setTalkSound()
{
    if (status::g_MenuStatusWork.contestAndOogoeShop_[1] == 6) {
        ui_MsgSndSet(0x32);
        return;
    }
    ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(cmn::g_cmnPartyInfo.ctrlID_));
}

}

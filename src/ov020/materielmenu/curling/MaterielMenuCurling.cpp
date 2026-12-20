#include "ov020/materielmenu/curling/MaterielMenuCurling.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownSystem.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/CurlingCourceMenu.hpp"
#include "main/leveldata/CurlingPackage.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/MenuStatus.hpp"
#include "main/status/SlimeCurlingData.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

extern int g_trialMode;                       // 1: trial version

inline dq6::level::CurlingPackage* dq6::level::CurlingPackage::getRecord(int index)
{
    return (CurlingPackage*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::CurlingCourceMenu* dq6::level::CurlingCourceMenu::getRecord(int index)
{
    return (CurlingCourceMenu*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

namespace menu {

void MaterielMenuCurling::menuSetup()
{
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    stageItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    stageItem_.active_ = 0;
    status::g_MenuStatusWork.bookingFlag_ = BOOKING_NONE;
    stageCount_ = 6;
    int count = dq6::level::CurlingPackage::binary_.record_;
    for (int i = 0; i < count; i++) {
        dq6::level::CurlingPackage* package = dq6::level::CurlingPackage::getRecord(i);
        if (package->mapNameId == g_Global.nextMapNameId) {
            stageCount_ = package->getStageCount();
        }
    }
    setState(0);
    setState(0);
    command_ = 1;
    messageEnd_ = 0;
    newStagePlayed_ = 0;
    bgmPlayed_ = 0;
    SoundManager::setTownPlayEnable();
}

void MaterielMenuCurling::menuExecute()
{
    if (state_ == 3) {
        topMenuSelect();
    }
    if (state_ == 5) {
        stageSelect(stageCount_);
    }
}

void MaterielMenuCurling::menuDraw()
{
    if (state_ == 3 && gTownMenu_MESSAGE.isMessageWAITPROG()) {
        drawCurlingRootMenu();
        menuItem_.drawActive();
    }
    bool stage = state_ == 5 && (messageEnd_ != 0 || prevState_ == 8);
    bool noPlay = state_ == 8;
    if (stage || noPlay) {
        drawCurlingStageList(stageItem_.active_, stageCount_);
        stageItem_.drawActive();
    }
    if (state_ == 9) {
        drawCurlingRecordList(stageCount_);
    }
}

void MaterielMenuCurling::menuUpdate()
{
    if (messageUpdate()) {
        commandUpdate();
    }
}

bool MaterielMenuCurling::messageUpdate()
{
    int stageName = newStage_ + 0xf558d;
    if (command_ == 0) {
        if (messageEnd_ != 0) {
            return true;
        }
        if (gTownMenu_MESSAGE.isMessageFinish()) {
            MenuAPI::clearMessageWaitTriggerNOSE();
            stageItem_.active_ = 0;
            messageEnd_ = 1;
            redraw_ = 1;
        }
        return false;
    }
    int waitProg = waitProg_;
    if (waitProg != gTownMenu_MESSAGE.isMessageWAITPROG()) {
        if (waitProg == 0) {
            redraw_ = 1;
        }
        waitProg_ = gTownMenu_MESSAGE.isMessageWAITPROG();
    }
    if (gTownMenu_MESSAGE.isOpen() && !gTownMenu_MESSAGE.isMessageWAITPROG()) {
        if (command_ == 0) {
            return true;
        }
        if (gTownMenu_MESSAGE.stat_ == MENUBASE_STAT_OK || gTownMenu_MESSAGE.stat_ == MENUBASE_STAT_CANCEL) {
            answer_ = 1;
            if (gTownMenu_MESSAGE.stat_ == MENUBASE_STAT_CANCEL) {
                answer_ = 0;
            }
            gTownMenu_MESSAGE.close();
            redraw_ = 1;
        }
        return false;
    }
    switch (state_) {
        case 2:
            if (g_trialMode != 0) {
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessage(0x30d46);
                setState(17);
            } else {
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(1));
                gTownMenu_MESSAGE.addMessageWAITKEY();
                setState(3);
            }
            break;
        case 4:
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(2));
            command_ = 0;
            setState(5);
            break;
        case 0:
        case 3:
        case 5:
        case 9:
        case 10:
        case 13:
        case 16:
        case 17:
            return true;
        case 6:
            break;
        case 7:
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessageCount(MaterielMenuMessage::getMessageNo(5), 0xc);
            setState(2);
            break;
        case 8:
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(3));
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(2));
            command_ = 0;
            redraw_ = 1;
            setState(5);
            break;
        case 11:
            TextAPI::setMACRO0(0x110, 0xf0000000, status::g_SlimeCurlingData.score_);
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x11));
            setState(13);
            break;
        case 12:
            TextAPI::setMACRO0(0x110, 0xf0000000, 0);
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x12));
            setState(13);
            break;
        case 1:
        case 14:
            if (SoundManager::isBgmPlay() == 0) {
                TextAPI::setMACRO0(0x111, 0x10000000, stageName);
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x13));
                if (state_ == 14) {
                    setState(13);
                }
                if (state_ == 1) {
                    setState(0);
                }
            }
            break;
        case 15:
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x14));
            gTownMenu_MESSAGE.setYesNo();
            setState(16);
            break;
    }
    return false;
}

void MaterielMenuCurling::commandUpdate()
{
    switch (state_) {
        case 0:
        case 13:
            if (checkNewStage(true)) {
                if (state_ == 0) {
                    setState(1);
                }
                if (state_ == 13) {
                    setState(14);
                }
                SoundManager::play(0x27, 5);
                newStagePlayed_ = 1;
                return;
            }
            setState(2);
            if (newStagePlayed_ == 0 && prevState_ != 0) {
                setState(15);
            }
            playBGM();
            break;
        case 3:
            if (gTownMenu_MESSAGE.isMessageWAITPROG()) {
                selectUpdate();
            }
            break;
        case 5:
            selectStageUpdate();
            break;
        case 9:
            if (dss::g_Pad.edge() == 1 || dss::g_Pad.edge() == 2 || dss::g_Pad.edge() == 0x800) {
                setState(2);
                redraw_ = 1;
            }
            break;
        case 10:
            if (status::g_SlimeCurlingData.score_ != 0) {
                setState(11);
                return;
            }
            setState(12);
            if (!checkNewStage(false)) {
                playBGM();
            }
            break;
        case 16:
            if (answer_) {
                status::g_SlimeCurlingData.setScore(0);
                execGame();
            } else {
                setState(2);
            }
            break;
        case 17:
            close();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuCurling);
            break;
    }
}

void MaterielMenuCurling::selectUpdate()
{
    int result = menuItem_.execInput();
    switch (result) {
        case 0:
        case 1:
            break;
        case 2:
            okUpdate();
            gTownMenu_MESSAGE.clearMessageWAITPROG();
            gTownMenu_MESSAGE.close();
            redraw_ = 1;
            break;
        case 3:
        case 4:
            gTownMenu_MESSAGE.clearMessageWAITPROG();
            gTownMenu_MESSAGE.close();
            close();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuCurling);
            break;
        case 5:
            if (menuItem_.active_ == 0) {
                menuItem_.active_ = 3;
            }
            break;
        case 6:
            if (menuItem_.active_ == 3) {
                menuItem_.active_ = 0;
            }
            break;
    }
    if (result != 0) {
        redraw_ = 1;
    }
    menuItem_.result_ = 0;
    menuItem_.lastresult_ = 0;
}

void MaterielMenuCurling::selectStageUpdate()
{
    int result = stageItem_.execInput();
    switch (result) {
        case 0:
        case 1:
            break;
        case 2:
            okUpdate();
            command_ = 1;
            messageEnd_ = 0;
            gTownMenu_MESSAGE.close();
            redraw_ = 1;
            break;
        case 3:
        case 4:
            command_ = 1;
            messageEnd_ = 0;
            gTownMenu_MESSAGE.close();
            setState(2);
            break;
        case 5:
            if (stageItem_.active_ == 0) {
                stageItem_.active_ = stageCount_ - 1;
            }
            break;
        case 6:
            if (stageItem_.active_ == stageCount_ - 1) {
                stageItem_.active_ = 0;
            }
            break;
    }
    if (result != 0) {
        redraw_ = 1;
    }
    stageItem_.result_ = 0;
    stageItem_.lastresult_ = 0;
}

void MaterielMenuCurling::okUpdate()
{
    switch (state_) {
        case 3:
            okUpdateTopMenu();
            break;
        case 5:
            okUpdateSelectStage();
            break;
    }
}

void MaterielMenuCurling::okUpdateTopMenu()
{
    switch (menuItem_.active_) {
        case 0:
            setState(4);
            break;
        case 1:
            setState(9);
            break;
        case 2:
            setState(7);
            break;
        case 3:
            close();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuCurling);
            break;
    }
}

void MaterielMenuCurling::okUpdateSelectStage()
{
    if (status::g_SlimeCurlingData.isPlayFlag(stageItem_.active_)) {
        status::g_SlimeCurlingData.stage_ = stageItem_.active_;
        execGame();
    } else {
        setState(8);
    }
}

void MaterielMenuCurling::execGame()
{
    twn::TownPlayerManager::getSingleton().setLock(true);
    cmn::g_cmnPartyInfo.prevLocation_ = 1;
    close();
    MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuCurling);
    g_Global.startCurling();
}

bool MaterielMenuCurling::checkNewStage(bool set)
{
    newStage_ = 0;
    for (int i = 1; i < stageCount_; i++) {
        if (status::g_SlimeCurlingData.isPlayFlag(i) == false) {
            dq6::level::CurlingCourceMenu* cource = dq6::level::CurlingCourceMenu::getRecord(i + 1);
            if (cource->areaFlag != 0 && g_AreaFlag.check(cource->areaFlag) == false) {
                break;
            }
            int needStage = cource->getNeedStage();
            if (needStage != 0 && (int)status::g_SlimeCurlingData.getMaxScore(needStage - 1) >= (int)cource->needScore) {
                if (set) {
                    status::g_SlimeCurlingData.setPlayFlag(i);
                }
                newStage_ = i;
                return true;
            }
            if (cource->needPlayCount != 0 && status::g_SlimeCurlingData.playCount_ >= cource->needPlayCount) {
                if (set) {
                    status::g_SlimeCurlingData.setPlayFlag(i);
                }
                newStage_ = i;
                return true;
            }
        }
    }
    return false;
}

void MaterielMenuCurling::playBGM()
{
    if (bgmPlayed_ == 0) {
        SoundManager::townPlay(twn::TownSystem::getFloorBgmIndex());
        bgmPlayed_ = 1;
    }
}

}

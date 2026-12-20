#pragma ipa file
#include "main/part/MPExchangePart.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/SleepControl.hpp"
#include "main/dss/TextConvert.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/global/Global.hpp"
#include "main/global/StageLink.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/sound/Sound.hpp"
#include "main/status/DreamStatus.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/text/TextAPI.hpp"
#include "nitro/pad.h"
#include "nitro/pm.hpp"



MPExchangePart g_MPExchangePart;

THUMB MPExchangePart::MPExchangePart()
{
}

THUMB void MPExchangePart::initialize()
{
    loadOverlay((int)&OVERLAY_5_ID);
    ov005_entry();
    g_VramTransferManager.initVramManagers(0x80000, 0x4000);
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_SINGLE3D);
    lcdCounter_ = 0;
    g_Global.fadeIn(30);
    switch (g_GlobalSpriteFade.state_) {
        case FadeEffector::FADE_NONE:
            g_GlobalSpriteFade.state_ = FadeEffector::FADE_OUT_BLACK;
            break;
        case FadeEffector::FADE_IN_BLACK:
            g_GlobalSpriteFade.state_ = FadeEffector::FADE_OUT_WHITE;
            break;
        default:
            g_GlobalSpriteFade.state_ = FadeEffector::FADE_OUT_BLACK;
            break;
    }
    g_GlobalSpriteFade.count_ = 0;
    g_GlobalSpriteFade.frames_ = 30;
    g_GlobalSpriteFade.sprite_[0].enable_ = 1;
    g_GlobalSpriteFade.sprite_[1].enable_ = 1;
    if (g_GlobalSpriteFade.mainEnable_ == 0) {
        g_GlobalSpriteFade.sprite_[0].enable_ = 0;
    }
    if (g_GlobalSpriteFade.subEnable_ == 0) {
        g_GlobalSpriteFade.sprite_[1].enable_ = 0;
    }
    g_GlobalSpriteFade.mainEnable_ = 1;
    g_GlobalSpriteFade.subEnable_ = 1;
    g_GlobalGamePartManager.addPart(&g_GlobalSpriteFade);
    setState(0);
}

THUMB void MPExchangePart::terminate()
{
    setSleepEnabled(1);
    g_VramTransferManager.onPartTerminate();
    unloadOverlay((int)&OVERLAY_5_ID);
}

THUMB void MPExchangePart::onExecutePart()
{
    status::DREAM_DATA* data;
    switch (state_) {
        case 0:
            if (counter_ > 30) {
                setState(1);
            }
            break;
        case 1:
            if (counter_ == 0) {
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessage(0xc9b19);
                gTownMenu_MESSAGE.suspendInput_ = 1;
                message_ = 0;
            }
            if (counter_ > 120) {
                setState(4);
            }
            break;
        case 4: {
            exchange_.start();
            status::DreamBase dream = status::g_DreamStatus.playerDream_;
            data = (status::DREAM_DATA*)&dream;
            convertUtf8ToSjisWork(data->author_);
            convertUtf8ToSjisWork(data->message_);
            exchange_.setSendData(data);
            setSleepEnabled(0);
            setState(2);
            break;
        }
        case 2:
            if (exchange_.mode_ == SYSMODE_FATAL_ERROR) {
                setState(8);
            } else if (exchange_.mode_ == SYSMODE_READY) {
                exchange_.startRoleSelection();
                setState(3);
            }
            break;
        case 3:
            if (message_ == 0) {
                if (counter_ == 0) {
                    gTownMenu_MESSAGE.openMessageForTALK();
                    gTownMenu_MESSAGE.addMessage(0xc9b1b);
                    message_ = 1;
                }
                if (counter_ == 30) {
                    setState(5);
                }
            } else {
                setState(5);
            }
            break;
        case 5:
            updateLcdPower();
            playWaitSe();
            if (exchange_.mode_ == SYSMODE_FATAL_ERROR) {
                setState(6);
            } else if (exchange_.mode_ == SYSMODE_LIGHT_ERROR) {
                setState(7);
            } else if (exchange_.mode_ == SYSMODE_FINISH_WAIT) {
                setState(9);
            } else if (PAD_DetectFold() == FALSE && (dss::g_Pad.edge() & PAD_BUTTON_A)) {
                setState(10);
            }
            break;
        case 6:
            if (counter_ == 0) {
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessage(0xc9b34);
                message_ = 0;
                exchange_.abort();
            }
            if (counter_ > 60 && gTownMenu_MESSAGE.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
                setState(13);
            }
            break;
        case 7:
            setState(4);
            break;
        case 8:
            restoreLcdAndSleep();
            if (counter_ == 0) {
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessage(0xc9b34);
                message_ = 0;
                exchange_.abort();
            }
            if (counter_ > 60 && gTownMenu_MESSAGE.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
                setState(13);
            }
            break;
        case 9: {
            data = exchange_.getReceivedData();
            if (exchange_.receiveCount_ <= 4) {
                setState(7);
                break;
            }
            if (PAD_DetectFold() == FALSE) {
                Sound::sePlay(0x146);
            }
            if (status::g_DreamStatus.getExistDream(data->uniqueId_) == -1) {
                known_ = FALSE;
            } else {
                known_ = TRUE;
            }
            status::g_DreamStatus.setSuccessDream(data, true);
            convertUtf8ToSjisWork(data->author_);
            convertUtf8ToSjisWork(data->message_);
            setState(12);
            break;
        }
        case 10:
            status::g_DreamStatus.setSuccessDream(NULL, false);
            setState(11);
            break;
        case 11:
            restoreLcdAndSleep();
            if (counter_ == 0) {
                gTownMenu_MESSAGE.close();
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessage(0xc9b1e);
                gTownMenu_MESSAGE.setYesNo(1);
                message_ = 0;
                exchange_.cancelRequest_ = 1;
            }
            if (counter_ > 60) {
                if (gTownMenu_MESSAGE.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
                    gTownMenu_MESSAGE.close();
                    setState(13);
                }
                if (gTownMenu_MESSAGE.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
                    gTownMenu_MESSAGE.close();
                    setSleepEnabled(0);
                    setState(4);
                }
            }
            break;
        case 12:
            restoreLcdAndSleep();
            if (counter_ == 0) {
                int message;
                int message2 = 0;
                if (known_ != 0) {
                    message = 0xc9b2a;
                    message2 = message + 1;
                } else {
                    message = 0xc9b27;
                }
                TextAPI::setUserString(0, exchange_.getReceivedData()->author_);
                TextAPI::setMACRO0(0x1f, 0xd0000000, 0);
                gTownMenu_MESSAGE.close();
                gTownMenu_MESSAGE.openMessageForMENU();
                gTownMenu_MESSAGE.addMessage(message);
                if (message2 != 0) {
                    gTownMenu_MESSAGE.addMessage(message2);
                }
                message_ = 0;
            }
            if (counter_ > 60 && gTownMenu_MESSAGE.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
                setState(13);
            }
            break;
        case 13:
            restoreLcdAndSleep();
            if (counter_ == 0) {
                gTownMenu_MESSAGE.close();
                exchange_.cancelRequest_ = 1;
                g_Global.fadeOutBlack(30, true);
            }
            if (counter_ > 30 && exchange_.mode_ == SYSMODE_FINISH_WAIT) {
                cmn::PlayerManager::setLock(true);
                util::StageLink::resetTownExitIndex();
                dss::Fix32Vector3 pos;
                pos.vx.value = -0xe66;
                pos.vy.value = 0;
                pos.vz.value = 0x4cd;
                cmn::g_BasicMapLink.setDirectLinkTownPosition(0x4b5, pos, 0);
                g_StageTemporary.flagMapChange_ = 1;
                setState(14);
            }
            break;
    }
    exchange_.update();
    updateState();
}

THUMB void MPExchangePart::onDebugPart()
{
    exchange_.updateDataSharing();
}

THUMB void MPExchangePart::setState(int state)
{
    nextState_ = state;
}

/* not original: without it nextState_ is loaded before state_ */
#pragma push
#pragma opt_common_subs off
THUMB void MPExchangePart::updateState()
{
    if (state_ != nextState_) {
        state_ = nextState_;
        counter_ = 0;
    } else {
        counter_++;
    }
}
#pragma pop

THUMB void MPExchangePart::updateLcdPower()
{
    if (PAD_DetectFold()) {
        if (func_02011d70() == TRUE) {
            func_02011d5c(FALSE);
            lcdCounter_ = 0;
        }
    }
    if (PAD_DetectFold() == FALSE && lcdCounter_ > 10 && func_02011d70() == FALSE) {
        func_02011d5c(TRUE);
        lcdCounter_ = 0;
    }
    lcdCounter_++;
}

THUMB void MPExchangePart::playWaitSe()
{
    if (counter_ % 60 == 0) {
        Sound::sePlay(0x12f);
    }
}

THUMB void MPExchangePart::restoreLcdAndSleep()
{
    if (func_02011d70() == FALSE) {
        func_02011d5c(TRUE);
    }
    setSleepEnabled(1);
}

THUMB void MPExchangePart::onWindowPart()
{
}

THUMB void MPExchangePart::onDrawPart()
{
}

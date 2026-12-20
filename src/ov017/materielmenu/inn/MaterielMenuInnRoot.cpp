#include "ov017/materielmenu/inn/MaterielMenuInnRoot.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "main/cmn/CommonCounterInfo.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/global/Global.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/status/MenuStatus.hpp"
#include "main/status/ShopList.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

namespace menu {

inline void MaterielMenuInnRoot::menuExecute()
{
}

void MaterielMenuInnRoot::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    mode_ = INN_CHECKMONEY;
    fadeMode_ = FADE_OUT;
    innCharge_ = 0;
    extraInnType_ = status::g_MenuStatusWork.extraInnType_;
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    int stayCount = 0;
    for (int i = 0; i < count; i++) {
        if (MenuStatusInfo::isPlayerCondition(i, MenuStatusInfo::CONDITION_ALIVE) == true) {
            stayCount++;
        }
    }
    int price;
    if (MaterielMenu_WINDOW_MANAGER::getSingleton()->menuType_ == 7) {
        price = status::g_Shop.getHotelPrice(true);
    } else {
        price = status::g_Shop.getHotelPrice(false);
    }
    innCharge_ = stayCount * price;
    if (extraInnType_ == TYPE_SUGOROKU) {
        innCharge_ = stayCount * 100;
        status::g_MenuStatusWork.bookingFlag_ = BOOKING_NONE;
    }
}

void MaterielMenuInnRoot::menuDraw()
{
    if (gTownMenu_MESSAGE.isOpen()) {
        MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
        drawMoneyWindow(-1, -1, 0);
        drawPartyStatusWindows();
    }
}

void MaterielMenuInnRoot::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            selectYes();
        } else if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            showMessage(7, 0);
            status::g_MenuStatusWork.ownerVoice_ = 0x30;
            mode_ = INN_END;
        }
        return;
    }
    if (mode_ == INN_BRACKOUT) {
        fadeEffect();
        return;
    }
    if (mode_ == INN_END) {
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuInnRoot);
        status::g_MenuStatusWork.eventInnStart_ = 0;
        status::g_MenuStatusWork.bookingFlag_ = 3;
        return;
    }
    int mes1;
    int mes2 = 0;
    int yesno = 0;
    if (status::g_MenuStatusWork.bookingFlag_ == BOOKING_RETURN) {
        cmn::g_CommonCounterInfo.setChangeDay();
        ui_MsgSndSet(status::g_MenuStatusWork.ownerVoice_);
        mes1 = 5;
        mode_ = INN_END_MAPCHANGE;
        status::g_MenuStatusWork.bookingFlag_ = BOOKING_NONE;
        status::g_MenuStatusWork.ownerVoice_ = 0x30;
    } else {
        TextAPI::setMACRO0(0x33, 0xf0000000, innCharge_);
        mes1 = 1;
        mes2 = 3;
        yesno = 1;
    }
    showMessage(mes1, mes2);
    if (yesno == 1) {
        gTownMenu_MESSAGE.setYesNo();
    }
}

void MaterielMenuInnRoot::selectYes()
{
    switch (mode_) {
        case INN_CHECKMONEY:
            checkMoney();
            break;
        case INN_BRACKOUT:
            fadeEffect();
            break;
        case INN_END_MAPCHANGE:
            status::g_MenuStatusWork.bookingFlag_ = BOOKING_NONE;
        case INN_END:
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuInnRoot);
            status::g_MenuStatusWork.eventInnStart_ = 0;
            break;
    }
}

void MaterielMenuInnRoot::checkMoney()
{
    int mes1;
    int mes2 = 0;
    if (MenuStatusInfo::getGold() >= innCharge_) {
        MenuStatusInfo::setGold(MenuStatusInfo::getGold() - innCharge_);
        int carriageOutCount = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_CARRIAGE_OUT);
        int aliveCount = 0;
        for (int i = 0; i < carriageOutCount; i++) {
            if (MenuStatusInfo::isPlayerCondition(i, MenuStatusInfo::CONDITION_ALIVE) == true) {
                aliveCount++;
            }
        }
        status::g_MenuStatusWork.innCount_ = aliveCount;
        mes1 = 4;
        mode_ = INN_BRACKOUT;
    } else {
        mes2 = 7;
        mes1 = 6;
        mode_ = INN_END;
    }
    showMessage(mes1, mes2);
}

void MaterielMenuInnRoot::fadeEffect()
{
    if (extraInnType_ == TYPE_ARAKURE) {
        cmn::g_CommonCounterInfo.setChangeDay();
        status::g_MenuStatusWork.bookingFlag_ = BOOKING_NONE;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuInnRoot);
        status::g_MenuStatusWork.eventInnStart_ = 1;
        status::g_MenuStatusWork.ownerVoice_ = 0x30;
        status::g_StageInfo.initDoorOpenFlag();
        return;
    }
    if (extraInnType_ == TYPE_SUGOROKU) {
        switch (fadeMode_) {
            case FADE_OUT:
                g_Global.fadeOutBlack(60, true);
                cmn::g_cmnSoundManager.setPlaySound(4);
                fadeMode_ = FADE_SOUND;
                break;
            case FADE_SOUND:
                if (cmn::g_cmnSoundManager.isPlaySound_ == 1) {
                    cmn::g_cmnSoundManager.execSound();
                    break;
                }
                g_Global.fadeInBlack(60);
                fadeMode_ = FADE_END;
                revivalParty();
                redraw_ = 1;
                break;
            case FADE_END:
                if (fadeEffector.isFadeEnd()) {
                    cmn::g_CommonCounterInfo.setChangeDay();
                    showMessage(5, 0);
                    status::g_MenuStatusWork.ownerVoice_ = 0x30;
                    mode_ = INN_END;
                }
                break;
        }
        return;
    }
    switch (fadeMode_) {
        case FADE_OUT:
            g_Global.fadeOutBlack(60, true);
            cmn::g_cmnSoundManager.setPlaySound(4);
            fadeMode_ = FADE_SOUND;
            break;
        case FADE_SOUND:
            if (cmn::g_cmnSoundManager.isPlaySound_ == 1) {
                cmn::g_cmnSoundManager.execSound();
                break;
            }
            revivalParty();
            status::g_StageInfo.initDoorOpenFlag();
            mode_ = INN_END;
            break;
    }
}

void MaterielMenuInnRoot::showMessage(int mesIndex0, int mesIndex1)
{
    int mes1 = MaterielMenuMessage::getMessageNo(mesIndex1);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(mesIndex0));
    if (mes1 != 0) {
        gTownMenu_MESSAGE.addMessage(mes1);
    }
}

void MaterielMenuInnRoot::revivalParty()
{
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    for (int i = 0; i < count; i++) {
        if (MenuStatusInfo::isPlayerCondition(i, MenuStatusInfo::CONDITION_ALIVE) == true) {
            MenuStatusInfo::getHaveStatusInfo(i).revival();
        }
    }
}

}

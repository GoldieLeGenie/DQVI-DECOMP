#include "ov017/materielmenu/dama/MaterielMenuDamaChangeJob.hpp"
#include "ov017/materielmenu/dama/MaterielMenuDamaRoot.hpp"
#include "ov017/materielmenu/dama/MaterielMenuJobHelp.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuDamaChangeJob::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    mode_ = MODE_SELECT;
    jobCount_ = 0;
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    for (int job = JOB_WARRIOR; job < 0x13; job++) {
        if (MenuStatusInfo::isEnableSelectJob(chara, (DQ6_PLAYER_JOB)job) == true) {
            jobList_[jobCount_] = job;
            jobCount_++;
        }
    }
    navigator_.setup(1, 9, jobCount_);
    cmn::g_cmnSoundManager.initialize();
}

void MaterielMenuDamaChangeJob::menuExecute()
{
    int active = menuItem_.active_;
    gMaterielMenuJobHelp.jobSelect(&menuItem_, active, navigator_.getCountInPage());
}

void MaterielMenuDamaChangeJob::menuDraw()
{
    if (!gTownMenu_MESSAGE.isOpen()) {
        drawJobChangeScreen(jobList_, jobCount_);
        menuItem_.drawActive();
    }
}

void MaterielMenuDamaChangeJob::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (cmn::g_cmnSoundManager.isPlaySound_ == 1) {
        cmn::g_cmnSoundManager.execSound();
        return;
    }
    if (mode_ == MODE_SOUND) {
        TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(MaterielMenuPlayerControl::getSingleton()->activeChara_));
        TextAPI::setMACRO0(0xd8, 0xa0000000, jobList_[navigator_.getIndex(menuItem_.active_)]);
        TextAPI::setMACRO1(0xd8, 0xa0000000, jobList_[navigator_.getIndex(menuItem_.active_)]);
        TextAPI::setMACRO2(0xd8, 0xa0000000, jobList_[navigator_.getIndex(menuItem_.active_)] + 200);
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xc), MaterielMenuMessage::getMessageNo(0xd));
        gTownMenu_MESSAGE.setMessageLastCursor(true);
        mode_ = MODE_RETURN;
        return;
    }
    if (gTownMenu_MESSAGE.isOpen() == true) {
        if (gTownMenu_MESSAGE.isMessageWAITPROG() == true) {
            cmn::g_cmnSoundManager.setPlaySound(3);
            mode_ = MODE_SOUND;
            return;
        }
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
        return;
    }
    navigator_.setup(1, 9, jobCount_);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
        control->activeItem_ = menuItem_.active_;
        control->activeItemPage_ = navigator_.getPageNo();
        if (result == 3) {
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x14));
            gTownMenu_MESSAGE.setMessageLastCursor(true);
            mode_ = MODE_RETURN;
        }
        if (result == 2) {
            TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(MaterielMenuPlayerControl::getSingleton()->activeChara_));
            TextAPI::setMACRO0(0xd8, 0xa0000000, jobList_[navigator_.getIndex(menuItem_.active_)]);
            TextAPI::setMACRO1(0xd8, 0xa0000000, jobList_[navigator_.getIndex(menuItem_.active_)]);
            TextAPI::setMACRO2(0xd8, 0xa0000000, jobList_[navigator_.getIndex(menuItem_.active_)] + 200);
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(5));
            gTownMenu_MESSAGE.setYesNo();
            mode_ = MODE_CHECK;
        }
        redraw_ = 1;
    }
}

void MaterielMenuDamaChangeJob::selectYes()
{
    switch (mode_) {
        case MODE_SELECT:
            break;
        case MODE_RETURN:
            close();
            gMaterielMenuDamaRoot.returned_ = 1;
            gMaterielMenuDamaRoot.open();
            break;
        case MODE_CHECK: {
            int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
            int job = jobList_[navigator_.getIndex(menuItem_.active_)];
            TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(chara));
            TextAPI::setMACRO0(0xd8, 0xa0000000, jobList_[navigator_.getIndex(menuItem_.active_)]);
            TextAPI::setMACRO1(0xd8, 0xa0000000, jobList_[navigator_.getIndex(menuItem_.active_)]);
            TextAPI::setMACRO2(0xd8, 0xa0000000, jobList_[navigator_.getIndex(menuItem_.active_)] + 200);
            gTownMenu_MESSAGE.openMessageForTALK();
            if (job == MenuStatusInfo::getPlayerJob(chara)) {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(6));
                mode_ = MODE_SELECT;
                return;
            }
            if (MenuStatusInfo::getPlayerJobLevel(chara, job) == 8) {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(7), MaterielMenuMessage::getMessageNo(8),
                    MaterielMenuMessage::getMessageNo(9));
                gTownMenu_MESSAGE.setYesNo();
                mode_ = MODE_MASTERED_CHECK;
                return;
            }
            changeJob();
            break;
        }
        case MODE_MASTERED_CHECK:
            changeJob();
            break;
        case MODE_SOUND:
            break;
        case MODE_END:
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuDamaChangeJob);
            break;
    }
}

void MaterielMenuDamaChangeJob::selectNo()
{
    switch (mode_) {
        case MODE_SELECT:
            break;
        case MODE_RETURN:
            gTownMenu_MESSAGE.close();
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x17));
            mode_ = MODE_END;
            break;
        case MODE_CHECK:
        case MODE_MASTERED_CHECK:
            mode_ = MODE_SELECT;
            break;
        case MODE_SOUND:
        case MODE_END:
            break;
    }
}

void MaterielMenuDamaChangeJob::changeJob()
{
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    int job = jobList_[navigator_.getIndex(menuItem_.active_)];
    TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(chara));
    TextAPI::setMACRO0(0xd8, 0xa0000000, job);
    TextAPI::setMACRO1(0xd8, 0xa0000000, job);
    TextAPI::setMACRO2(0xd8, 0xa0000000, job + 200);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xa));
    gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0xb));
    gTownMenu_MESSAGE.addMessageWAITKEY();
    MenuStatusInfo::setPlayerJob(chara, (DQ6_PLAYER_JOB)job);
}

}

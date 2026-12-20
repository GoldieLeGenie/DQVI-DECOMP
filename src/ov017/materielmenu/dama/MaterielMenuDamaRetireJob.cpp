#include "ov017/materielmenu/dama/MaterielMenuDamaRetireJob.hpp"
#include "ov017/materielmenu/dama/MaterielMenuDamaRoot.hpp"
#include "ov017/materielmenu/dama/MaterielMenuDamaSelectChara.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuDamaRetireJob::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    mode_ = MODE_CHECK;
    cmn::g_cmnSoundManager.initialize();
    TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(MaterielMenuPlayerControl::getSingleton()->activeChara_));
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xe));
    gTownMenu_MESSAGE.setYesNo();
}

void MaterielMenuDamaRetireJob::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (cmn::g_cmnSoundManager.isPlaySound_ == 1) {
        cmn::g_cmnSoundManager.execSound();
        return;
    }
    if (mode_ == MODE_SOUND) {
        gTownMenu_MESSAGE.close();
        TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(MaterielMenuPlayerControl::getSingleton()->activeChara_));
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x13));
        gTownMenu_MESSAGE.setMessageLastCursor(true);
        mode_ = MODE_RETIRED;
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
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            selectNo();
        }
    }
}

void MaterielMenuDamaRetireJob::selectYes()
{
    switch (mode_) {
        case MODE_CHECK: {
            int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
            TextAPI::setMACRO0(0x12, 0x50000000, MenuStatusInfo::getPlayerIndex(chara));
            if (MenuStatusInfo::getPlayerJob(chara) == JOB_NONE) {
                gTownMenu_MESSAGE.openMessageForTALK();
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xf));
                mode_ = MODE_NO_JOB;
                return;
            }
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x10), MaterielMenuMessage::getMessageNo(0x11));
            gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(0x12));
            gTownMenu_MESSAGE.addMessageWAITKEY();
            MenuStatusInfo::setPlayerJob(chara, JOB_NONE);
            break;
        }
        case MODE_NO_JOB:
            close();
            gMaterielMenuDamaSelectChara.open();
            break;
        case MODE_SOUND:
            break;
        case MODE_RETIRED:
            close();
            gMaterielMenuDamaRoot.returned_ = 1;
            gMaterielMenuDamaRoot.open();
            break;
        case MODE_END:
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuDamaRetireJob);
            break;
    }
}

void MaterielMenuDamaRetireJob::selectNo()
{
    switch (mode_) {
        case MODE_CHECK:
            close();
            gMaterielMenuDamaSelectChara.open();
            break;
        case MODE_RETIRED:
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0x17));
            mode_ = MODE_END;
            break;
    }
}

void MaterielMenuDamaRetireJob::menuDraw()
{
}

void MaterielMenuDamaRetireJob::menuExecute()
{
}

}

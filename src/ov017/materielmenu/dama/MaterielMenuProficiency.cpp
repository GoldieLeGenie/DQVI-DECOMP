#include "ov017/materielmenu/dama/MaterielMenuProficiency.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

namespace menu {

void MaterielMenuProficiency::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    int mes = MaterielMenuMessage::getMessageNo(1);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(mes);
    gTownMenu_MESSAGE.setYesNo();
    mode_ = MODE_ASK;
    cmn::PartyTalk::getSingleton().resetPreMessage();
    cmn::PartyTalk::getSingleton().setPreMessageNo(mes);
    g_GlobalFlag.remove(0x323);
}

void MaterielMenuProficiency::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
    if (!gTownMenu_MESSAGE.isOpen()) {
        return;
    }
    int stat = gTownMenu_MESSAGE.stat_;
    if (stat == MENUBASE_STAT_OK) {
        gTownMenu_MESSAGE.close();
        if (mode_ == MODE_ASK) {
            int found = 0;
            int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(2));
            for (int i = 0; i < count; i++) {
                int job = MenuStatusInfo::getPlayerJob(i);
                if (job != JOB_NONE) {
                    found = 1;
                    TextAPI::setMACRO0(6, 0x50000000, MenuStatusInfo::getPlayerIndex(i));
                    TextAPI::setMACRO0(0xd8, 0xa0000000, job);
                    TextAPI::setMACRO1(0xd8, 0xa0000000, job);
                    TextAPI::setMACRO2(0xd8, 0xa0000000, job + 200);
                    if (status::PartyStatusUtility::isApathy() == 1) {
                        TextAPI::setMACRO0(0xd9, 0xf0000000, 0);
                    } else {
                        TextAPI::setMACRO0(0xd9, 0xf0000000, MenuStatusInfo::getPlayerJobLevelNextCount(i));
                    }
                    if (MenuStatusInfo::getPlayerJobLevel(i) == 8) {
                        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(3));
                    } else {
                        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(4));
                    }
                }
            }
            if (found == 0) {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(6));
            } else {
                gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(7));
            }
            mode_ = MODE_END;
        } else if (mode_ == MODE_END) {
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuProficiency);
        }
    } else if (stat == MENUBASE_STAT_CANCEL) {
        gTownMenu_MESSAGE.close();
        gTownMenu_MESSAGE.openMessageForTALK();
        gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(5));
        mode_ = MODE_END;
        g_GlobalFlag.set(0x323);
    }
}

void MaterielMenuProficiency::menuDraw()
{
}

void MaterielMenuProficiency::menuExecute()
{
}

}

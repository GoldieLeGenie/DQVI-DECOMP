#pragma ipa file
#include "ov013/materielmenu/MaterielMenu_PokerEnter.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/Global.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "ov001/town/TownPlayerManager.hpp"

#pragma thumb on


inline void MaterielMenu_PokerEnter::menuExecute()
{
}

inline void MaterielMenu_PokerEnter::menuDraw()
{
}

void MaterielMenu_PokerEnter::menuSetup()
{
    menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessage(menu::MaterielMenuMessage::getMessageNo(1));
    gTownMenu_MESSAGE.setYesNo();
    answer_ = 1;
}

void MaterielMenu_PokerEnter::menuUpdate()
{
    if (gTownMenu_MESSAGE.isOpen()) {
        menu::MenuStatusInfo::setMode(menu::MenuStatusInfo::PLAYER_MODE);
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            if (answer_ == 1) {
                close();
                twn::TownPlayerManager::getSingleton().setLock(true);
                cmn::g_cmnPartyInfo.prevLocation_ = true;
                g_Global.setMinigame(0);
                g_Global.startCasino();
            } else {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_PokerEnter);
            }
        } else if (stat == MENUBASE_STAT_CANCEL) {
            answer_ = 0;
            gTownMenu_MESSAGE.close();
            gTownMenu_MESSAGE.openMessageForTALK();
            gTownMenu_MESSAGE.addMessage(menu::MaterielMenuMessage::getMessageNo(2));
        }
    }
}

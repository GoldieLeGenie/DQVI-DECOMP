#pragma ipa file
#include "main/menu/MaterielMenu_SlotEnter.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/SlotMessage.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/text/TextAPI.hpp"
#include "ov001/town/TownPlayerManager.hpp"

#pragma thumb on
#include "main/menu/MaterielMenuWindowManager.hpp"

inline void menu::MaterielMenu_SlotEnter::menuDraw()
{
}

inline void menu::MaterielMenu_SlotEnter::menuExecute()
{
}

inline menu::MenuBase::MENUBASE_STAT menu::MenuBase::getStat()
{
    return stat_;
}

int menu::MaterielMenu_SlotEnter::machineSelect_;

void menu::MaterielMenu_SlotEnter::menuSetup()
{
    enableFlag_ = true;
    slotType_ = machineSelect_;
}

void menu::MaterielMenu_SlotEnter::setSlotType(int type)
{
    machineSelect_ = type;
    slotType_ = type;
}

void menu::MaterielMenu_SlotEnter::menuUpdate()
{
    enableUpdate();
}

void menu::MaterielMenu_SlotEnter::enableUpdate()
{
    if (gTownMenu_MESSAGE.isOpen()) {
        MENUBASE_STAT stat = gTownMenu_MESSAGE.getStat();
        if (stat == MENUBASE_STAT_OK) {
            gTownMenu_MESSAGE.close();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_SlotEnter);
            twn::TownPlayerManager::getSingleton().setLock(true);
            cmn::g_cmnPartyInfo.prevLocation_ = true;
            g_Global.setMinigame(getGameCost());
            g_Global.setGameStatus(machineSelect_);
            g_Global.startCasino();
        } else if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenu_SlotEnter);
        }
    } else {
        gTownMenu_MESSAGE.openMessageForMENU();
        TextAPI::setMACRO0(0x6b, 0xf0000000, getGameCost());
        gTownMenu_MESSAGE.addMessage(((dq6::level::SlotMessage*)dq6::level::SlotMessage::binary_.getRecord(1, dq6::level::SlotMessage::addr_, dq6::level::SlotMessage::filename_, dq6::level::SlotMessage::loadSwitch_))->message);
        gTownMenu_MESSAGE.setYesNo();
    }
}

int menu::MaterielMenu_SlotEnter::getGameCost()
{
    int coin;
    if (machineSelect_ < 5 || machineSelect_ > 9) {
        coin = 1;
    } else if (machineSelect_ < 9) {
        coin = 10;
    } else {
        coin = 100;
    }
    if (machineSelect_ == 0) {
        coin = 100;
    }
    return coin;
}

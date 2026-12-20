#include "ov012/materielmenu/MaterielMenuPokerBetcoin.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "ov012/casino/CasinoPokerDraw.hpp"
#include "ov012/casino/PokerManager.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"

namespace menu {
    extern MenuBase gMaterielMenuPokerChangecard;
}

THUMB void menu::MaterielMenuPokerBetcoin::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, MenuItem::CURSORTYPE_NONE);
    menuItem_.active_ = 0;
    messageMode_ = 0;
    blinkCount_ = 0;
    blink_ = 0;
    casino::CasinoPokerDraw::getSingleton()->setPoolPosition();
    casino::PokerManager* manager = casino::PokerManager::getSingleton();
    manager->pokerTable_ = status::g_MenuStatusWork.slotIndex_;
    manager->winningCombination_ = 0;
    int bet = manager->betCoin_;
    if (bet > MenuStatusInfo::getCoin()) {
        manager->betCoin_ = MenuStatusInfo::getCoin();
    }
}

THUMB void menu::MaterielMenuPokerBetcoin::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_POKER_BET_COIN(&menuItem_, menuItem_.active_);
}

THUMB void menu::MaterielMenuPokerBetcoin::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    int bet = casino::PokerManager::getSingleton()->betCoin_;
    int coin = MenuStatusInfo::getCoin();
    if (coin < bet) {
        bet = coin;
    }
    drawPokerBetCoinScreen(coin - bet, bet, blink_);
}

THUMB void menu::MaterielMenuPokerBetcoin::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (updateBetInput() != 1) {
        updateMessage();
    }
}

THUMB int menu::MaterielMenuPokerBetcoin::updateBetInput()
{
    if (messageMode_ == 0) {
        signed char mode;
        if (MenuStatusInfo::getCoin() == 0) {
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(3));
            mode = 4;
        } else {
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessageNOWAIT(MaterielMenuMessage::getMessageNo(4));
            gTownMenu_MESSAGE.addMessageWAITKEY();
            mode = 2;
        }
        messageMode_ = mode;
        return 1;
    }
    if (!gTownMenu_MESSAGE.isOpen() || !gTownMenu_MESSAGE.isMessageWAITPROG()) {
        return 0;
    }
    updateBlink();
    navigator_.setup(1, 1, 1);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        casino::PokerManager* manager = casino::PokerManager::getSingleton();
        signed char bet = manager->betCoin_;
        switch (result) {
        case 4:
            if (bet == MenuStatusInfo::getCoin() || bet == 10) {
                manager->betCoin_ = bet;
                gTownMenu_MESSAGE.close();
                gTownMenu_MESSAGE.clearMessageWAITPROG();
                close();
                gMaterielMenuPokerChangecard.open();
            } else {
                bet++;
                SoundManager::playSe(0x154, 0);
            }
            break;
        case 5:
            if (bet > 0) {
                bet--;
                SoundManager::playSe(0x154, 0);
            }
            break;
        case 2:
            if (bet != 0) {
                manager->betCoin_ = bet;
                gTownMenu_MESSAGE.close();
                gTownMenu_MESSAGE.clearMessageWAITPROG();
                close();
                gMaterielMenuPokerChangecard.open();
            }
            break;
        case 3:
            gTownMenu_MESSAGE.close();
            gTownMenu_MESSAGE.clearMessageWAITPROG();
            gTownMenu_MESSAGE.openMessageForMENU();
            gTownMenu_MESSAGE.addMessage(MaterielMenuMessage::getMessageNo(0xf));
            gTownMenu_MESSAGE.setYesNo();
            messageMode_ = 3;
            blinkCount_ = 0;
            bet = 0;
            break;
        }
        manager->betCoin_ = bet;
        redraw_ = 1;
    }
    return 1;
}

THUMB void menu::MaterielMenuPokerBetcoin::updateMessage()
{
    int stat = gTownMenu_MESSAGE.stat_;
    if (stat == MENUBASE_STAT_OK) {
        if (messageMode_ == 4) {
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuPokerBetcoin);
        }
        if (messageMode_ == 3) {
            messageMode_ = 0;
        }
    } else if (stat == MENUBASE_STAT_CANCEL) {
        gTownMenu_MESSAGE.close();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuPokerBetcoin);
    }
}

THUMB void menu::MaterielMenuPokerBetcoin::updateBlink()
{
    if (blinkCount_ > 30) {
        blinkCount_ = 0;
        blink_ = 1;
        redraw_ = 1;
        return;
    }
    if (blinkCount_ == 10) {
        blink_ = 0;
        redraw_ = 1;
    }
    blinkCount_++;
}

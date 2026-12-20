#include "ov012/materielmenu/MaterielMenuPokerChangecard.hpp"
#include "ov012/materielmenu/MaterielMenuPokerBetcoin.hpp"
#include "main/cmn/CommonSoundManager.hpp"
#include "main/dss/Pad.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/text/TextAPI.hpp"
#include "ov012/casino/CasinoPokerDraw.hpp"
#include "ov012/casino/PokerAction.hpp"
#include "ov012/casino/PokerManager.hpp"
#include "ov013/materielmenu/MaterielMenuMessage.hpp"
#include "ov019/materielmenu/MenuTemplate_materiel.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"

void drawPokerChangeCardScreen(int mode, int coin, int bet, int win);

namespace menu {
    extern MenuBase gMaterielMenuPokerHighAndLow;
    extern MenuBase gMaterielMenuPokerSelectcard;
}

inline int cmn::CommonSoundManager::isPlaySound()
{
    return isPlaySound_;
}

THUMB void menu::MaterielMenuPokerChangecard::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD, MenuItem::CURSORTYPE_ACTIVE);
    dealItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD, MenuItem::CURSORTYPE_NONE);
    menuItem_.active_ = 0;
    dealItem_.active_ = 0;
    navigator_.setupBase();
    dealNavigator_.setupBase();
    casino::PokerManager* manager = casino::PokerManager::getSingleton();
    casino::PokerAction* action = casino::PokerAction::getSingleton();
    gameMode_ = 0;
    animation_ = 1;
    isWin_ = 0;
    isPlaySound_ = 0;
    cardPosition_ = 0;
    betCoin_ = manager->betCoin_;
    getCoin_ = 0;
    haveCoin_ = MenuStatusInfo::getCoin() - betCoin_;
    action->initialize();
    action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)3, 0);
    action->setDoubleupFlag(false);
    manager->dealCard(-1);
    for (int i = 0; i < 5; i++) {
        manager->gameCard_[i].change_ = 0;
    }
    cmn::g_cmnSoundManager.initialize();
}

THUMB void menu::MaterielMenuPokerChangecard::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_POKER_SELECT_CARD(&menuItem_, menuItem_.active_);
    MenuTemplate_materiel::MATERIEL_POKER_SELECT_DEAL(&dealItem_, dealItem_.active_);
}

THUMB void menu::MaterielMenuPokerChangecard::menuDraw()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    int draw = 0;
    if (isPlaySound_ == 0) {
        if (animation_ == 0) {
            if (gameMode_ != 3 || gameMode_ != 4) {
                draw = 1;
                menuItem_.drawActive();
                dealItem_.drawActive();
            }
        } else {
            updateAnimation();
        }
    }
    int coin = betCoin_;
    if (isWin_ == 1) {
        coin = getCoin_;
    }
    drawPokerChangeCardScreen(draw, haveCoin_, coin, isWin_);
}

THUMB void menu::MaterielMenuPokerChangecard::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (cmn::g_cmnSoundManager.isPlaySound() == true) {
        cmn::g_cmnSoundManager.execSound();
        return;
    }
    isPlaySound_ = 0;
    if (isWin_ == 1 && animation_ == 0) {
        updateWinningCardEffect();
    }
    if (animation_ == 1 || animation_ == 2) {
        return;
    }
    if (!messageUpdata()) {
        menuUpdata();
    }
}

THUMB bool menu::MaterielMenuPokerChangecard::messageUpdata()
{
    if (gTownMenu_MESSAGE.isOpen()) {
        if (gameMode_ == 6) {
            countUpWinCoin();
            return true;
        }
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            selectYes();
        } else if (stat == MENUBASE_STAT_CANCEL) {
            selectNo();
        }
        return true;
    }
    if (gameMode_ == 0) {
        showMessage(5, 0);
        gameMode_ = 1;
    }
    if ((gameMode_ == 2 && animation_ == 2) || animation_ == 4) {
        return true;
    }
    if (animation_ == 5 || animation_ == 6) {
        return true;
    }
    if (gameMode_ == 2 && animation_ == 3) {
        casino::PokerManager* manager = casino::PokerManager::getSingleton();
        int combination = manager->judgementCombination();
        if (combination == 0) {
            isWin_ = 0;
            showMessage(0xe, 0xf);
            gTownMenu_MESSAGE.setYesNo();
            gameMode_ = 4;
            MenuStatusInfo::setCoin(haveCoin_);
            manager->betCoin_ = betCoin_;
            getCoin_ = 0;
        } else {
            isWin_ = 1;
            getCoin_ = betCoin_ * manager->getMultiple();
            if (haveCoin_ + getCoin_ > 9999999) {
                getCoin_ = 9999999 - haveCoin_;
            }
            if (haveCoin_ + getCoin_ * 2 > 9999999) {
                TextAPI::setMACRO0(0x45, 0xf0000000, 9999999 - haveCoin_);
            } else {
                TextAPI::setMACRO0(0x45, 0xf0000000, getCoin_ * 2);
            }
            TextAPI::setMACRO0(0x84, 0x10000000, getPokerHandText(combination));
            TextAPI::setMACRO0(0x48, 0xf0000000, getCoin_);
            TextAPI::setMACRO0(0x2e, 0xf0000000, 1);
            showMessage(6, 7);
            gTownMenu_MESSAGE.setYesNo();
            gameMode_ = 3;
            manager->getCoin_ = getCoin_;
        }
        animation_ = 0;
        return true;
    }
    return false;
}

THUMB void menu::MaterielMenuPokerChangecard::menuUpdata()
{
    navigator_.setup(5, 1, 5);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (gameMode_ == 1 && result != 0) {
        if (result == 4 || result == 5) {
            cardPosition_ = menuItem_.active_;
            menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD, MenuItem::CURSORTYPE_NONE);
            dealItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD, MenuItem::CURSORTYPE_ACTIVE);
            dealItem_.result_ = 0;
            dealItem_.lastresult_ = 0;
            gameMode_ = 2;
        } else if (result == 2) {
            int active = menuItem_.active_;
            casino::PokerManager* manager = casino::PokerManager::getSingleton();
            manager->gameCard_[active].change_ = manager->gameCard_[active].change_ == 0 ? 1 : 0;
        }
        redraw_ = 1;
        return;
    }
    dealNavigator_.setup(1, 1, 1);
    result = MenuUpdate_Assist::menuSelect(dealItem_, dealNavigator_);
    if (gameMode_ == 2 && result != 0) {
        if (result == 4 || result == 5) {
            menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD, MenuItem::CURSORTYPE_ACTIVE);
            dealItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD, MenuItem::CURSORTYPE_NONE);
            menuItem_.active_ = cardPosition_;
            menuItem_.result_ = 0;
            menuItem_.lastresult_ = 0;
            gameMode_ = 1;
        } else if (result == 2) {
            dealItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD, MenuItem::CURSORTYPE_NONE);
            changeCard();
        }
        redraw_ = 1;
    }
}

THUMB void menu::MaterielMenuPokerChangecard::changeCard()
{
    casino::PokerManager* manager = casino::PokerManager::getSingleton();
    for (int i = 0; i < 5; i++) {
        if (manager->gameCard_[i].change_ == 0) {
            manager->dealCard(i);
        }
    }
    animation_ = 2;
    casino::PokerAction::getSingleton()->setCardAction((casino::PokerAction::POKER_GAME_ACTION)1, 0);
}

THUMB void menu::MaterielMenuPokerChangecard::updateAnimation()
{
    casino::PokerAction* action = casino::PokerAction::getSingleton();
    if (action->isEnd_ == 1) {
        switch (animation_) {
        case 0:
            break;
        case 1:
            animation_ = 0;
            if (casino::PokerManager::getSingleton()->judgementCombination() != 0) {
                getCoin_ = betCoin_ * casino::PokerManager::getSingleton()->getMultiple();
                cmn::g_cmnSoundManager.setPlaySound(5);
                isPlaySound_ = 1;
                isWin_ = 1;
                return;
            }
            showMessage(5, 0);
            gameMode_ = 1;
            break;
        case 2:
            animation_ = 3;
            if (casino::PokerManager::getSingleton()->judgementCombination() != 0) {
                setSoundNo();
            }
            action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)5, 0);
            break;
        case 3:
            break;
        case 4:
            close();
            gMaterielMenuPokerBetcoin.open();
            break;
        case 5:
            if (casino::PokerManager::getSingleton()->pokerTable_ == 1) {
                close();
                gMaterielMenuPokerSelectcard.open();
                break;
            }
            animation_ = 6;
            action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)8, 0);
            break;
        case 6:
            close();
            gMaterielMenuPokerHighAndLow.open();
            break;
        }
    } else {
        action->execute();
    }
}

THUMB void menu::MaterielMenuPokerChangecard::setSoundNo()
{
    isPlaySound_ = 1;
    int coin = betCoin_ * casino::PokerManager::getSingleton()->getMultiple();
    int no = 5;
    if (coin >= 5000) {
        no = 7;
    } else if (coin >= 500) {
        no = 6;
    }
    cmn::g_cmnSoundManager.setPlaySound(no);
}

THUMB void menu::MaterielMenuPokerChangecard::updateWinningCardEffect()
{
    if (effectCount_ > 0x5a) {
        for (int i = 0; i < 5; i++) {
            if (casino::PokerManager::getSingleton()->gameCard_[i].combination_ == 1) {
                casino::CasinoPokerDraw::getSingleton()->card[i].setEffect();
            }
        }
        effectCount_ = 0;
        return;
    }
    effectCount_++;
}

THUMB void menu::MaterielMenuPokerChangecard::countUpWinCoin()
{
    SoundManager::playSe(0x154, 0);
    if ((dss::g_Pad.edge() & 1) || (dss::g_Pad.edge() & 0x400)) {
        MenuStatusInfo::setCoin(getCoin_ + MenuStatusInfo::getCoin());
        getCoin_ = 0;
        haveCoin_ = MenuStatusInfo::getCoin();
        gameMode_ = 8;
        redraw_ = 1;
    } else if (getCoin_ > 0) {
        if (getCoin_ == 1) {
            haveCoin_ += 1;
            getCoin_ = 0;
        } else {
            haveCoin_ += 2;
            getCoin_ -= 2;
        }
        redraw_ = 1;
    } else {
        gameMode_ = 8;
    }
    MenuStatusInfo::setCoin(haveCoin_);
}

THUMB void menu::MaterielMenuPokerChangecard::selectYes()
{
    if (gameMode_ != 5) {
        gTownMenu_MESSAGE.close();
    }
    switch (gameMode_) {
    case 0:
    case 1:
    case 2:
    case 6:
        break;
    case 5:
        gameMode_ = 6;
        break;
    case 3:
        animation_ = 5;
        break;
    case 4:
        animation_ = 4;
        redraw_ = 1;
        break;
    case 8:
        showMessage(0xf, 0);
        gTownMenu_MESSAGE.setYesNo();
        betCoin_ = 0;
        getCoin_ = 0;
        isWin_ = 0;
        casino::PokerManager::getSingleton()->winningCombination_ = 0;
        gameMode_ = 4;
        redraw_ = 1;
        break;
    case 7:
        gameMode_ = 3;
        if (getCoin_ + MenuStatusInfo::getCoin() - betCoin_ > 9999999) {
            getCoin_ = 9999999 - MenuStatusInfo::getCoin();
        }
        int coin = getCoin_;
        casino::PokerManager::getSingleton()->getCoin_ = coin;
        TextAPI::setMACRO0(0x45, 0xf0000000, getCoin_ * 2);
        TextAPI::setMACRO0(0x2e, 0xf0000000, 1);
        showMessage(7, 0);
        gTownMenu_MESSAGE.setYesNo();
        break;
    }
}

THUMB void menu::MaterielMenuPokerChangecard::selectNo()
{
    gTownMenu_MESSAGE.close();
    if (gameMode_ == 3 || gameMode_ == 7) {
        TextAPI::setMACRO0(0x48, 0xf0000000, getCoin_);
        showMessage(0xd, 0);
        gameMode_ = 5;
        if (haveCoin_ + getCoin_ >= 9999999) {
            betCoin_ = 0;
        }
    } else if (gameMode_ == 4) {
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuPokerChangecard);
    }
}

THUMB void menu::MaterielMenuPokerChangecard::showMessage(int message, int message2)
{
    int mes1 = MaterielMenuMessage::getMessageNo(message);
    int mes2 = MaterielMenuMessage::getMessageNo(message2);
    gTownMenu_MESSAGE.openMessageForMENU();
    gTownMenu_MESSAGE.addMessage(mes1);
    if (mes2 != 0) {
        gTownMenu_MESSAGE.addMessage(mes2);
    }
}

#include "ov012/materielmenu/MaterielMenuPokerSelectcard.hpp"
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

// ov013 poker window parts
void drawPokerSelectCards();
void drawPokerCoinWindow(int coin, int bet, int flag, int type);
void drawPokerPayTable();

inline int cmn::CommonSoundManager::isPlaySound()
{
    return isPlaySound_;
}

inline void menu::MaterielMenuPokerSelectcard::decideCard()
{
    gameMode_ = 4;
    animation_ = 2;
    casino::PokerAction::getSingleton()->setCardAction((casino::PokerAction::POKER_GAME_ACTION)10, 0);
    int index = select_ - 1;
    casino::PokerManager::getSingleton()->selectCard_.selectIndex_ = index;
    int type;
    int no;
    for (int i = 1; i < 5; i++) {
        type = casino::PokerManager::getSingleton()->getSelectCardType(i);
        no = 0;
        if (type != casino::TYPE_JOKER) {
            no = casino::PokerManager::getSingleton()->getSelectCardNo(i);
        }
        casino::CasinoPokerDraw::getSingleton()->setCardTexture(i, type, no);
    }
    redraw_ = 1;
}

THUMB void menu::MaterielMenuPokerSelectcard::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 1;
    casino::PokerManager* manager = casino::PokerManager::getSingleton();
    select_ = menuItem_.active_;
    doubleupCount_ = 0;
    waitCount_ = 0;
    int bet = manager->betCoin_;
    getCoin_ = bet * manager->getMultiple();
    bet = manager->betCoin_;
    haveCoin_ = MenuStatusInfo::getCoin() - bet;
    if (getCoin_ + haveCoin_ > 9999999) {
        getCoin_ = 9999999 - haveCoin_;
    }
    gameMode_ = 0;
    win_ = 0;
    for (int i = 0; i < 5; i++) {
        cardFlags_[i] = 1;
    }
    animation_ = 1;
    manager->selectCard_.setupDoubleup();
    startDoubleup();
    casino::PokerAction::getSingleton()->setCardAction((casino::PokerAction::POKER_GAME_ACTION)2, 0);
    casino::PokerAction::getSingleton()->setDoubleupFlag(true);
}

THUMB void menu::MaterielMenuPokerSelectcard::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_POKER_SELECT_CARD(&menuItem_, select_);
}

THUMB void menu::MaterielMenuPokerSelectcard::menuDraw()
{
    if (isPlaySound_ == 0) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        switch (animation_) {
        case 1:
            pokerOpenCard(true);
            break;
        case 2:
            pokerOpenCard(false);
            break;
        case 3:
            pokerReverseCard();
            break;
        case 0:
            if (waitCount_ == 0) {
                drawPokerSelectCards();
                menuItem_.drawActive();
            }
            break;
        }
        drawPokerCoinWindow(haveCoin_, getCoin_, win_, 0);
        drawPokerPayTable();
    }
}

THUMB void menu::MaterielMenuPokerSelectcard::menuUpdate()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    if (cmn::g_cmnSoundManager.isPlaySound() == true) {
        cmn::g_cmnSoundManager.execSound();
        return;
    }
    isPlaySound_ = 0;
    if (!messageUpdate()) {
        statusUpdate();
    }
}

THUMB bool menu::MaterielMenuPokerSelectcard::messageUpdate()
{
    if (gTownMenu_MESSAGE.isOpen()) {
        if (gameMode_ == 7) {
            SoundManager::playSe(0x154, 0);
            if ((dss::g_Pad.edge() & 1) || (dss::g_Pad.edge() & 0x400)) {
                MenuStatusInfo::setCoin(getCoin_ + MenuStatusInfo::getCoin());
                getCoin_ = 0;
                haveCoin_ = MenuStatusInfo::getCoin();
                redraw_ = 1;
                if (haveCoin_ == 9999999) {
                    MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuPokerSelectcard);
                    return true;
                }
                gameMode_ = 8;
            } else if (getCoin_ > 0) {
                if (getCoin_ == 1) {
                    MenuStatusInfo::setCoin(MenuStatusInfo::getCoin() + 1);
                    getCoin_ = 0;
                } else {
                    MenuStatusInfo::setCoin(MenuStatusInfo::getCoin() + 2);
                    getCoin_ -= 2;
                }
                haveCoin_ = MenuStatusInfo::getCoin();
                redraw_ = 1;
            } else {
                if (haveCoin_ == 9999999) {
                    MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuPokerSelectcard);
                    return true;
                }
                gameMode_ = 8;
            }
            return true;
        }
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            if (gameMode_ == 6) {
                gameMode_ = 7;
                return true;
            }
            gTownMenu_MESSAGE.close();
            switch (gameMode_) {
            case 0:
                gameMode_ = 1;
                break;
            case 2:
                animation_ = 3;
                gameMode_ = 0;
                casino::PokerAction::getSingleton()->setCardAction((casino::PokerAction::POKER_GAME_ACTION)5, 0);
                break;
            case 3:
                animation_ = 3;
                casino::PokerAction::getSingleton()->setCardAction((casino::PokerAction::POKER_GAME_ACTION)5, 0);
                break;
            case 8:
                showMessage(0xf, 0);
                gTownMenu_MESSAGE.setYesNo();
                gameMode_ = 3;
                redraw_ = 1;
                break;
            case 1:
            case 4:
            case 5:
            case 6:
            case 7:
                break;
            }
            return false;
        }
        if (stat == MENUBASE_STAT_CANCEL) {
            if (gameMode_ == 6) {
                gameMode_ = 7;
                return true;
            }
            gTownMenu_MESSAGE.close();
            if (gameMode_ == 3) {
                MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuPokerSelectcard);
            } else if (gameMode_ == 2) {
                TextAPI::setMACRO0(0x48, 0xf0000000, getCoin_);
                showMessage(0xd, 0);
                gameMode_ = 6;
                win_ = 1;
                int bet = casino::PokerManager::getSingleton()->betCoin_;
                MenuStatusInfo::setCoin(MenuStatusInfo::getCoin() - bet);
            }
        }
        return true;
    }
    if (gameMode_ == 5) {
        doubleupUpdate();
    }
    return false;
}

THUMB void menu::MaterielMenuPokerSelectcard::statusUpdate()
{
    switch (gameMode_) {
    case 8:
        close();
        gMaterielMenuPokerBetcoin.open();
        return;
    case 1: {
        if (waitCount_ != 0) {
            if (waitCount_ < 10) {
                waitCount_++;
                return;
            }
            menuItem_.active_ = 4;
            select_ = 4;
            decideCard();
            return;
        }
        navigator_.setup(4, 1, 4);
        int active = menuItem_.active_;
        int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
        if (result == 0) {
            return;
        }
        if (result == 2) {
            decideCard();
            return;
        }
        if (menuItem_.active_ == 0) {
            if (active == 1) {
                select_ = 4;
            } else {
                select_ = 1;
            }
        } else {
            select_ = menuItem_.active_;
        }
        redraw_ = 1;
        break;
    }
    }
}

THUMB void menu::MaterielMenuPokerSelectcard::doubleupUpdate()
{
    casino::PokerManager* manager = casino::PokerManager::getSingleton();
    switch (casino::PokerManager::getSingleton()->selectCard_.getResult()) {
    case casino::DOUBLEUP_WIN: {
        doubleupCount_++;
        getCoin_ = getCoin_ * 2;
        int bet = manager->betCoin_;
        int coin = MenuStatusInfo::getCoin() - bet;
        win_ = 1;
        if (coin + getCoin_ >= 9999999) {
            getCoin_ = 9999999 - haveCoin_;
            TextAPI::setMACRO0(0x48, 0xf0000000, getCoin_);
            showMessage(0xa, 0xc);
            gTownMenu_MESSAGE.setYesNo();
        } else {
            TextAPI::setMACRO0(0x48, 0xf0000000, getCoin_);
            TextAPI::setMACRO0(0x45, 0xf0000000, getCoin_ * 2);
            TextAPI::setMACRO0(0x2e, 0xf0000000, doubleupCount_ + 1);
            showMessage(0xa, 7);
            gTownMenu_MESSAGE.setYesNo();
            menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD, MenuItem::CURSORTYPE_NONE);
        }
        gameMode_ = 2;
        manager->getCoin_ = getCoin_;
        break;
    }
    case casino::DOUBLEUP_LOSE: {
        int bet = manager->betCoin_;
        MenuStatusInfo::setCoin(MenuStatusInfo::getCoin() - bet);
        getCoin_ = 0;
        doubleupCount_ = 0;
        manager->betCoin_ = bet;
        showMessage(0xe, 0xf);
        gTownMenu_MESSAGE.setYesNo();
        gameMode_ = 3;
        win_ = 0;
        menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD, MenuItem::CURSORTYPE_NONE);
        break;
    }
    case casino::DOUBLEUP_DRAW:
        doubleupCount_++;
        showMessage(0xb, 0);
        gameMode_ = 2;
        break;
    }
}

THUMB int menu::MaterielMenuPokerSelectcard::startDoubleup()
{
    casino::PokerManager* manager = casino::PokerManager::getSingleton();
    casino::CasinoPokerDraw* draw = casino::CasinoPokerDraw::getSingleton();
    int type = manager->getSelectCardType(0);
    if (type != casino::TYPE_JOKER) {
        draw->setCardTexture(0, type, manager->getSelectCardNo(0));
        for (int i = 1; i < 5; i++) {
            draw->setCardReverse(i);
        }
        return 1;
    }
    draw->setCardTexture(0, casino::TYPE_JOKER, 0);
    for (int i = 1; i < 5; i++) {
        int cardType = manager->getSelectCardType(i);
        draw->setCardTexture(i, cardType, manager->getSelectCardNo(i));
    }
    return 1;
}

THUMB void menu::MaterielMenuPokerSelectcard::showMessage(int message, int message2)
{
    int mes1 = MaterielMenuMessage::getMessageNo(message);
    int mes2 = MaterielMenuMessage::getMessageNo(message2);
    gTownMenu_MESSAGE.openMessageForMENU();
    gTownMenu_MESSAGE.addMessage(mes1);
    if (mes2 != 0) {
        gTownMenu_MESSAGE.addMessage(mes2);
    }
}

THUMB void menu::MaterielMenuPokerSelectcard::pokerOpenCard(bool flag)
{
    casino::PokerAction* action = casino::PokerAction::getSingleton();
    if (action->isEnd_ == 1) {
        if (flag == true) {
            animation_ = 0;
            if (casino::PokerManager::getSingleton()->getSelectCardType(0) == casino::TYPE_JOKER) {
                gameMode_ = 1;
                waitCount_++;
                return;
            }
            showMessage(8, 0);
            return;
        }
        animation_ = 0;
        if (casino::PokerManager::getSingleton()->selectCard_.getResult() == casino::DOUBLEUP_WIN) {
            setSoundNo();
            gameMode_ = 5;
            return;
        }
        doubleupUpdate();
        return;
    }
    action->execute();
}

THUMB void menu::MaterielMenuPokerSelectcard::pokerReverseCard()
{
    casino::PokerAction* action = casino::PokerAction::getSingleton();
    if (action->isEnd_ == 1) {
        if (gameMode_ == 3) {
            close();
            gMaterielMenuPokerBetcoin.open();
            return;
        }
        animation_ = 1;
        action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)2, 0);
        casino::PokerManager::getSingleton()->selectCard_.setupDoubleup();
        win_ = 0;
        if (startDoubleup()) {
            menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD, MenuItem::CURSORTYPE_ACTIVE);
            select_ = 1;
        }
        return;
    }
    action->execute();
}

THUMB void menu::MaterielMenuPokerSelectcard::setSoundNo()
{
    isPlaySound_ = 1;
    int coin = getCoin_ * 2;
    int no = 5;
    if (coin >= 5000) {
        no = 7;
    } else if (coin > 500) {
        no = 6;
    }
    cmn::g_cmnSoundManager.setPlaySound(no);
}

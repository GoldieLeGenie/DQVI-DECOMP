#include "ov012/materielmenu/MaterielMenu_POKER_HIGHANDLOW.hpp"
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
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"

inline int cmn::CommonSoundManager::isPlaySound()
{
    return isPlaySound_;
}

inline dss::Fix32Vector3 casino::CasinoPokerDraw::getCardPosition(int cardIndex)
{
    return card[cardIndex].getPosition();
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::menuSetup()
{
    MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    menuItem_.setup(MenuItem::MENUITEM_TYPE_TOUCH_PAD, MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = 0;
    navigator_.setupBase();
    casino::PokerManager* manager = casino::PokerManager::getSingleton();
    manager->highAndLow_.startHighAndLow();
    gameMode_ = 0;
    doubleupCount_ = 0;
    getCoin_ = manager->getCoin_;
    int bet = manager->betCoin_;
    haveCoin_ = MenuStatusInfo::getCoin() - bet;
    win_ = 0;
    isPlaySound_ = 0;
    animation_ = 1;
    casino::CasinoPokerDraw::getSingleton()->setHighLowPosition();
    casino::PokerAction::getSingleton()->setCardAction((casino::PokerAction::POKER_GAME_ACTION)8, 0);
    casino::PokerAction::getSingleton()->setDoubleupFlag(true);
    cmn::g_cmnSoundManager.initialize();
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_POKER_HI_AND_LOW(&menuItem_, menuItem_.active_);
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::menuDraw()
{
    if (isPlaySound_ == 0) {
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
        drawPokerHighLowScreen(gameMode_, haveCoin_, getCoin_, win_);
        if (gameMode_ == 1) {
            menuItem_.drawActive();
        }
        switch (animation_) {
        case 2:
            actionSwing();
            break;
        case 3:
            actionMove();
            break;
        case 1:
            actionFade();
            break;
        }
    }
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::menuUpdate()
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

THUMB bool menu::MaterielMenu_POKER_HIGHANDLOW::messageUpdate()
{
    if (animation_ != 0) {
        return true;
    }
    if (gTownMenu_MESSAGE.isOpen()) {
        if (gameMode_ == 8) {
            getCoinAction();
            return true;
        }
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            if (gameMode_ != 7) {
                gTownMenu_MESSAGE.close();
            }
            selectYes();
        } else if (stat == MENUBASE_STAT_CANCEL) {
            gTownMenu_MESSAGE.close();
            selectNo();
        }
        return true;
    }
    if (gameMode_ == 0) {
        showMessage(9, 0);
        return true;
    }
    if (gameMode_ == 0xb) {
        doubleupCount_++;
        getCoin_ = getCoin_ * 2;
        int coin = getCoin_;
        casino::PokerManager::getSingleton()->getCoin_ = coin;
        win_ = 1;
        if (haveCoin_ + getCoin_ >= 9999999) {
            getCoin_ = 9999999 - haveCoin_;
            TextAPI::setMACRO0(0x48, 0xf0000000, getCoin_);
            showMessage(0xa, 0xc);
            gTownMenu_MESSAGE.setYesNo();
            gameMode_ = 6;
        } else {
            TextAPI::setMACRO0(0x48, 0xf0000000, getCoin_);
            showMessage(0xa, 0);
            gameMode_ = 3;
            dss::Fix32Vector3 pos = casino::CasinoPokerDraw::getSingleton()->getCardPosition(1);
            casino::PokerAction::getSingleton()->pokerActionMove_.direction_ = 3;
            casino::PokerAction::getSingleton()->pokerActionMove_.endPos_ = dss::Fix32Vector3(pos);
        }
        return true;
    }
    return false;
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::statusUpdate()
{
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    navigator_.setup(1, 2, 2);
    if (result != 0) {
        if (gameMode_ == 0xc) {
            MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuPokerHighAndLow);
            return;
        }
        if (result == 2) {
            gameMode_ = 2;
            animation_ = 2;
            casino::PokerAction::getSingleton()->setCardAction((casino::PokerAction::POKER_GAME_ACTION)2, 0);
        }
        redraw_ = 1;
    }
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::selectYes()
{
    casino::PokerAction* action = casino::PokerAction::getSingleton();
    switch (gameMode_) {
    case 0:
        gameMode_ = 1;
        break;
    case 3:
        animation_ = 3;
        action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)9, 0);
        break;
    case 4:
    case 5:
        animation_ = 2;
        action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)6, 0);
        break;
    case 6: {
        gameMode_ = 3;
        dss::Fix32Vector3 pos = casino::CasinoPokerDraw::getSingleton()->getCardPosition(1);
        animation_ = 3;
        action->pokerActionMove_.direction_ = 3;
        action->pokerActionMove_.endPos_ = dss::Fix32Vector3(pos);
        action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)9, 0);
        break;
    }
    case 7:
        gameMode_ = 8;
        break;
    case 9:
        gameMode_ = 0;
        win_ = 0;
        break;
    case 10:
        animation_ = 2;
        action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)4, 1);
        break;
    case 1:
    case 2:
    case 8:
    case 11:
    case 12:
    case 13:
        break;
    }
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::selectNo()
{
    switch (gameMode_) {
    case 0:
        gameMode_ = 1;
        break;
    case 4:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuPokerHighAndLow);
        break;
    case 6:
    case 9:
        menuItem_.active_ = 0;
        TextAPI::setMACRO0(0x48, 0xf0000000, getCoin_);
        showMessage(0xd, 0);
        gameMode_ = 7;
        break;
    case 10:
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuPokerHighAndLow);
        break;
    case 1:
    case 2:
    case 3:
    case 5:
    case 7:
    case 8:
    case 11:
    case 12:
    case 13:
        break;
    }
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::judgementHiAndLow()
{
    switch (casino::PokerManager::getSingleton()->highAndLow_.getResult()) {
    case casino::DOUBLEUP_WIN:
        gameMode_ = 0xb;
        setSoundNo();
        break;
    case casino::DOUBLEUP_LOSE: {
        casino::PokerManager* manager = casino::PokerManager::getSingleton();
        getCoin_ = 0;
        manager->getCoin_ = 0;
        manager->winningCombination_ = 0;
        int bet = manager->betCoin_;
        MenuStatusInfo::setCoin(MenuStatusInfo::getCoin() - bet);
        doubleupCount_ = 0;
        win_ = 0;
        showMessage(0xe, 0xf);
        gTownMenu_MESSAGE.setYesNo();
        gameMode_ = 4;
        break;
    }
    case casino::DOUBLEUP_DRAW:
        doubleupCount_++;
        showMessage(0xb, 0);
        gameMode_ = 5;
        break;
    }
    menuItem_.active_ = 0;
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::showMessage(int message, int message2)
{
    int mes1 = MaterielMenuMessage::getMessageNo(message);
    int mes2 = MaterielMenuMessage::getMessageNo(message2);
    gTownMenu_MESSAGE.openMessageForMENU();
    gTownMenu_MESSAGE.addMessage(mes1);
    if (mes2 != 0) {
        gTownMenu_MESSAGE.addMessage(mes2);
    }
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::getCoinAction()
{
    SoundManager::playSe(0x154, 0);
    if ((dss::g_Pad.edge() & 1) || (dss::g_Pad.edge() & 0x400)) {
        MenuStatusInfo::setCoin(getCoin_ + MenuStatusInfo::getCoin());
        getCoin_ = 0;
        haveCoin_ = MenuStatusInfo::getCoin();
        redraw_ = 1;
        if (haveCoin_ == 9999999) {
            gameMode_ = 0xc;
        } else {
            showMessage(0xf, 0);
            gTownMenu_MESSAGE.setYesNo();
            gameMode_ = 10;
        }
    } else if (getCoin_ > 0) {
        if (getCoin_ == 1) {
            haveCoin_ += 1;
            getCoin_ = 0;
        } else {
            haveCoin_ += 2;
            getCoin_ -= 2;
        }
        redraw_ = 1;
    } else if (haveCoin_ == 9999999) {
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow(&gMaterielMenuPokerHighAndLow);
    } else {
        showMessage(0xf, 0);
        gTownMenu_MESSAGE.setYesNo();
        gameMode_ = 10;
    }
    MenuStatusInfo::setCoin(haveCoin_);
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::actionFade()
{
    casino::PokerAction* action = casino::PokerAction::getSingleton();
    if (action->isEnd_ == 1) {
        animation_ = 0;
        action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)0xb, 0);
        if (gameMode_ == 3) {
            if (haveCoin_ + getCoin_ * 2 > 9999999) {
                TextAPI::setMACRO0(0x45, 0xf0000000, 9999999 - haveCoin_);
            } else {
                TextAPI::setMACRO0(0x45, 0xf0000000, getCoin_ * 2);
            }
            TextAPI::setMACRO0(0x2e, 0xf0000000, doubleupCount_ + 1);
            showMessage(7, 0);
            gTownMenu_MESSAGE.setYesNo();
            gameMode_ = 9;
            return;
        }
        if (gameMode_ == 4) {
            gameMode_ = 10;
            casino::CasinoPokerDraw::getSingleton()->setPoolPosition();
            for (int i = 0; i < 5; i++) {
                casino::CasinoPokerDraw::getSingleton()->card[i].setAngle(0);
                casino::CasinoPokerDraw::getSingleton()->setAlpha(i, 0);
            }
            animation_ = 1;
            action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)8, 0);
            return;
        }
        if (gameMode_ == 10) {
            close();
            gMaterielMenuPokerBetcoin.open();
            return;
        }
        animation_ = 2;
        action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)2, 1);
        return;
    }
    action->execute();
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::actionSwing()
{
    casino::PokerAction* action = casino::PokerAction::getSingleton();
    if (action->isEnd_ == 1) {
        animation_ = 0;
        action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)0xb, 0);
        if (gameMode_ == 0) {
            return;
        }
        if (gameMode_ == 2) {
            casino::PokerManager::getSingleton()->setAnswer(menuItem_.active_);
            judgementHiAndLow();
            return;
        }
        if (gameMode_ == 5) {
            gameMode_ = 0;
            animation_ = 2;
            action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)2, 1);
            return;
        }
        if (gameMode_ == 4 || gameMode_ == 10) {
            animation_ = 1;
            action->setDoubleupFlag(false);
            action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)8, 0);
            gameMode_ = 4;
        }
        return;
    }
    action->execute();
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::actionMove()
{
    casino::PokerAction* action = casino::PokerAction::getSingleton();
    if (action->isEnd_ == 1) {
        animation_ = 1;
        action->setCardAction((casino::PokerAction::POKER_GAME_ACTION)7, 0);
        return;
    }
    action->setCardIndex(0);
    action->execute();
}

THUMB void menu::MaterielMenu_POKER_HIGHANDLOW::setSoundNo()
{
    isPlaySound_ = 1;
    int coin = getCoin_ * 2;
    int no = 5;
    if (coin >= 5000) {
        no = 7;
    } else if (coin >= 500) {
        no = 6;
    }
    cmn::g_cmnSoundManager.setPlaySound(no);
}

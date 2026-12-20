#pragma ipa file
#include "ov012/casino/PokerAction.hpp"
#include "ov012/casino/CasinoPokerDraw.hpp"
#include "ov012/casino/PokerManager.hpp"

inline void casino::CasinoPokerDraw::setCardAngle(int cardIndex, unsigned short angle)
{
    card[cardIndex].setAngle(angle);
}

THUMB casino::PokerAction* casino::PokerAction::getSingleton()
{
    static PokerAction pokerAction;
    return &pokerAction;
}

THUMB void casino::PokerAction::initialize()
{
    cardAction_[CARD_ACTION_TABULATE] = &pokerActionTabulate_;
    cardAction_[CARD_ACTION_REVERSE] = &pokerActionReverse_;
    cardAction_[CARD_ACTION_MOVE] = &pokerActionMove_;
    cardAction_[CARD_ACTION_FADE] = &pokerActionFade_;
    setCardAction(CARD_ACTION_TABULATE);
    isEnd_ = 0;
    tabulatePass_ = 0;
    cardIndex_ = 0;
}

THUMB void casino::PokerAction::execute()
{
    switch (gameAction_) {
    case 0:
        break;
    case 1:
        execChangeCard();
        break;
    case 2:
        execTabulate();
        break;
    case 3:
        execTabulateAll();
        break;
    case 4:
        execReverse();
        break;
    case 5:
        execReverseAll();
        break;
    case 6:
        execReverseTogether();
        break;
    case 7:
        execFade();
        break;
    case 8:
        execFadeAll();
        break;
    case 9:
        execMove();
        break;
    case 10:
        execSelectCard();
        break;
    }
}

THUMB void casino::PokerAction::setCardAction(POKER_GAME_ACTION action, char flag)
{
    isEnd_ = 0;
    tabulatePass_ = 0;
    cardIndex_ = 0;
    gameAction_ = action;
    switch (action) {
    case 0:
        break;
    case 1:
        action_ = CARD_ACTION_REVERSE;
        break;
    case 2:
        action_ = CARD_ACTION_TABULATE;
        break;
    case 3:
        action_ = CARD_ACTION_TABULATE;
        break;
    case 4:
        action_ = CARD_ACTION_REVERSE;
        break;
    case 5:
        action_ = CARD_ACTION_REVERSE;
        break;
    case 6:
        action_ = CARD_ACTION_REVERSE;
        break;
    case 7:
        action_ = CARD_ACTION_FADE;
        break;
    case 8:
        action_ = CARD_ACTION_FADE;
        break;
    case 9:
        action_ = CARD_ACTION_MOVE;
        break;
    case 10:
        action_ = CARD_ACTION_TABULATE;
        flag = 1;
        break;
    }
    cardAction_[action_]->setup();
    cardAction_[action_]->index_ = flag;
}

THUMB void casino::PokerAction::setCardAction(CARD_ACTION action)
{
    action_ = action;
    if (action != CARD_ACTION_MAX) {
        cardAction_[action_]->setup();
    }
}

THUMB void casino::PokerAction::setDoubleupFlag(bool flag)
{
    cardAction_[CARD_ACTION_TABULATE]->doubleUp_ = flag;
    cardAction_[CARD_ACTION_REVERSE]->doubleUp_ = flag;
    cardAction_[CARD_ACTION_MOVE]->doubleUp_ = flag;
    cardAction_[CARD_ACTION_FADE]->doubleUp_ = flag;
}

THUMB void casino::PokerAction::setCardIndex(int index)
{
    cardAction_[action_]->index_ = index;
}

THUMB void casino::PokerAction::execTabulate()
{
    cardAction_[action_]->execute();
    isEnd_ = cardAction_[action_]->isEnd();
}

THUMB void casino::PokerAction::execTabulateAll()
{
    execReverseAll();
}

THUMB void casino::PokerAction::execReverse()
{
    execTabulate();
}

THUMB void casino::PokerAction::execReverseAll()
{
    cardAction_[action_]->execute();
    if (cardAction_[action_]->isEnd()) {
        cardIndex_++;
        cardAction_[action_]->index_ = cardIndex_;
        if (cardAction_[action_]->doubleUp_ == 1 && PokerManager::getSingleton()->pokerTable_ == 0 && cardIndex_ == 2) {
            isEnd_ = 1;
            return;
        }
        if (cardIndex_ > 4) {
            isEnd_ = 1;
        }
    }
}

THUMB void casino::PokerAction::execReverseTogether()
{
    int count = 5;
    if (cardAction_[action_]->doubleUp_ == 1 && PokerManager::getSingleton()->pokerTable_ == 0) {
        count = 2;
    }
    for (int i = 0; i < count; i++) {
        cardAction_[action_]->index_ = i;
        cardAction_[action_]->execute();
    }
    isEnd_ = cardAction_[action_]->isEnd();
}

THUMB void casino::PokerAction::execFade()
{
    execTabulate();
}

THUMB void casino::PokerAction::execFadeAll()
{
    int count = 5;
    if (cardAction_[action_]->doubleUp_ == 1 && PokerManager::getSingleton()->pokerTable_ == 0) {
        count = 2;
    }
    for (int i = 0; i < count; i++) {
        cardAction_[action_]->index_ = i;
        cardAction_[action_]->execute();
    }
    isEnd_ = cardAction_[action_]->isEnd();
}

THUMB void casino::PokerAction::execMove()
{
    if (cardAction_[action_]->isEnd() == true) {
        CasinoPokerDraw* draw = CasinoPokerDraw::getSingleton();
        PokerManager* manager = PokerManager::getSingleton();
        int no = 0;
        draw->setAlpha(no, no);
        draw->setHighLowPosition();
        draw->setCardAngle(1, 0);
        int type = manager->getHighAndLowCardType(1);
        if (type != TYPE_JOKER) {
            no = manager->getHighAndLowCardNo(1);
        }
        draw->setCardTexture(1, type, no);
        draw->setCardAngle(0, 0x8000);
        type = manager->getHighAndLowCardType(0);
        no = 0;
        if (type != TYPE_JOKER) {
            no = manager->getHighAndLowCardNo(0);
        }
        draw->setCardTexture(0, type, no);
        isEnd_ = 1;
        return;
    }
    cardAction_[action_]->execute();
}

THUMB void casino::PokerAction::execChangeCard()
{
    int index = cardIndex_;
    while (PokerManager::getSingleton()->gameCard_[index].change_ != 0) {
        cardIndex_++;
        cardAction_[action_]->index_ = cardIndex_;
        index = cardIndex_;
        if (index > 4) {
            if (tabulatePass_ == 0) {
                cardIndex_ = 0;
                tabulatePass_ = 1;
                action_ = CARD_ACTION_TABULATE;
                cardAction_[action_]->setup();
                cardAction_[action_]->index_ = 0;
                return;
            }
            isEnd_ = 1;
            return;
        }
    }
    if (cardAction_[action_]->isEnd()) {
        cardIndex_++;
        cardAction_[action_]->index_ = cardIndex_;
        if (cardIndex_ > 4) {
            if (tabulatePass_ == 0) {
                cardIndex_ = 0;
                tabulatePass_ = 1;
                action_ = CARD_ACTION_TABULATE;
                cardAction_[action_]->setup();
                cardAction_[action_]->index_ = 0;
                return;
            }
            isEnd_ = 1;
        }
    } else {
        cardAction_[action_]->execute();
    }
}

THUMB void casino::PokerAction::execSelectCard()
{
    signed char index = cardAction_[action_]->index_;
    signed char card = PokerManager::getSingleton()->selectCard_.selectIndex_ + 1;
    if (index == 4) {
        if (cardIndex_ == 3) {
            index = card;
        }
    } else if (index == card) {
        if (cardIndex_ < 3) {
            index++;
        }
    }
    cardAction_[action_]->index_ = index;
    cardAction_[action_]->execute();
    if (cardAction_[action_]->isEnd() == true) {
        cardIndex_++;
        if (index < 4) {
            index++;
        }
        cardAction_[action_]->index_ = index;
        if (cardIndex_ > 3) {
            isEnd_ = 1;
        }
    }
}

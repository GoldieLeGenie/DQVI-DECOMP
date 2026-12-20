#include "ov012/casino/PokerDoubleupSelectCard.hpp"
#include "main/dss/RandomGenerator.hpp"

THUMB void casino::PokerDoubleupSelectCard::initialize()
{
    selectIndex_ = 0;
    dealerCard_ = -1;
    for (int i = 0; i < CARD_MAX; i++) {
        card_[i] = -1;
    }
}

THUMB void casino::PokerDoubleupSelectCard::setupDoubleup()
{
    dealerCard_ = DssRand::rand(53);
    for (int i = 0; i < CARD_MAX; i++) {
        int j = 0;
        int card = DssRand::rand(53);
        while (j < i) {
            if (dealerCard_ == card || card == card_[j]) {
                card = DssRand::rand(53);
                j = 0;
            } else {
                j++;
            }
        }
        while (i == 0 && dealerCard_ == card) {
            card = DssRand::rand(53);
        }
        card_[i] = card;
    }
}

THUMB casino::DOUBLEUP_RESULT casino::PokerDoubleupSelectCard::getResult()
{
    int dealer = getChangeCardNo(true);
    int player = getChangeCardNo(false);
    if (dealer == -1) {
        return DOUBLEUP_LOSE;
    }
    if (player == -1) {
        return DOUBLEUP_WIN;
    }
    if (dealer == player) {
        return DOUBLEUP_DRAW;
    }
    if (dealer > player) {
        return DOUBLEUP_LOSE;
    }
    return DOUBLEUP_WIN;
}

THUMB int casino::PokerDoubleupSelectCard::getChangeCardNo(bool dealer)
{
    int no;
    if (dealer == true) {
        if (dealerCard_ == 52) {
            return -1;
        }
        no = dealerCard_ % 13;
    } else {
        if (card_[selectIndex_] == 52) {
            return -1;
        }
        no = card_[selectIndex_] % 13;
    }
    if (no == 0) {
        return 13;
    }
    return no;
}

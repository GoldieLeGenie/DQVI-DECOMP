#pragma once
#include <globaldefs.h>
#include "ov012/casino/PokerDoubleupHighAndLow.hpp"

namespace casino {
    // DQ VI (iOS name): double up where the player picks one of 4 cards against the dealer's card (52: joker)
    struct PokerDoubleupSelectCard {
        static const int CARD_MAX = 4;

        char dealerCard_;                       // 0x00
        char card_[CARD_MAX];                   // 0x01
        char selectIndex_;                      // 0x05

        void initialize();
        void setupDoubleup();
        DOUBLEUP_RESULT getResult();
        int getChangeCardNo(bool dealer);       // 1-13, -1 for the joker
    };
}

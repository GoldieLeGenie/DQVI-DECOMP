#pragma once
#include <globaldefs.h>
#include "ov012/casino/PokerDoubleupHighAndLow.hpp"
#include "ov012/casino/PokerDoubleupSelectCard.hpp"

namespace casino {
    enum CARD_TYPE {
        TYPE_SLIME,
        TYPE_CROWN,
        TYPE_SWORD,
        TYPE_SHIELD,
        TYPE_JOKER,
    };

    // DQ VI layout (0x128 bytes, object 0x02134674 in ov008; method names from the iOS port)
    struct PokerManager {
        struct POKER_CARD {
            int no_;                            // 0x00 0-12, -1: joker
            CARD_TYPE type_;                    // 0x04
            int change_;                        // 0x08 card to change (poker change menu)
            int combination_;                   // 0x0C part of the winning combination
            char defaultNo_;                    // 0x10 card index 0-52 (52: joker), -1: none
        };


        PokerDoubleupSelectCard selectCard_;    // 0x00
        PokerDoubleupHighAndLow highAndLow_;    // 0x08
        POKER_CARD gameCard_[5];                 // 0x3C
        POKER_CARD changeCard_[5];               // 0xA0 cards replaced by a change
        int winningCombination_;                // 0x104
        int pokerTable_;                        // 0x108 table index (MenuStatusWork::slotIndex_)
        short diameter_[10];                    // 0x10C coin multiple per combination (from TWO_PAIRS)
        int getCoin_;                           // 0x120 coins won
        signed char betCoin_;                   // 0x124 coins bet (up to 10)

        static PokerManager* getSingleton();
        void initialize();
        void initializeCard(POKER_CARD* card, int index);
        void dealCard(int index);
        void setGameCard(int index, char defaultNo);
        int judgementCombination();
        int getMultiple();
        void resetCombinationCard();
        int getSelectCardNo(int index);
        int changeCardNo(int cardNo);
        int getSelectCardType(int index);
        void setAnswer(int answer);
        int getHighAndLowCardType(int base);
        int getHighAndLowCardNo(int base);
    };
}

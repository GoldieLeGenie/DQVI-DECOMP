#pragma once
#include <globaldefs.h>

namespace casino {
    // DQ VI: static functions over sortCard_ (no singleton object as in DQ V)
    struct PokerJudgement {
        enum {
            NO_PAIRS,
            ONE_PAIRS,
            TWO_PAIRS,
            THREE_CARD,
            STRAIGHT,
            FLASH,
            FULL_HOUSE,
            FOUR_CARD,
            STRAIGHT_FLASH,
            FIVE_CARD,
            ROYAL_STRAIGHT_FLASH,
            ROYAL_STRAIGHT_SLIME,
        };

        static signed char sortCard_[5];        // card numbers sorted (-1: joker)

        static int JudgeCombination();
        static void sortCard();
        static bool judgeFlash();
        static int judgeStraight();
        static int judgePairs(int* threeCard, int* pairsCount);
        static void setWinningPosition();
        static void setWinningPosition(int* numberCount);
    };
}

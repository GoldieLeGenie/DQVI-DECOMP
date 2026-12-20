#include "ov012/casino/PokerJudgement.hpp"
#include "ov012/casino/PokerManager.hpp"

signed char casino::PokerJudgement::sortCard_[5];

THUMB int casino::PokerJudgement::JudgeCombination()
{
    int threecardFlag = 0;
    int pairsCount = 0;
    PokerManager* manager = PokerManager::getSingleton();
    manager->resetCombinationCard();
    sortCard();
    bool flashFlag = judgeFlash();
    int straightFlag = judgeStraight();
    if (flashFlag == true && straightFlag != NO_PAIRS) {
        if (straightFlag == ROYAL_STRAIGHT_FLASH) {
            if (sortCard_[0] == 0 && manager->gameCard_[0].type_ == TYPE_SLIME) {
                return ROYAL_STRAIGHT_SLIME;
            }
            return ROYAL_STRAIGHT_FLASH;
        }
        return STRAIGHT_FLASH;
    }
    if (flashFlag) {
        return FLASH;
    }
    if (straightFlag != NO_PAIRS) {
        return STRAIGHT;
    }
    int combination = judgePairs(&threecardFlag, &pairsCount);
    if (combination != NO_PAIRS) {
        return combination;
    }
    if (threecardFlag == 1 && pairsCount == 1) {
        return FULL_HOUSE;
    }
    if (threecardFlag == 1) {
        if (sortCard_[0] == -1) {
            return FOUR_CARD;
        }
        return THREE_CARD;
    }
    if (pairsCount == 2) {
        if (sortCard_[0] == -1) {
            return FULL_HOUSE;
        }
        return TWO_PAIRS;
    }
    if (pairsCount == 1) {
        if (sortCard_[0] == -1) {
            return THREE_CARD;
        }
    }
    manager->resetCombinationCard();
    return NO_PAIRS;
}

THUMB void casino::PokerJudgement::sortCard()
{
    for (int i = 0; i < 5; i++) {
        sortCard_[i] = PokerManager::getSingleton()->gameCard_[i].no_;
    }
    for (int i = 0; i < 4; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (sortCard_[i] > sortCard_[j]) {
                signed char a = sortCard_[i];
                sortCard_[i] = sortCard_[j];
                sortCard_[j] = a;
            }
        }
    }
}

THUMB bool casino::PokerJudgement::judgeFlash()
{
    PokerManager* manager = PokerManager::getSingleton();
    int deal = manager->gameCard_[0].type_;
    if (sortCard_[0] == -1) {
        for (int i = 0; i < 5; i++) {
            deal = manager->gameCard_[i].type_;
            if (deal != TYPE_JOKER) {
                break;
            }
        }
    }
    for (int i = 0; i < 5; i++) {
        if (manager->gameCard_[i].type_ != TYPE_JOKER && deal != manager->gameCard_[i].type_) {
            return false;
        }
    }
    setWinningPosition();
    return true;
}

THUMB int casino::PokerJudgement::judgeStraight()
{
    bool joker = false;
    int first = 0;
    if (sortCard_[0] == -1) {
        joker = true;
        first = 1;
    }
    if (sortCard_[first] == 0 && sortCard_[4] == 12) {
        if (sortCard_[2] == 9 || sortCard_[2] == 10) {
            for (int i = 4; i > first + 1; i--) {
                if (sortCard_[i] - 1 != sortCard_[i - 1]) {
                    if (joker) {
                        joker = false;
                    } else {
                        return NO_PAIRS;
                    }
                }
            }
            setWinningPosition();
            return ROYAL_STRAIGHT_FLASH;
        }
        return NO_PAIRS;
    }
    if (joker == true && sortCard_[1] == 0 && sortCard_[4] == 11) {
        for (int i = 2; i < 4; i++) {
            if (sortCard_[i] + 1 != sortCard_[i + 1]) {
                return NO_PAIRS;
            }
        }
        setWinningPosition();
        return ROYAL_STRAIGHT_FLASH;
    }
    for (int i = first; i < 4; i++) {
        if (sortCard_[i] + 1 != sortCard_[i + 1]) {
            if (joker) {
                joker = false;
                if (i == 3 && sortCard_[i] + 2 == sortCard_[i + 1]) {
                    setWinningPosition();
                    return STRAIGHT;
                }
                if (i == 3) {
                    return NO_PAIRS;
                }
                if (sortCard_[i] == sortCard_[i + 1] || sortCard_[i] + 2 != sortCard_[i + 1]) {
                    return NO_PAIRS;
                }
            } else {
                return NO_PAIRS;
            }
        }
    }
    setWinningPosition();
    if (sortCard_[1] == 9 && joker == true) {
        return ROYAL_STRAIGHT_FLASH;
    }
    return STRAIGHT;
}

THUMB int casino::PokerJudgement::judgePairs(int* threeCard, int* pairsCount)
{
    int numberCount[13] = {0};
    for (int i = 0; i < 13; i++) {
        numberCount[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        if (sortCard_[i] != -1) {
            numberCount[sortCard_[i]]++;
        }
    }
    for (int i = 0; i < 13; i++) {
        if (numberCount[i] == 4) {
            setWinningPosition(numberCount);
            if (sortCard_[0] == -1) {
                return FIVE_CARD;
            }
            return FOUR_CARD;
        }
        if (numberCount[i] == 3) {
            *threeCard = 1;
        }
        if (numberCount[i] == 2) {
            (*pairsCount)++;
        }
    }
    setWinningPosition(numberCount);
    return NO_PAIRS;
}

THUMB void casino::PokerJudgement::setWinningPosition()
{
    for (int i = 0; i < 5; i++) {
        PokerManager::getSingleton()->gameCard_[i].combination_ = 1;
    }
}

THUMB void casino::PokerJudgement::setWinningPosition(int* numberCount)
{
    PokerManager* manager = PokerManager::getSingleton();
    for (int i = 0; i < 13; i++) {
        if (numberCount[i] > 1) {
            for (int j = 0; j < 5; j++) {
                if (i == manager->gameCard_[j].no_) {
                    manager->gameCard_[j].combination_ = 1;
                }
            }
        }
    }
    if (sortCard_[0] == -1) {
        for (int i = 0; i < 5; i++) {
            if (manager->gameCard_[i].no_ == -1) {
                manager->gameCard_[i].combination_ = 1;
            }
        }
    }
}

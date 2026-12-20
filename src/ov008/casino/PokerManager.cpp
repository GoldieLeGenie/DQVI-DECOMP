#include "ov012/casino/PokerManager.hpp"
#include "ov012/casino/PokerJudgement.hpp"
#include "main/dss/RandomGenerator.hpp"

// DQ VI: the poker state is a plain .bss object (no function static)
static casino::PokerManager s_pokerManager;

THUMB casino::PokerManager* casino::PokerManager::getSingleton()
{
    return &s_pokerManager;
}

THUMB void casino::PokerManager::initialize()
{
    initializeCard(gameCard_, -1);
    initializeCard(changeCard_, -1);
    betCoin_ = 0;
    winningCombination_ = 0;
    selectCard_.initialize();
    highAndLow_.initialize();
    diameter_[0] = 1;
    diameter_[1] = 1;
    diameter_[2] = 2;
    diameter_[3] = 4;
    diameter_[4] = 5;
    diameter_[5] = 10;
    diameter_[6] = 20;
    diameter_[7] = 50;
    diameter_[8] = 100;
    diameter_[9] = 500;
}

THUMB void casino::PokerManager::initializeCard(POKER_CARD* card, int index)
{
    if (index == -1) {
        for (int i = 0; i < 5; i++) {
            card[i].no_ = -1;
            card[i].type_ = (CARD_TYPE)-1;
            card[i].defaultNo_ = -1;
            card[i].change_ = 0;
            card[i].combination_ = 0;
        }
        return;
    }
    card[index].no_ = -1;
    card[index].type_ = (CARD_TYPE)-1;
    card[index].defaultNo_ = -1;
    card[index].change_ = 0;
    card[index].combination_ = 0;
}

THUMB void casino::PokerManager::dealCard(int index)
{
    int count = 0;
    int changeCard;
    if (index == -1) {
        for (int i = 0; i < 5; i++) {
            changeCard = DssRand::rand(53);
            while (count < i) {
                if (changeCard == gameCard_[count].defaultNo_) {
                    changeCard = DssRand::rand(53);
                    count = 0;
                } else {
                    count++;
                }
            }
            setGameCard(i, changeCard);
            count = 0;
        }
        return;
    }
    changeCard = DssRand::rand(53);
    while (count < 5) {
        if (changeCard == gameCard_[count].defaultNo_) {
            changeCard = DssRand::rand(53);
            count = 0;
        } else if (changeCard_[count].defaultNo_ != -1) {
            if (changeCard == changeCard_[count].defaultNo_) {
                changeCard = DssRand::rand(53);
                count = 0;
            } else {
                count++;
            }
        } else {
            count++;
        }
    }
    changeCard_[index].defaultNo_ = gameCard_[index].defaultNo_;
    setGameCard(index, changeCard);
}

THUMB int casino::PokerManager::judgementCombination()
{
    winningCombination_ = PokerJudgement::JudgeCombination();
    if (winningCombination_ == PokerJudgement::NO_PAIRS || winningCombination_ == PokerJudgement::ONE_PAIRS) {
        return 0;
    }
    return winningCombination_;
}

THUMB int casino::PokerManager::getMultiple()
{
    if (judgementCombination() == 0) {
        return 0;
    }
    return diameter_[judgementCombination() - 2];
}

THUMB void casino::PokerManager::resetCombinationCard()
{
    for (int i = 0; i < 5; i++) {
        gameCard_[i].combination_ = 0;
    }
}

THUMB int casino::PokerManager::getSelectCardNo(int index)
{
    int card;
    if (index == 0) {
        card = selectCard_.dealerCard_;
    } else {
        card = selectCard_.card_[index - 1];
    }
    return changeCardNo(card);
}

THUMB int casino::PokerManager::getSelectCardType(int index)
{
    int card;
    if (index == 0) {
        card = selectCard_.dealerCard_;
    } else {
        card = selectCard_.card_[index - 1];
    }
    return card / 13;
}

THUMB void casino::PokerManager::setAnswer(int answer)
{
    ANSWER ans = ANSWER_HIGH;
    if (answer == true) {
        ans = ANSWER_LOW;
    }
    highAndLow_.answer_[highAndLow_.doubleupCount_ % PokerDoubleupHighAndLow::SAVE_COUNT_MAX] = ans;
}

THUMB int casino::PokerManager::getHighAndLowCardType(int base)
{
    int card;
    if (base == true) {
        card = highAndLow_.baseCard_;
    } else {
        card = highAndLow_.selectCard_[highAndLow_.doubleupCount_ % PokerDoubleupHighAndLow::SAVE_COUNT_MAX];
    }
    return card / 13;
}

THUMB int casino::PokerManager::getHighAndLowCardNo(int base)
{
    int card;
    if (base == true) {
        card = highAndLow_.baseCard_;
    } else {
        card = highAndLow_.selectCard_[highAndLow_.doubleupCount_ % PokerDoubleupHighAndLow::SAVE_COUNT_MAX];
    }
    return changeCardNo(card);
}

THUMB void casino::PokerManager::setGameCard(int index, char defaultNo)
{
    gameCard_[index].defaultNo_ = defaultNo;
    gameCard_[index].type_ = (CARD_TYPE)(defaultNo / 13);
    if (defaultNo == 52) {
        gameCard_[index].no_ = -1;
    } else {
        gameCard_[index].no_ = defaultNo % 13;
    }
}

THUMB int casino::PokerManager::changeCardNo(int cardNo)
{
    int no;
    if (cardNo == 52) {
        no = -1;
    } else {
        no = cardNo % 13;
    }
    return no;
}

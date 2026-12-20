#include "ov012/casino/Casino_SlotMachine.hpp"
#include "ov012/casino/CasinoSlot.hpp"
#include "ov012/casino/CasinoSlotCalc.hpp"
#include "main/dss/RandomGenerator.hpp"

inline void casino::Casino_SlotReel::setNumber(char number)
{
    reelNumber_ = number;
}

inline void casino::Casino_SlotReel::enableDeBoost()
{
    deBoostFlag_ = true;
}

inline int casino::Casino_SlotReel::getReelRot()
{
    return rollPosition_;
}

inline void casino::CasinoSlot::setBingoType(int type)
{
    bingoType_ = type;
}

THUMB casino::Casino_SlotMachine::Casino_SlotMachine()
{
}

THUMB casino::Casino_SlotMachine::~Casino_SlotMachine()
{
}

THUMB void casino::Casino_SlotMachine::setupSlot(int table, int type)
{
    for (int i = 0; i < REEL_MAX; i++) {
        reel_[i].setReel(table, type);
        reel_[i].setNumber(i);
    }
    slotTable_ = table;
    CasinoSlot::getSingleton()->setBingoType(0);
    setReelCount(CasinoSlotCalc::getReelCount(type));
}

THUMB void casino::Casino_SlotMachine::resetSlot()
{
    for (int i = 0; i < REEL_MAX; i++) {
        reel_[i].resetReel();
    }
    CasinoSlot::getSingleton()->setBingoType(0);
}

THUMB bool casino::Casino_SlotMachine::scrollSlot()
{
    int trueCount = 0;
    reel_[0].enableDeBoost();
    for (int i = 0; i < reelCount_; i++) {
        Casino_SlotReel::SLOT_ROLL_STATE roll = reel_[i].scrollReel();
        if (roll == Casino_SlotReel::BRAKE) {
            if (i < reelCount_ - 1) {
                reel_[i + 1].enableDeBoost();
            }
        } else if (roll == Casino_SlotReel::STOP) {
            trueCount++;
        }
        CasinoSlot::getSingleton()->rotReel(i, reel_[i].getReelRot());
    }
    if (trueCount == reelCount_) {
        return true;
    }
    return false;
}

THUMB void casino::Casino_SlotMachine::setCoordinateImage(int type)
{
    for (int i = 0; i < reelCount_; i++) {
        reel_[i].setStopImageNum(DssRand::rand(CasinoSlotCalc::getMaxReelImage(type)));
    }
}

THUMB void casino::Casino_SlotMachine::setReelCount(int count)
{
    reelCount_ = count;
}

THUMB int casino::Casino_SlotMachine::getResult(int reel, Casino_SlotReel::REEL_POS pos)
{
    return reel_[reel].getImageNum(pos);
}

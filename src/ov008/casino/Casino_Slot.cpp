#include "ov012/casino/Casino_Slot.hpp"
#include "main/sound/SoundManager.hpp"
#include "ov012/casino/CasinoCamera.hpp"
#include "ov012/casino/CasinoSlot.hpp"
#include "ov012/casino/CasinoSlotCalc.hpp"

inline void dss::DualCamera::setAngle(Vector3<short> angle)
{
    m_camera0.setAngle(angle);
}

#pragma thumb on

static short effectCameraAngle[6] = {0, 0, 0, 0, -910, 0};

casino::Casino_Slot* casino::Casino_Slot::getSingleton()
{
    static Casino_Slot casinoSlot;
    return &casinoSlot;
}

casino::Casino_Slot::Casino_Slot()
{
    resultCoin_ = 1;
    betCoin_ = 0;
    rollSePlayer_ = 0;
    slotTable_ = -1;
}

casino::Casino_Slot::~Casino_Slot()
{
}

void casino::Casino_Slot::setSlotType(int type, int reel)
{
    slotTable_ = type;
    betCoin_ = 0;
    resultCoin_ = 0;
    maxBet_ = CasinoSlotCalc::getMaxBetCoin(type);
    slotMachine_.setupSlot(reel, type);
}

void casino::Casino_Slot::resetSlot()
{
    CasinoSlot* slot = CasinoSlot::getSingleton();
    betCoin_ = 0;
    resultCoin_ = 0;
    slotMachine_.resetSlot();
    slot->turnLampOff();
    slot->resetLineBingo();
}

void casino::Casino_Slot::addCoin(int& coin)
{
    int bet = betCoin_;
    if (bet >= maxBet_) {
        return;
    }
    if (coin < betCost_) {
        return;
    }
    CasinoSlot::getSingleton()->turnLineLamp(bet, true);
    SoundManager::playSe(0x156, 0);
    coin -= betCost_;
    betCoin_++;
}

void casino::Casino_Slot::instantAddCoin(int& coin, int count)
{
    bool add = false;
    for (int i = 0; i < count; i++) {
        int bet = betCoin_;
        if (bet < maxBet_ && coin >= betCost_) {
            CasinoSlot::getSingleton()->turnLineLamp(bet, true);
            coin -= betCost_;
            betCoin_++;
            add = true;
        }
    }
    if (add) {
        SoundManager::playSe(0x156, 0);
    }
}

void casino::Casino_Slot::subCoin(int& coin)
{
    if (betCoin_ <= 0) {
        return;
    }
    coin += betCost_;
    betCoin_--;
    CasinoSlot::getSingleton()->turnLineLamp(betCoin_, false);
    SoundManager::playSe(0x157, 0);
}

int casino::Casino_Slot::getResultAllCoin()
{
    CasinoSlot* slot = CasinoSlot::getSingleton();
    int resultList[9] = {0};
    int reelCount;
    for (int i = 0; i < 9; i++) {
        resultList[i] = 0;
    }
    reelCount = 0;
    int bet = betCoin_ * betCost_;
    effectFlag_ = reelCount;
    resultCoin_ = CasinoSlotCalc::getResultCoin(slotMachine_, slotTable_, bet);
    slot->turnLampOff();
    if (slot->bingoType_ == 2) {
        slot->turnBigBingoAnim();
        effectFlag_ = true;
    }
    if (CasinoSlotCalc::isReel3Slot(slotTable_) && slot->isSpecialBingo()) {
        effectFlag_ = true;
    }
    return resultCoin_;
}

bool casino::Casino_Slot::runningSlot()
{
    bool result = slotMachine_.scrollSlot();
    if (result) {
        SoundManager::stopSeWithIndex(0x158, 0);
    }
    return result;
}

void casino::Casino_Slot::cashCoin(int& coin)
{
    if (resultCoin_ <= 0) {
        return;
    }
    coin++;
    if (coin > MAX_COIN) {
        coin = MAX_COIN;
    }
    SoundManager::playSe(0x154, 0);
    resultCoin_--;
}

void casino::Casino_Slot::cashAllCoin(int& coin)
{
    coin += resultCoin_;
    if (coin > MAX_COIN) {
        coin = MAX_COIN;
    }
    resultCoin_ = 0;
}

int casino::Casino_Slot::startSlot()
{
    slotMachine_.resetSlot();
    slotMachine_.setCoordinateImage(slotTable_);
    resultCoin_ = 0;
    rollSePlayer_ = SoundManager::playSe(0x158, 0);
    return 0;
}

bool casino::Casino_Slot::showEffect()
{
    if (effectFlag_) {
        if (effectCounter_ < 240) {
            int angle = -0x50000;
            if (effectCounter_ * 2 < 240) {
                angle = (effectCounter_ << 14) - 0x50000;
                if (angle >= 0x10000) {
                    angle = 0x10000;
                }
            } else {
                int down = 0x10000 - ((effectCounter_ - 120) << 14);
                if (down > angle) {
                    angle = down;
                }
            }
            CasinoCamera::getSingleton()->camera_.setAngle(dss::Vector3<short>(angle / 360, effectCameraAngle[3], effectCameraAngle[1]));
            effectCounter_++;
        } else if (resultCoin_ == 0) {
            CasinoCamera::getSingleton()->camera_.setAngle(dss::Vector3<short>(effectCameraAngle[4], effectCameraAngle[2], effectCameraAngle[0]));
            effectCounter_ = 0;
            CasinoSlot::getSingleton()->stopEventAnim();
            return true;
        }
    } else {
        if (effectCounter_ >= 90 && resultCoin_ == 0) {
            effectCounter_ = 0;
            CasinoSlot::getSingleton()->stopEventAnim();
            return true;
        }
        if (effectCounter_ < 90) {
            effectCounter_++;
        }
    }
    return false;
}

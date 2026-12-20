#include "ov012/casino/Casino_SlotReel.hpp"
#include "ov012/casino/CasinoSlotCalc.hpp"
#include "main/sound/SoundManager.hpp"

// DQ VI: no drum table lookup in the reel any more; the image size, the image count and the speeds depend on
// the machine type
THUMB casino::Casino_SlotReel::Casino_SlotReel()
{
    rollCount_ = 0;
    rollPosition_ = 0;
    rollFirstPosition_ = 0;
    rollStopPosition_ = -1;
    rollState_ = ROLLING;
    rollSpeed_ = 0;
    maxReelImage_ = 0;
    topSpeed_ = 0;
    underSpeed_ = 0;
    deBoostPosition_ = 0;
    deBoostFlag_ = false;
}

THUMB casino::Casino_SlotReel::~Casino_SlotReel()
{
}

THUMB void casino::Casino_SlotReel::setReel(int table, int type)
{
    rollCount_ = 0;
    rollSpeed_ = 0;
    rollState_ = ROLLING;
    imageSize_ = CasinoSlotCalc::getImageSize(type);
    maxReelImage_ = CasinoSlotCalc::getMaxReelImage(type);
    int rate = MAX_REEL_SIZE / maxReelImage_;
    topSpeed_ = REEL_TOP_SPEED / rate;
    underSpeed_ = REEL_UNDER_SPEED / rate;
    tableNo_ = table;
    rollStopPosition_ = -1;
    rollFirstPosition_ = 0x10000;
    rollPosition_ = 0x10000;
}

THUMB void casino::Casino_SlotReel::setStopImageNum(int num)
{
    num += (num >= maxReelImage_) ? -maxReelImage_ : 0;
    num += (num < 0) ? maxReelImage_ : 0;
    setStopPosition(num * imageSize_);
}

THUMB void casino::Casino_SlotReel::setStopPosition(int position)
{
    rollStopPosition_ = position;
    int count = searchDeBoost(underSpeed_);
    deBoostPosition_ = rollStopPosition_ - count * imageSize_;
    if (deBoostPosition_ < 0) {
        deBoostPosition_ += 0x10000;
    }
    deBoostFlag_ = false;
}

THUMB void casino::Casino_SlotReel::resetReel()
{
    rollSpeed_ = 0;
    rollState_ = ROLLING;
    rollCount_ = 0;
    subRollCount_ = 0;
    rollFirstPosition_ = rollPosition_;
    rollStopPosition_ = -1;
    deBoostPosition_ = 0;
    deBoostFlag_ = false;
}

THUMB casino::Casino_SlotReel::SLOT_ROLL_STATE casino::Casino_SlotReel::scrollReel()
{
    if (rollState_ == ROLLING) {
        rollSpeedUp();
        reelRolling();
        if (deBoostFlag_ && rollCount_ >= MIN_ROLL_COUNT) {
            if (checkPassingPoint(deBoostPosition_)) {
                if (subRollCount_ + 1 <= rollCount_) {
                    rollState_ = BRAKE;
                }
            }
        } else {
            subRollCount_ = rollCount_;
        }
    } else if (rollState_ == BRAKE) {
        rollSpeedDown();
        reelRolling();
        if (checkPassingPoint(rollStopPosition_) && rollSpeed_ == underSpeed_) {
            SoundManager::playSe(0x159, 0);
            rollState_ = STOP;
            rollPosition_ = rollStopPosition_;
        }
    } else if (rollState_ == STOP) {
        return rollState_;
    }
    if (checkPassingPoint(rollFirstPosition_)) {
        rollCount_++;
    }
    return rollState_;
}

THUMB void casino::Casino_SlotReel::rollSpeedUp()
{
    if (rollSpeed_ >= topSpeed_) {
        return;
    }
    int speed = rollSpeed_ + underSpeed_;
    rollSpeed_ = speed + speed / 16;
    if (rollSpeed_ > topSpeed_) {
        rollSpeed_ = topSpeed_;
    }
}

THUMB void casino::Casino_SlotReel::rollSpeedDown()
{
    if (rollSpeed_ <= underSpeed_) {
        return;
    }
    rollSpeed_ -= rollSpeed_ >> 5;
    if (rollSpeed_ < underSpeed_) {
        rollSpeed_ = underSpeed_;
    }
}

THUMB void casino::Casino_SlotReel::reelRolling()
{
    rollPosition_ += rollSpeed_;
    if (rollPosition_ > 0x10000) {
        rollPosition_ -= 0x10000;
    }
}

THUMB bool casino::Casino_SlotReel::checkPassingPoint(int point)
{
    int prev = rollPosition_ - rollSpeed_;
    if (prev < 0) {
        if (rollPosition_ >= point || prev + 0x10000 <= point) {
            return true;
        }
    } else if (rollPosition_ >= point && prev <= point) {
        return true;
    }
    return false;
}

THUMB int casino::Casino_SlotReel::getImageNum(REEL_POS pos)
{
    int position = rollPosition_;
    int size = imageSize_;
    int num = position / size;
    if (position % size * 2 > size) {
        num++;
    }
    switch (pos) {
    case REEL_POS_BOTTOM:
        num--;
        if (num < 0) {
            num += maxReelImage_;
        }
        break;
    case REEL_POS_TOP:
        num++;
        if (num > maxReelImage_) {
            num -= maxReelImage_;
        }
        break;
    }
    return num;
}

THUMB int casino::Casino_SlotReel::searchDeBoost(int speed)
{
    int current = topSpeed_;
    int distance = 0;
    for (;;) {
        if (current <= speed) {
            break;
        }
        current -= current >> 5;
        distance += current;
    }
    return (distance + topSpeed_) / imageSize_ + 1;
}

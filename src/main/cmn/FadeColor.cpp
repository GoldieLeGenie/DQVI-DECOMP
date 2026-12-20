#pragma ipa file
#include "main/cmn/FadeColor.hpp"
#include "main/dss/DssUtils.hpp"

#pragma thumb on

namespace dss {
    template <typename T> T max(T a, T b)
    {
        return (a > b) ? a : b;
    }

    template <typename T> T min(T a, T b)
    {
        return (a < b) ? a : b;
    }

    template <typename T> T clamp(T a, T b, T c)
    {
        return min(max(a, b), c);
    }
}

void cmn::FadeColor::initialize()
{
    maxFrame_ = 0;
    frame_ = 0;
    alpha_ = 0x1f;
    type_ = TYPE_NONE;
}

void cmn::FadeColor::setFade(int type, int frame, unsigned char alpha)
{
    frame_ = 0;
    maxFrame_ = frame;
    type_ = type;
    count_ = 0;
    alpha_ = alpha;
}

unsigned char cmn::FadeColor::getNextAlpha(unsigned char alpha)
{
    int fade[10] = {10, 9, 9, 8, 8, 7, 6, 4, 2, 0};
    int blink[6] = {7, 6, 6, 5, 4, 3};
    switch (type_) {
    case TYPE_FADE_IN:
    case TYPE_FADE_OUT: {
        int index = dss::clamp<int>(0, frame_ * 10 / maxFrame_, 9);
        unsigned char max = alpha_;
        unsigned char value;
        if (type_ == TYPE_FADE_IN) {
            value = max * fade[9 - index] / 10;
        } else {
            value = max * fade[index] / 10;
        }
        alpha = dss::clamp<unsigned char>(0, value, max);
        break;
    }
    case TYPE_BLINK_IN:
    case TYPE_BLINK_OUT: {
        int frame = frame_;
        int maxFrame = maxFrame_;
        int prev = (frame - 1) * 6 / maxFrame;
        unsigned char on;
        unsigned char off;
        int index = dss::clamp<int>(0, frame * 6 / maxFrame, 5);
        on = (type_ == TYPE_BLINK_IN) ? alpha_ : 0;
        off = (type_ == TYPE_BLINK_IN) ? 0 : alpha_;
        if (count_ == blink[index] || prev != index) {
            count_ = 0;
            alpha = on;
        }
        if (count_ == 0) {
            alpha = on;
        } else if (count_ == 3) {
            alpha = off;
        }
        count_++;
        break;
    }
    }
    if (frame_ >= maxFrame_) {
        type_ = TYPE_NONE;
    }
    frame_++;
    return alpha;
}

bool cmn::FadeColor::isEndChangeAlpha()
{
    if (type_ == TYPE_NONE) {
        return true;
    }
    return false;
}

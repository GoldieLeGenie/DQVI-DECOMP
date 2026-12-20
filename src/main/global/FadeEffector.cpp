#include "main/global/Global.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/DssUtils.hpp"

inline bool FadeEffector::isFadeDisable()
{
    if (fadeDisable_) {
        fadeDisable_ = false;
        return true;
    }
    return false;
}

FadeEffector fadeEffector;

THUMB FadeEffector::FadeEffector()
{
    state_ = FADE_NONE;
    brightness_ = 0;
    count_ = 0;
    frames_ = 0;
    applyBrightness_ = 1;
    fadeDisable_ = 0;
}

THUMB void FadeEffector::update()
{
}

THUMB void FadeEffector::draw()
{
    count_++;
    count_ = dss::clamp<int>(count_, 0, frames_);
    brightness_ = (count_ << 4) / frames_;
    switch (state_) {
        case FADE_NONE:
            break;
        case FADE_OUT_BLACK:
            brightness_ = -brightness_;
            brightness_ = dss::clamp<int>(brightness_, -16, 0);
            break;
        case FADE_IN_BLACK:
            brightness_ -= 16;
            brightness_ = dss::clamp<int>(brightness_, -16, 0);
            break;
        case FADE_OUT_WHITE:
            break;
        case FADE_IN_WHITE:
            brightness_ = 16 - brightness_;
            break;
    }
    if (applyBrightness_) {
        setMainBrightness(brightness_);
        setSubBrightness(brightness_);
    }
}

THUMB int FadeEffector::isEnd()
{
    if (isFadeEnd()) {
        return true;
    }
    return false;
}

THUMB void FadeEffector::setFadeOutBlack(int frame, bool flag)
{
    if (!isFadeDisable()) {
        applyBrightness_ = flag;
        state_ = FADE_OUT_BLACK;
        count_ = 0;
        frames_ = frame;
        count_ = (-brightness_ * frame) / 16;
        count_ = dss::clamp<int>(count_, 0, frames_);
    }
}

THUMB void FadeEffector::setFadeOutWhite(int frame, bool flag)
{
    if (!isFadeDisable()) {
        applyBrightness_ = flag;
        state_ = FADE_OUT_WHITE;
        count_ = 0;
        frames_ = frame;
    }
}

THUMB void FadeEffector::setFadeInBlack(int frame)
{
    if (!isFadeDisable()) {
        if (state_ == FADE_OUT_BLACK) {
            state_ = FADE_IN_BLACK;
        } else if (state_ == FADE_OUT_WHITE) {
            state_ = FADE_IN_WHITE;
        } else {
            state_ = FADE_IN_BLACK;
        }
        count_ = 0;
        frames_ = frame;
    }
}

THUMB void FadeEffector::setFadeIn(int frame)
{
    if (!isFadeDisable()) {
        switch (state_) {
            case FADE_OUT_BLACK:
                state_ = FADE_IN_BLACK;
                break;
            case FADE_OUT_WHITE:
                state_ = FADE_IN_WHITE;
                break;
            default:
                state_ = FADE_IN_BLACK;
                break;
        }
        count_ = 0;
        frames_ = frame;
    }
}

THUMB int FadeEffector::isFadeEnd()
{
    if (count_ == frames_) {
        return true;
    }
    return false;
}

THUMB int FadeEffector::isFadeOutBlack()
{
    if (state_ == FADE_OUT_BLACK && brightness_ < 0) {
        return true;
    }
    return false;
}

THUMB int FadeEffector::isFadeInBlack()
{
    if (state_ == FADE_IN_BLACK && brightness_ < 0) {
        return true;
    }
    return false;
}

THUMB int FadeEffector::isFadeOutWhite()
{
    if (state_ == FADE_OUT_WHITE && brightness_ > 0) {
        return true;
    }
    return false;
}

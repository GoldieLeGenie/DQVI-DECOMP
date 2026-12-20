#pragma thumb on
#include "main/global/Global.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Sprite2D.hpp"

// DQ VI: the global sprite fade (DQ V GlobalGamePart.cpp) has its own unit.

enum FadeResult {
    FADE_RUNNING = 0,
    FADE_END = 1,
};


inline GlobalSpriteFade::GlobalSpriteFade()
{
    sprite_[0].setPosition(0, 0);
    sprite_[0].setSize(256, 192);
    sprite_[0].texture_ = NULL;
    sprite_[0].screens_ = 1;
    sprite_[0].setColor(0, 0, 0);
    sprite_[0].setPolygonID(63);
    sprite_[0].setAlpha(0);
    sprite_[0].depth_ = 0;
    sprite_[1].setPosition(0, 0);
    sprite_[1].setSize(256, 192);
    sprite_[1].texture_ = NULL;
    sprite_[1].screens_ = 2;
    sprite_[1].setColor(0, 0, 0);
    sprite_[1].setAlpha(0);
    sprite_[1].setPolygonID(63);
    sprite_[1].depth_ = 0;
    mainEnable_ = 1;
    subEnable_ = 1;
}

GlobalSpriteFade g_GlobalSpriteFade;

int GlobalSpriteFade::isEnd()
{
    return count_ != frames_ ? FADE_RUNNING : FADE_END;
}

void GlobalSpriteFade::draw()
{
}

void GlobalSpriteFade::update()
{
    count_++;
    count_ = dss::clamp<int>(count_, 0, frames_);
    alpha_ = count_ * 31 / frames_;
    switch (state_) {
    case FadeEffector::FADE_NONE:
        break;
    case FadeEffector::FADE_OUT_BLACK:
        alpha_ = 31 - alpha_;
        break;
    case FadeEffector::FADE_OUT_WHITE:
        alpha_ = 31 - alpha_;
        break;
    case 6:
        alpha_ = 31 - alpha_;
        break;
    }
    alpha_ = dss::clamp<int>(alpha_, 0, 31);
    sprite_[0].setAlpha((unsigned char)alpha_);
    sprite_[1].setAlpha((unsigned char)alpha_);
}

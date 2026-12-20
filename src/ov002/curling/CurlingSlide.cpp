#pragma thumb on
#include "ov002/curling/CurlingSlide.hpp"
#include "ov002/curling/CurlingEntityData.hpp"
#include "ov002/curling/CurlingMain.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/window/MapPoint.hpp"

static float s_maxVelocityRate = 1.5f;
const dss::Fix32 curling::CurlingSlide::MAX_VELOCITY_RATE(s_maxVelocityRate);

namespace curling {

CurlingSlide::CurlingSlide()
{
}

CurlingSlide* CurlingSlide::getSingleton()
{
    static CurlingSlide m_singleton;
    return &m_singleton;
}

CurlingSlide::~CurlingSlide()
{
}

void CurlingSlide::initialize()
{
    target_.setup();
    data_.setup();
    lastX_ = 0;
    firstTouch_ = 1;
    touchEnable_ = 1;
    turnSpeed_ = 6;
    turnSpeed2_ = 3;
    turnWidth_ = 0x19;
    turnDiff_ = 0xa;
    slowWidth_ = 0xa;
    seWidth_ = 0x28;
    velocityRate_ = 0L;
    slideTotal_ = 0;
}

void CurlingSlide::terminate()
{
    target_.cleanup();
}

void CurlingSlide::execute()
{
    if ((getDisplayFrame() & 1) && data_ov002_02139458.falling_ == 0) {
        dss::Vector2<int> touch = getTouchPosition();
        int left = 0;
        int right = 0;
        if (touch.vx >= target_.x_ - 0x40 && touch.vx <= target_.x_ + 0x40 &&
            touch.vy >= target_.y_ - 0x20 && touch.vy <= target_.y_ + 0x20) {
            int x = touch.vx - target_.x_;
            if (firstTouch_ == 1) {
                lastX_ = x;
                firstTouch_ = 0;
            }
            left = getLeftSlideWidth(x);
            right = getRightSlideWidth(x);
            lastX_ = x;
        }
        data_.add(left, right);
        slideTotal_ = slideTotal_ + (left + right);
        if (slideTotal_ > 99999) {
            slideTotal_ = 0;
        }
        if (data_.isOverCountFrame()) {
            updateStoneDirection();
            updateStoneMomentum();
            updateSlideVelocityRate();
            data_.clear();
        }
        target_.updatePosition();
    }
}

void CurlingSlide::draw()
{
    target_.draw();
}

void CurlingSlide::updateStoneDirection()
{
    int left = data_.getLeftTotal();
    int right = data_.getRightTotal();
    int turn = turnSpeed_ * 0xb6;
    int turn2 = turnSpeed2_ * 0xb6;
    if (left >= turnWidth_ && right == 0) {
        data_ov002_02139458.turnDirection(-turn);
        return;
    }
    if (left == 0 && right >= turnWidth_) {
        data_ov002_02139458.turnDirection(turn);
        return;
    }
    if (left - right >= turnDiff_) {
        data_ov002_02139458.turnDirection(-turn2);
        return;
    }
    if (right - left >= turnDiff_) {
        data_ov002_02139458.turnDirection(turn2);
    }
}

void CurlingSlide::updateStoneMomentum()
{
    int left = data_.getLeftTotal();
    int right = data_.getRightTotal();
    if (left + right <= slowWidth_) {
        data_ov002_02139458.slowDown();
        slideTotal_ = 0;
    } else if (slideTotal_ > seWidth_) {
        SoundManager::playSe(0x15a, 0);
        slideTotal_ = 0;
    }
    data_ov002_02139458.strayCheck();
}

void CurlingSlide::updateSlideVelocityRate()
{
    int total = data_.total_;
    int rate = total * 100 / (total + 400);
    velocityRate_ = MAX_VELOCITY_RATE * rate / 100;
}

void CurlingSlide::setDisplay(bool display)
{
    target_.updatePosition();
    target_.sprite_.setEnabled(display);
}

dss::Vector2<int> CurlingSlide::getTouchPosition()
{
    dss::Vector2<int> pos;
    if (touchEnable_) {
        if (g_TouchPanel.touch_) {
            pos.vx = g_TouchPanel.x_;
            pos.vy = g_TouchPanel.y_;
        } else {
            pos.vx = -1;
            pos.vy = -1;
        }
    } else {
        pos.vx = -1;
        pos.vy = -1;
    }
    return pos;
}

int CurlingSlide::getLeftSlideWidth(int x)
{
    int width = 0;
    if (x < 0) {
        if (x * lastX_ < 0) {
            width = x;
        } else {
            width = x - lastX_;
        }
    }
    return dss::abs(width);
}

int CurlingSlide::getRightSlideWidth(int x)
{
    int width = 0;
    if (x > 0) {
        if (x * lastX_ < 0) {
            width = x;
        } else {
            width = x - lastX_;
        }
    }
    return dss::abs(width);
}

CurlingSlideData::CurlingSlideData()
{
}

CurlingSlideData::~CurlingSlideData()
{
}

void CurlingSlideData::setup()
{
    count_ = 0;
    total_ = 0;
    maxCount_ = 4;
}

void CurlingSlideData::add(int left, int right)
{
    left_[count_] = left;
    right_[count_] = right;
    count_++;
    total_ = total_ + (left + right);
    if (total_ > 99999) {
        total_ = 99999;
    }
}

void CurlingSlideData::clear()
{
    for (int i = 0; i < DATA_MAX; i++) {
        left_[i] = 0;
        right_[i] = 0;
    }
    count_ = 0;
}

bool CurlingSlideData::isOverCountFrame()
{
    if (count_ >= maxCount_) {
        return true;
    }
    return false;
}

int CurlingSlideData::getLeftTotal()
{
    int total = 0;
    for (int i = 0; i < count_; i++) {
        total += left_[i];
    }
    return total;
}

int CurlingSlideData::getRightTotal()
{
    int total = 0;
    for (int i = 0; i < count_; i++) {
        total += right_[i];
    }
    return total;
}

CurlingSlideTarget::CurlingSlideTarget() : x_(0), y_(0)
{
}

CurlingSlideTarget::~CurlingSlideTarget()
{
}

void CurlingSlideTarget::setup()
{
    sprite_.loadFile("data/minigame/curling/frame.tex", 0);
    sprite_.setMainScreen();
    sprite_.setPolygonID(1);
    sprite_.setAlpha(0x1f);
    sprite_.setEnabled(0);
    x_ = 0;
    y_ = 0;
    fade_ = 0;
    fadeIn_ = 0;
    fadeCount_ = 0;
    fadeFrame_ = 4;
}

void CurlingSlideTarget::cleanup()
{
    sprite_.unload();
}

void CurlingSlideTarget::updatePosition()
{
    if (fade_) {
        if (fadeCount_ <= fadeFrame_) {
            int rate = fadeCount_ * 100 / fadeFrame_;
            int alpha;
            if (fadeIn_) {
                alpha = 0x1f * rate / 100;
            } else {
                alpha = 0x1f - 0x1f * rate / 100;
            }
            sprite_.setAlpha(alpha);
            fadeCount_++;
        } else {
            if (fadeIn_) {
                sprite_.setAlpha(0x1f);
            } else {
                sprite_.setAlpha(0);
                sprite_.setEnabled(0);
            }
            fadeCount_ = 0;
            fade_ = 0;
        }
    }
    dss::Fix32Vector3 pos(CurlingMain::getSingleton()->getStonePosition());
    setProjectedPointPos(0, pos);
    dss::Vector2<int> screen = *getProjectedPointScreenPos(0);
    x_ = screen.vx;
    y_ = screen.vy - 0x3c;
    sprite_.setPosition(x_ - 0x40, y_ - 0x20);
}

void CurlingSlideTarget::draw()
{
    setupOrtho2D();
    sprite_.draw();
}

}

#pragma ipa file
#pragma thumb on
#include "ov002/curling/CurlingShoot.hpp"
#include "ov002/curling/CurlingEntityData.hpp"
#include "ov002/curling/CurlingMain.hpp"
#include "main/dss/DssVectorDefault.hpp"

// explicit specialization: with the template of DssVectorDefault.hpp the three 0L constants come out in another .data order
template <>
inline dss::Vector3<dss::Fix16>::Vector3() : vz(0L), vy(0L), vx(0L) {}
#include "main/dss/DisplayManager.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/window/MapPoint.hpp"

namespace curling {

CurlingShoot* CurlingShoot::getSingleton()
{
    static CurlingShoot m_singleton;
    return &m_singleton;
}

CurlingShoot::~CurlingShoot()
{
}

CurlingShoot::CurlingShoot()
{
}

void CurlingShoot::initialize()
{
    basePos_ = CurlingMain::getSingleton()->getStonePosition();
    setProjectedPointPos(0, basePos_);
    sling_.setup();
    leftLine_.setup();
    rightLine_.setup();
    state_ = 0;
    returning_ = 0;
    returnCount_ = 0;
    bounceCount_ = 0;
    move_.set(0, 0, 0);
    leftPoint_.set(-1.5f, 0.5f, 0.0f);
    rightPoint_.set(1.5f, 0.5f, 0.0f);
    lineOffsetX_ = 0.68f;
    lineOffsetZ_ = 0.19f;
    maxPull_ = 1.5f;
    minPull_ = 0.5f;
    returnFrame_ = 0xa;
}

void CurlingShoot::terminate()
{
    sling_.cleanup();
}

void CurlingShoot::execute()
{
    if (getDisplayFrame() & 1) {
        dss::Vector2<int>* screen = getProjectedPointScreenPos(0);
        int stoneX = screen->vx;
        int stoneY = screen->vy;
        dss::Fix32Vector3 pos(CurlingMain::getSingleton()->getStonePosition());
        int touchX;
        int touchY;
        if (g_TouchPanel.touch_) {
            touchX = g_TouchPanel.x_;
            touchY = g_TouchPanel.y_;
        } else {
            touchX = -1;
            touchY = -1;
        }
        switch (state_) {
            case 0: {
                int dx = touchX - stoneX;
                int dy = touchY - stoneY;
                if (dx * dx + dy * dy <= 0xc4) {
                    SoundManager::playSe(0x15f, 0);
                    state_ = 1;
                }
                break;
            }
            case 1:
                if (g_TouchPanel.touch_) {
                    pos.vx = basePos_.vx + ((touchX - stoneX) << 12) / 0x1c;
                    pos.vz = basePos_.vz + ((touchY - stoneY) << 12) / 0x15;
                    CurlingMain::getSingleton()->setStonePosition(pos);
                    dss::Fix32Vector3 diff = pos - basePos_;
                    dss::Fix32 length = diff.length();
                    if (length >= maxPull_) {
                        dss::Fix32 rate = maxPull_ / length;
                        pos = basePos_ + (pos - basePos_) * rate;
                        CurlingMain::getSingleton()->setStonePosition(pos);
                    }
                    if (pos.vz < basePos_.vz) {
                        pos.vz = basePos_.vz;
                        CurlingMain::getSingleton()->setStonePosition(pos);
                    }
                } else {
                    dss::Fix32Vector3 diff = pos - basePos_;
                    dss::Fix32 lengthsq = diff.lengthsq();
                    if (lengthsq >= minPull_ * minPull_) {
                        SoundManager::playSe(0x160, 0);
                        state_ = 2;
                    } else {
                        state_ = 3;
                    }
                }
                break;
            case 2: {
                dss::Fix32Vector3 momentum(0, 0, 0);
                momentum = basePos_ - pos;
                momentum = momentum / returnFrame_;
                data_ov002_02139458.setFirstMomentum(momentum);
                move_ = momentum;
                returning_ = 1;
                state_ = 4;
                break;
            }
            case 3:
                CurlingMain::getSingleton()->setStonePosition(basePos_);
                state_ = 0;
                break;
            case 4:
                break;
        }
        updateSlidePosition();
    }
}

void CurlingShoot::draw()
{
    sling_.draw();
    dss::Fix32Vector3 slingPos(*sling_.polygon_.getPosition());
    dss::Fix32Vector3 left(slingPos);
    left.vx = left.vx - lineOffsetX_;
    left.vz = left.vz - lineOffsetZ_;
    leftLine_.setPoint(leftPoint_, left);
    dss::Fix32Vector3 right(slingPos);
    right.vx = right.vx + lineOffsetX_;
    right.vz = right.vz - lineOffsetZ_;
    rightLine_.setPoint(rightPoint_, right);
    leftLine_.draw();
    rightLine_.draw();
}

void CurlingShoot::updateSlidePosition()
{
    dss::Fix32Vector3 pos(*sling_.polygon_.getPosition());
    if (returning_) {
        if (returnCount_ < returnFrame_) {
            pos.vx = pos.vx + move_.vx;
            pos.vz = pos.vz + move_.vz;
            returnCount_++;
        } else if (bounceCount_ < 8) {
            if (bounceCount_ % 2 == 1) {
                move_ = basePos_ - pos;
                move_.vz = move_.vz + dss::Fix32(sling_.scale_);
                move_ = move_ / returnFrame_;
                pos.vx = pos.vx + move_.vx;
                pos.vz = pos.vz + move_.vz;
                returnCount_ = 0;
                bounceCount_++;
            } else {
                move_ = move_ * 1 / 2;
                pos.vx = pos.vx + move_.vx;
                pos.vz = pos.vz + move_.vz;
                returnCount_ = 0;
                bounceCount_++;
            }
        } else {
            pos.vx = basePos_.vx;
            pos.vz = basePos_.vz + dss::Fix32(sling_.scale_);
            sling_.polygon_.setPosition(dss::Fix32Vector3(pos));
            returning_ = 0;
        }
    } else if (state_ != 4) {
        dss::Fix32Vector3 stone(CurlingMain::getSingleton()->getStonePosition());
        pos.vx = stone.vx;
        pos.vz = stone.vz + dss::Fix32(sling_.scale_);
    }
    sling_.polygon_.setPosition(dss::Fix32Vector3(pos));
}

}

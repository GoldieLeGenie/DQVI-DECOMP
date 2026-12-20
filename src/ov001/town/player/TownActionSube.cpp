#pragma ipa file
#include "ov001/town/player/TownActionSube.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "main/sound/SoundManager.hpp"

#pragma thumb on

inline dss::Fix32Vector3::Fix32Vector3(const Fix32& x, const Fix32& y, const Fix32& z)
{
    vx = x;
    vy = y;
    vz = z;
}

const dss::Fix32 twn::TownActionSube::subeR((fx32)0x59a);
const dss::Fix32 twn::TownActionSube::subeSpeed((fx32)0x266);

void twn::TownActionSube::setupAction()
{
    isActionEnd_ = 0;
    count_ = 0;
    subeDir4_ = 0;
    prev_subeDir4_ = 0;
    padInput_ = 1;
    TownPlayerManager::getSingleton().setAnimation(false);
    SoundManager::playSe(0x14a, 0);
}

void twn::TownActionSube::execute()
{
    dss::Fix32Vector3 vec[4];
    vec[0] = dss::Fix32Vector3(0L, 0L, subeSpeed * -1);
    vec[1] = dss::Fix32Vector3(subeSpeed, 0L, 0L);
    vec[2] = dss::Fix32Vector3(0L, 0L, subeSpeed);
    vec[3] = dss::Fix32Vector3(subeSpeed * -1, 0L, 0L);
    dss::Fix32Vector3 subePos;
    dss::Fix32Vector3 tempPos;
    dss::Fix32 height(0L);
    tempPos = position_;
    tempPos.vy += subeR;
    TownStageManager::getSingleton()->compute(tempPos, tempPos, g_TownPlayerActionInfo.walkCollR_, g_TownPlayerActionInfo.walkSearchR_, g_TownPlayerActionInfo.walkPreCollR_, height);
    subeDir4_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(8);
    if (subeDir4_ != -1) {
        subeDir4_ = (subeDir4_ & 0xf) - 1;
        subePos = TownStageManager::getSingleton()->getHitSurfacePosByType(8);
        if (subeDir4_ == 0 || subeDir4_ == 2) {
            if (subePos.vx != position_.vx) {
                dss::Fix32 len = subePos.vx - position_.vx;
                if (dss::abs<long>(len.value) < subeSpeed.value) {
                    position_.vx += len;
                } else {
                    position_.vx += (len.value >= 0) ? subeSpeed : subeSpeed * -1;
                }
            } else {
                position_ += vec[subeDir4_];
            }
        } else {
            if (subePos.vz != position_.vz) {
                dss::Fix32 len = subePos.vz - position_.vz;
                if (dss::abs<long>(len.value) < subeSpeed.value) {
                    position_.vz += len;
                } else {
                    position_.vz += (len.value >= 0) ? subeSpeed : subeSpeed * -1;
                }
            } else {
                position_ += vec[subeDir4_];
            }
        }
    } else {
        if (count_ <= maxCount) {
            subeDir4_ = prev_subeDir4_;
            position_ += vec[subeDir4_];
        }
        count_++;
    }
    prev_subeDir4_ = subeDir4_;
    if (TownStageManager::getSingleton()->getExitIndex() != -1) {
        SoundManager::stopSeWithIndex(0x14a, 0);
    }
    if (count_ == maxCount) {
        int floor = TownStageManager::getSingleton()->getHitSurfaceIdByType(0);
        int hole = TownStageManager::getSingleton()->getHitSurfaceIdByType(0xb);
        if (floor == -1 || floor == -1 && hole != -1) {
            SoundManager::stopSeWithIndex(0x14a, 0);
            g_TownPlayerActionInfo.fallFromAction_ = 1;
            nextActionType_ = 3;
            isActionEnd_ = 1;
            return;
        }
        TownPlayerManager::getSingleton().setMoveToFirstFlag();
    } else if (count_ > maxCount) {
        if (TownPlayerManager::getSingleton().getMoveToFirstFlag() == false) {
            padInput_ = 0;
            TownPlayerManager::getSingleton().setAnimation(true);
            SoundManager::stopSeWithIndex(0x14a, 0);
            nextActionType_ = 0;
            isActionEnd_ = 1;
        }
    }
}

#pragma thumb on
#include "ov002/curling/CurlingPhase.hpp"
#include "ov002/curling/CurlingCamera.hpp"
#include "ov002/curling/CurlingEffectManager.hpp"
#include "ov002/curling/CurlingScoreDraw.hpp"
#include "ov002/curling/CurlingSlide.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/SlimeCurlingData.hpp"

namespace curling {

CurlingPhaseResult::CurlingPhaseResult()
{
}

CurlingPhaseResult::~CurlingPhaseResult()
{
}

void CurlingPhaseResult::setup(int anim, bool wait)
{
    effectId_ = -1;
    endCount_ = 0;
    gameEnd_ = 0;
    resultAnim_ = -1;
    data_ov002_02139458.skipFrame_ = 2;
    CurlingPhaseBase::setup(anim, wait);
    CurlingSlide::getSingleton()->setDisplay(false);
    dss::Fix32Vector3 pos;
    if (data_ov002_02139458.resultType_ == 0) {
        switch (data_ov002_021392c8.getCourseType()) {
            case 1:
            case 2:
                pos = data_ov002_02139458.pos_;
                pos.vz = pos.vz + dss::Fix32(data_ov002_02139458.jumpOffset_);
                if (data_ov002_021392c8.calcCircleScore(pos)) {
                    data_ov002_02139458.resultType_ = 1;
                    SoundManager::playSe(0x199, 0);
                }
                break;
            case 3:
            case 5: {
                int bust = data_ov002_021392c8.bustCount_;
                if (bust >= data_ov002_021392c8.getNeedBustCount()) {
                    data_ov002_02139458.resultType_ = 1;
                    SoundManager::playSe(0x199, 0);
                }
                break;
            }
            case 4:
                pos = data_ov002_02139458.pos_;
                pos.vz = pos.vz + dss::Fix32(data_ov002_02139458.jumpOffset_);
                if (data_ov002_021392c8.isJumpSuccess(pos)) {
                    data_ov002_02139458.resultType_ = 1;
                    SoundManager::playSe(0x199, 0);
                }
                break;
        }
    }
    if (data_ov002_02139458.resultType_ != 1) {
        data_ov002_021392c8.setScore(0);
    }
    count_ = 0;
    target_ = CurlingCamera::getSingleton()->camera_.m_camera0.getTarget();
    clear_ = 0;
    if ((int)data_ov002_021392c8.score_ >= (int)data_ov002_021392c8.needScore_) {
        clear_ = 1;
    }
    int score = data_ov002_021392c8.score_;
    if (score > status::g_SlimeCurlingData.getMaxScore(data_ov002_021392c8.courseIndex_ - 1)) {
        newRecord_ = 1;
    } else {
        newRecord_ = 0;
    }
}

void CurlingPhaseResult::execute(CurlingEntityCollection* collection)
{
    if (gameEnd_ == 0) {
        gameEnd_ = calcGameEnd();
        animStep_ = 0;
    } else {
        if (resultAnim_ != -1 && data_ov002_02139458.animationEnd_) {
            if (animStep_ == 0) {
                animStep_ = 1;
            } else {
                data_ov002_02139458.animation_ = resultAnim_;
                animStep_ = 0;
            }
        }
        if (data_ov002_02139458.resultType_ == 3) {
            collection->move();
        }
    }
    if (++count_ == 0x28 && data_ov002_02139458.resultType_ == 3) {
        SoundManager::playSe(0x138, 0);
    }
    if (count_ == 0x3c) {
        if (data_ov002_02139458.resultType_ == 1) {
            if (clear_) {
                effectId_ = CurlingEffectManager::getSingleton()->setup(0x35e, target_, true);
            } else if (newRecord_) {
                CurlingEffectManager::getSingleton()->setup(0x361, target_, true);
                CurlingScoreDraw::getSingleton()->setBlinkState(true);
                newRecord_ = 0;
            }
        } else {
            CurlingEffectManager::getSingleton()->setup(0x35f, target_, true);
        }
    }
    if (count_ == 0x78) {
        if (clear_ == 1) {
            SoundManager::playRestart(0x2a, 5);
        } else if (resultAnim_ == 7) {
            SoundManager::playRestart(0x27, 5);
        } else {
            SoundManager::playRestart(0x32, 5);
        }
    }
    if (newRecord_ && effectId_ >= 0 && CurlingEffectManager::getSingleton()->isFinish(effectId_)) {
        CurlingEffectManager::getSingleton()->cleanup(effectId_);
        CurlingEffectManager::getSingleton()->setup(0x361, target_, true);
        CurlingScoreDraw::getSingleton()->setBlinkState(true);
        newRecord_ = 0;
    }
}

int CurlingPhaseResult::isEnd(CurlingEntity* entity)
{
    if (gameEnd_ == 0) {
        return false;
    }
    if (++endCount_ >= 0xf0) {
        if (data_ov002_02139458.resultType_ != 1) {
            return true;
        }
        if (g_TouchPanel.touch_ || dss::g_Pad.edge()) {
            return true;
        }
    }
    return false;
}

int CurlingPhaseResult::calcGameEnd()
{
    if (data_ov002_02139458.resultType_ == 3) {
        return true;
    }
    if (data_ov002_02139458.resultType_ == 2) {
        return true;
    }
    if (data_ov002_02139458.launchFrameReached_ || data_ov002_021392c8.getCourseType() == 4) {
        if (data_ov002_02139458.resultType_ == 1) {
            if ((int)data_ov002_021392c8.score_ >= (int)data_ov002_021392c8.needScore_) {
                if (data_ov002_021392c8.centerCircle_ == 0 && data_ov002_021392c8.getCourseType() == 2) {
                    resultAnim_ = 7;
                } else {
                    resultAnim_ = 6;
                }
            } else {
                resultAnim_ = 7;
            }
            data_ov002_02139458.animation_ = resultAnim_;
        } else {
            data_ov002_02139458.animation_ = 0xa;
            resultAnim_ = 0xa;
        }
        data_ov002_02139458.nextAnimation_ = 8;
        return true;
    }
    return false;
}

}

#pragma ipa file
#include "ov001/town/player/TownActionRope.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/cmn/CommonActionMoveToTarget.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/fld/Coll.hpp"
#include "main/status/StageTemporary.hpp"

#pragma thumb on

inline int FldCollision::getSurfacePolyNoByType(int type)
{
    return surfacePolyNo_[type];
}

inline int twn::TownStageManager::getHitPolyNoByType(int type)
{
    return coll_.getSurfacePolyNoByType(type);
}

inline int twn::TownStageManager::getCollPolyByPolyNo(int polyNo, COLL_POLY* coll)
{
    return stage_.collGetPoly(polyNo, coll);
}

// DQ VI TownPlayerManager layout
inline int twn::TownPlayerManager::getPadInput()
{
    return *(int*)((char*)this + 0x15D8);
}

inline int twn::TownPlayerManager::getDirInput()
{
    return *(int*)((char*)this + 0x15DC);
}

namespace twn {
    const dss::Fix32 ropeDownDY((fx32)0x4cd);
    const dss::Fix32 ropeUpDY((fx32)0x59a);
    const dss::Fix32 lengthGetDown((fx32)0xe66);
    const dss::Fix32 ropeUpFixY(0.4f);
}

void twn::TownActionRope::setupAction()
{
    isActionEnd_ = 0;
    if (g_TownPlayerActionInfo.ruraFailed_ == 1) {
        moveMode_ = ROPE_MOVE;
    } else if (g_TownPlayerActionInfo.climbUp_ != 0) {
        setDefaultAction();
    } else {
        TownStageManager::getSingleton()->getHitSurfaceIdByType(6);
        dss::Fix32Vector3 surfacePos = TownStageManager::getSingleton()->getHitSurfacePosByType(6);
        dss::Fix32Vector3 surfaceDir = TownStageManager::getSingleton()->getHitSurfaceDirByType(6);
        setRopeSide();
        dss::Fix32 center = (minY_ + maxY_) / 2;
        dss::Fix32Vector3 startPos;
        if (center > position_.vy) {
            surfacePos.vy = position_.vy;
            startPos = surfacePos + surfaceDir * ropeDownDY;
            cmn::gMoveToTarget.setAction(position_, startPos, g_TownPlayerActionInfo.walkSpeed_, 0, 0, 1);
            dss::Fix32Vector3 dir = surfaceDir * -1;
            TownActionCalculate::getIdxByVec(dirIdx_, dir);
            moveMode_ = UP_SIDE_GET_ON;
        } else {
            surfacePos.vy = position_.vy;
            startPos = surfacePos + surfaceDir * ropeDownDY * -1;
            startPos.vy -= dss::Fix32(g_TownPlayerActionInfo.walkSpeed_) * 8;
            cmn::gMoveToTarget.setAction(position_, startPos, g_TownPlayerActionInfo.walkSpeed_, 0, 0, 1);
            TownActionCalculate::getIdxByVec(dirIdx_, surfaceDir);
            moveMode_ = DOWN_SIDE_GET_ON;
        }
        padInput_ = 1;
    }
    TownPlayerManager::getSingleton().setShadowExec(true);
}

void twn::TownActionRope::setDefaultAction()
{
    dss::Fix32Vector3 surfacePos = TownStageManager::getSingleton()->getHitSurfacePosByType(6);
    surfaceDir_ = TownStageManager::getSingleton()->getHitSurfaceDirByType(6);
    TownStageManager::getSingleton()->getHitSurfaceIdByType(6);
    setRopeSide();
    int ropeLink;
    if (position_.vy < (maxY_ + minY_) / 2) {
        ropeLink = true;
    }
    if (ropeLink == true) {
        surfacePos.vy = position_.vy + TownPlayerAction::rageSurfaceR;
        position_ = surfacePos + surfaceDir_ * ropeDownDY;
    } else {
        surfacePos.vy = position_.vy - TownPlayerAction::rageSurfaceR;
        position_ = surfacePos + surfaceDir_ * ropeDownDY;
    }
    dss::Fix32Vector3 tempDir = surfaceDir_ * -1;
    TownActionCalculate::getIdxByVec(dirIdx_, tempDir);
    moveMode_ = ROPE_MOVE;
}

void twn::TownActionRope::execute()
{
    switch (moveMode_) {
    case ROPE_MOVE: {
        ropeMove();
        dss::Fix32Vector3 nowPos = position_;
        ropeMoveUpdate();
        dss::Fix32Vector3 nextPos = position_;
        dss::Fix32 height(0L);
        TownStageManager::getSingleton()->compute(nowPos, nextPos, g_TownPlayerActionInfo.walkCollR_, g_TownPlayerActionInfo.walkSearchR_, dss::Fix32(g_TownPlayerActionInfo.walkCollR_) * 2, height);
        if (TownStageManager::getSingleton()->getHitSurfaceIdByType(5) != -1 && g_StageTemporary.idoLinkInFlag_ == 1) {
            g_StageTemporary.idoLinkOutFlag_ = 1;
        }
        break;
    }
    case DOWN_SIDE_GET_ON:
    case UP_SIDE_GET_ON:
        cmn::gMoveToTarget.execute();
        if (cmn::gMoveToTarget.update() != -1) {
            moveMode_ = ROPE_MOVE;
            padInput_ = 0;
        }
        break;
    case DOWN_SIDE_GET_OFF:
    case UP_SIDE_GET_OFF:
        cmn::gMoveToTarget.execute();
        if (cmn::gMoveToTarget.update() != -1) {
            padInput_ = 0;
            cmn::g_cmnPartyInfo.startPos_ = cmn::g_cmnPartyInfo.position_;
            nextActionType_ = 0;
            isActionEnd_ = 1;
        }
        break;
    }
}

void twn::TownActionRope::setRopeSide()
{
    COLL_POLY coll;
    int polyNo = TownStageManager::getSingleton()->getHitPolyNoByType(6);
    if (TownStageManager::getSingleton()->getCollPolyByPolyNo(polyNo, &coll)) {
        minY_.value = coll.vertex[0].y;
        maxY_.value = coll.vertex[0].y;
        for (int i = 1; i < 4; i++) {
            if (coll.vertex[i].y < minY_.value) {
                minY_.value = coll.vertex[i].y;
            }
            if (coll.vertex[i].y > maxY_.value) {
                maxY_.value = coll.vertex[i].y;
            }
        }
    }
}

void twn::TownActionRope::ropeMove()
{
    int padInput = TownPlayerManager::getSingleton().getPadInput();
    int dirInput = TownPlayerManager::getSingleton().getDirInput();
    if (padInput) {
        switch (dirInput) {
        case 0:
            position_.vy += TownPlayerAction::ropeSpeed;
            break;
        case 0x8000:
            position_.vy -= TownPlayerAction::ropeSpeed;
            break;
        }
    }
}

void twn::TownActionRope::ropeMoveUpdate()
{
    dss::Fix32Vector3 playerDir;
    dss::Fix32Vector3 target;
    dss::Fix32Vector3 pos;
    dss::Fix32 height;
    TownActionCalculate::getDirByIdx(dirIdx_, playerDir);
    int padInput = TownPlayerManager::getSingleton().getPadInput();
    int dirInput = TownPlayerManager::getSingleton().getDirInput();
    if (padInput != 0) {
        if (position_.vy <= minY_ + ropeUpDY && dirInput == 0x8000) {
            target = position_ + playerDir * ropeDownDY * -1;
            cmn::gMoveToTarget.setAction(position_, target, g_TownPlayerActionInfo.walkSpeed_, 0, 0, 0);
            moveMode_ = DOWN_SIDE_GET_OFF;
            TownPlayerManager::getSingleton().setShadowExec(false);
            padInput_ = 1;
            return;
        }
        if (position_.vy >= (maxY_ + minY_) / 2 && dirInput == 0) {
            target = position_ + playerDir;
            target.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
            TownStageManager::getSingleton()->compute(target, target, ropeUpFixY, ropeUpFixY, ropeUpFixY * 2, height);
            target.vy += height - dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
            if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0) != -1) {
                pos = TownStageManager::getSingleton()->getHitSurfacePosByType(0);
                if (position_.vy > pos.vy && pos.vy > (maxY_ + minY_) / 2) {
                    cmn::gMoveToTarget.setAction(position_, target, g_TownPlayerActionInfo.walkSpeed_, 0, 0, 0);
                    moveMode_ = UP_SIDE_GET_OFF;
                    TownPlayerManager::getSingleton().setShadowExec(false);
                    padInput_ = 1;
                }
            }
        }
    }
}

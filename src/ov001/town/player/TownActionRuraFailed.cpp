#include "ov001/town/player/TownActionRuraFailed.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include "main/cmn/CommonActionMoveToTarget.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/text/TextAPI.hpp"

#pragma thumb on

inline void status::MenuStatusWork::setActorIndex(short actor)
{
    actorIndex_ = actor;
}

// DQ VI TownPlayerManager layout
inline twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerManager::getActionType()
{
    return *(TOWN_PLAYER_ACTION_TYPE*)((char*)this + 0x15E0);
}

inline void twn::TownPlayerManager::setEffectPosFlag(bool flag)
{
    *(int*)((char*)this + 0x152C) = flag;
}

inline void twn::TownPlayerManager::setEffectPos(dss::Fix32Vector3& pos)
{
    *(dss::Fix32Vector3*)((char*)this + 0x1548) = pos;
}

void twn::TownActionRuraFailed::setupAction()
{
    cmn::g_cmnPartyInfo.menuAction_ = 0;
    isActionEnd_ = 0;
    padInput_ = 1;
    prev_dirIdx_ = dirIdx_;
    dss::Fix32Vector3 target = position_;
    startPos_ = position_;
    tempPos_ = position_;
    target.vy.value += 0x1000;
    cmn::gMoveToTarget.setAction(position_, target, TownPlayerAction::ruraSpeed, 0, 0, 8);
    TownCamera::getSingleton()->setCameraLock(true);
    TownPlayerManager::getSingleton().setShadowExec(true);
    if (cmn::g_cmnPartyInfo.rideOnType_ == 2) {
        TownPlayerManager::getSingleton().setPartyToFirst(position_);
    }
    dirIdx_ = prev_dirIdx_;
    mode_ = FAILED_RURA_UP1;
    nextActionType_ = TownPlayerManager::getSingleton().getActionType();
    SoundManager::playSe(0x23b, 0);
    TownPlayerManager::getSingleton().setEffectPos(position_);
    TownPlayerManager::getSingleton().setEffectPosFlag(true);
}

void twn::TownActionRuraFailed::endAction()
{
    g_TownPlayerActionInfo.ruraFailed_ = 1;
}

void twn::TownActionRuraFailed::execute()
{
    position_ = tempPos_;
    switch (mode_) {
    case FAILED_RURA_UP1:
    case FAILED_RURA_UP2:
    case FAILED_RURA_DOWN1:
    case FAILED_RURA_DOWN2:
        cmn::gMoveToTarget.execute();
        break;
    case FAILED_RURA_TOP:
        counter_++;
        break;
    }
    static const dss::Fix32 dy((fx32)0x3000);
    dss::Fix32Vector3 pos;
    if (cmn::gMoveToTarget.update() != -1) {
        switch (mode_) {
        case FAILED_RURA_UP1:
            mode_ = FAILED_RURA_UP2;
            pos = tempPos_;
            pos.vy += dy;
            cmn::gMoveToTarget.setAction(tempPos_, pos, TownPlayerAction::ruraSpeed, 0, 0, 8);
            break;
        case FAILED_RURA_UP2:
            TownCamera::getSingleton()->setShake(2, 6);
            TownPlayerManager::getSingleton().setMoveToFirstFlag();
            counter_ = 0;
            mode_ = FAILED_RURA_TOP;
            SoundManager::stopSeWithIndex(0x23b, 0);
            SoundManager::playSe(0x14c, 0);
            break;
        case FAILED_RURA_TOP:
            if (counter_ > 0x3c) {
                mode_ = FAILED_RURA_DOWN1;
                pos = startPos_;
                pos.vy.value += 0x1000;
                cmn::gMoveToTarget.setAction(tempPos_, pos, g_TownPlayerActionInfo.walkSpeed_, 0, 0, 8);
            }
            break;
        case FAILED_RURA_DOWN1:
            switch (nextActionType_) {
            case 5:
                cmn::gMoveToTarget.setAction(tempPos_, startPos_, g_TownPlayerActionInfo.walkSpeed_, 1, 2, 8);
                break;
            case 6:
                cmn::gMoveToTarget.setAction(tempPos_, startPos_, g_TownPlayerActionInfo.walkSpeed_, 1, 1, 8);
                break;
            default:
                cmn::gMoveToTarget.setAction(tempPos_, startPos_, g_TownPlayerActionInfo.walkSpeed_, 1, 0, 8);
                break;
            }
            mode_ = FAILED_RURA_DOWN2;
            break;
        case FAILED_RURA_DOWN2:
            TextAPI::setMACRO0(1, 0x50000000, status::g_MenuStatusWork.actorIndex_);
            status::g_MenuStatusWork.setActorIndex(0);
            TownWindowSystem::getSingleton().openSystemMessage();
            TownWindowSystem::getSingleton().addCommonMessage(0xc4176);
            padInput_ = 0;
            TownPlayerManager::getSingleton().setShadowExec(false);
            TownCamera::getSingleton()->setCameraLock(false);
            TownPlayerManager::getSingleton().setEffectPosFlag(false);
            isActionEnd_ = 1;
            break;
        }
    }
    dirIdx_ = prev_dirIdx_;
    TownPlayerManager::getSingleton().setEffectPos(position_);
    tempPos_ = position_;
    position_ = startPos_;
}

#pragma thumb on
#pragma ipa file
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownDamageFloor.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/player/TownPlayerActionCheck.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/player/gimmick/TownGimmickManager.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/Global.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageTemporary.hpp"

const dss::Fix32 twn::TownPlayerAction::rageSurfaceR(0x1800);
const dss::Fix32 twn::TownPlayerAction::objectR(0x59a);
const dss::Fix32 twn::TownPlayerAction::fixR(0x571);
const dss::Fix32 twn::TownPlayerAction::ropeSpeed(0x19a);
const dss::Fix32 twn::TownPlayerAction::fallH(0x1000);
const dss::Fix32 twn::TownPlayerAction::kaidanR(0x99a);
const dss::Fix32 twn::TownPlayerAction::shipCollR(0x1400);
const dss::Fix32 twn::TownPlayerAction::shipSpeed(0x171);
const dss::Fix32 twn::TownPlayerAction::getOnOffSpeed(0x11f);
const dss::Fix32 twn::TownPlayerAction::shipCtrLen(0x1ccd);
const dss::Fix32 twn::TownPlayerAction::walkCtrLen(0x199a);
const dss::Fix32 twn::TownPlayerAction::ruraSpeed(0x333);
const dss::Fix32 twn::TownPlayerAction::talkR(0x1000);
const dss::Fix32 twn::TownPlayerAction::talkRR(0x1000);
const dss::Fix32 twn::TownPlayerAction::changePreR(0x948);
const dss::Fix32 twn::TownPlayerAction::fallStartFix(0x2000);

// Unreferenced (dead-stripped): only reshapes mwcc's sorted .data list to the ROM order of the statics above.
char TownPlayerAction_unusedPad[8];

twn::TownPlayerAction::TownPlayerAction()
{
}

twn::TownPlayerAction::~TownPlayerAction()
{
}

void twn::TownPlayerAction::setup()
{
    actionType_ = ACTION_TYPE_WALK;
    prevType_ = ACTION_TYPE_WALK;
    initialize();
    g_TownPlayerActionCheck.initialize();
    g_TownPlayerActionInfo.initialize();
    TownGimmickManager::getSingleton().initialize();
    g_TownPlayerActionUtil.setupIkadaObject();
    g_TownPlayerActionUtil.setupShipObject();
    actionRegist(ACTION_TYPE_WALK, &townActionWalk_);
    actionRegist(ACTION_TYPE_KAIDAN, &townActionKaidan_);
    actionRegist(ACTION_TYPE_FALL, &townActionFall_);
    actionRegist(ACTION_TYPE_SUBE, &townActionSube_);
    actionRegist(ACTION_TYPE_ROPE, &townActionRope_);
    actionRegist(ACTION_TYPE_SHIP, &townActionShip_);
    actionRegist(ACTION_TYPE_IKADA, &townActionIkada_);
    actionRegist(ACTION_TYPE_DOOR, &townActionDoor_);
    actionRegist(ACTION_TYPE_RURA, &townActionRura_);
    actionRegist(ACTION_TYPE_RURA_FAILED, &townActionRuraFailed_);
    actionRegist(ACTION_TYPE_ICE, &townActionIce_);
    actionRegist(ACTION_TYPE_KAIFUKU, &townActionKaifuku_);
    actionRegist(ACTION_TYPE_GIMMICK, &townActionGimmick_);
    actionRegist(ACTION_TYPE_KAIDAN_DOWN, &townActionKaidanDown_);
    actionRegist(ACTION_TYPE_CLIMB, &townActionClimb_);
    actionRegist(ACTION_TYPE_SPA, &townActionSpa_);
    actionRegist(ACTION_TYPE_JUMP, &townActionJump_);
    setVehicle();
    actionType_ = getStartAction(setupPosition(getStartPosType()));
    prevType_ = actionType_;
    actions_[actionType_]->setupAction();
    TownDamageFloor::getSingleton().setup();
    g_TownPlayerActionUtil.setupDoorObject();
    switch (actionType_) {
    case ACTION_TYPE_SHIP:
        TownPlayerManager::getSingleton().setDrawPartyNone();
        break;
    case ACTION_TYPE_IKADA:
        TownPlayerManager::getSingleton().setPartyDrawOne();
        break;
    default:
        if (g_StageTemporary.battleReturnFlag_ == 0 && cmn::g_cmnPartyInfo.prevLocation_ == 0 && status::PartyStatusUtility::separateFlag_ == 0) {
            TownPlayerManager::getSingleton().setStartEraseParty();
        }
        break;
    }
    g_TownPlayerActionInfo.climbUp_ = 0;
    g_StageTemporary.setFallFlag(false);
}

void twn::TownPlayerAction::cleanup()
{
}

void twn::TownPlayerAction::execute()
{
    actions_[actionType_]->execute();
}

void twn::TownPlayerAction::update()
{
    prevType_ = actionType_;
    cmn::ActionBase* action = actions_[actionType_];
    TOWN_PLAYER_ACTION_TYPE next;
    if (action->isActionEnd_ != 0) {
        next = (TOWN_PLAYER_ACTION_TYPE)action->nextActionType_;
    } else {
        next = getNextAction(actionType_);
    }
    if (next != ACTION_TYPE_NONE) {
        actions_[actionType_]->endAction();
        actions_[next]->setupAction();
        actionType_ = next;
        g_TownPlayerActionInfo.climbUp_ = 0;
        g_TownPlayerActionInfo.ruraFailed_ = 0;
    }
    cmn::g_cmnPartyInfo.menuAction_ = 0;
}

int twn::TownPlayerAction::isRemote()
{
    return cmn::ActionBase::padInput_;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::getStartAction(TOWN_START_POS_TYPE type)
{
    TOWN_PLAYER_ACTION_TYPE action = ACTION_TYPE_WALK;
    g_TownPlayerActionInfo.climbUp_ = 1;
    switch (type) {
    case START_POS_FALL:
        action = ACTION_TYPE_FALL;
        break;
    case START_POS_FALL_DOWN:
        action = ACTION_TYPE_FALL;
        break;
    case START_POS_ROPE:
        action = ACTION_TYPE_ROPE;
        break;
    case START_POS_CLIMB:
        g_TownPlayerActionInfo.climbUp_ = 0;
        action = ACTION_TYPE_CLIMB;
        break;
    default:
        if (cmn::g_cmnPartyInfo.isOnIce_ == 1) {
            action = ACTION_TYPE_ICE;
            break;
        }
        if (cmn::g_cmnPartyInfo.rideOnType_ == 2) {
            if (TownStageManager::getSingleton()->getObjectIDfromMapUid(500) != -1) {
                action = ACTION_TYPE_SHIP;
                break;
            }
            if (TownStageManager::getSingleton()->getObjectIDfromMapUid(0x1ea) != -1) {
                action = ACTION_TYPE_IKADA;
                break;
            }
        }
        if (g_TownPlayerActionUtil.isKaidanDown() == true) {
            action = ACTION_TYPE_KAIDAN_DOWN;
        }
        g_TownPlayerActionInfo.climbUp_ = 0;
        break;
    }
    return action;
}

twn::TOWN_START_POS_TYPE twn::TownPlayerAction::getStartPosType()
{
    if (g_StageTemporary.idoLinkOutFlag_ == 1 && g_StageTemporary.idoLinkInFlag_ == 1) {
        return START_POS_IDO_LINK;
    }
    if (cmn::g_cmnPartyInfo.isClimbing_ == 1) {
        return START_POS_CLIMB;
    }
    if (g_StageTemporary.getFallFlag() == 1) {
        return START_POS_FALL;
    }
    if (g_StageTemporary.battleReturnFlag_ == 1 || cmn::g_cmnPartyInfo.prevLocation_ == 1) {
        return START_POS_KEEP;
    }
    return START_POS_NORMAL;
}

twn::TOWN_START_POS_TYPE twn::TownPlayerAction::setupPosition(TOWN_START_POS_TYPE type)
{
    dss::Fix32Vector3 pos(cmn::g_cmnPartyInfo.position_);
    dss::Fix32Vector3 newPos(pos);
    dss::Fix32 height(0L);
    short dirIdx = cmn::g_cmnPartyInfo.dirIdx_;
    switch (type) {
    case START_POS_IDO_LINK:
        pos = g_StageTemporary.idoLinkPos_;
        dirIdx = g_StageTemporary.idoLinkDir_;
        g_StageTemporary.idoLinkOutFlag_ = 0;
        g_StageTemporary.idoLinkInFlag_ = 0;
        TownStageManager::getSingleton()->compute(pos, pos, dss::Fix32(g_TownPlayerActionInfo.walkCollR_), changePreR, changePreR, height);
        g_TownPlayerActionInfo.surfaceId5_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(5);
        break;
    case START_POS_FALL:
        pos.vy += fallStartFix;
        break;
    case START_POS_CLIMB:
    case START_POS_KEEP:
        TownStageManager::getSingleton()->compute(newPos, newPos, dss::Fix32(g_TownPlayerActionInfo.walkCollR_), changePreR, changePreR, height);
        g_TownPlayerActionInfo.setAllMoveInfo();
        break;
    case START_POS_NORMAL:
        if (cmn::g_BasicMapLink.linkType_ != 0) {
            newPos = cmn::g_BasicMapLink.getLinkEndPosition(pos);
            dirIdx = cmn::g_BasicMapLink.getLinkEndDirection(dirIdx);
            cmn::g_BasicMapLink.linkType_ = 0;
        }
        newPos = TownStageManager::getSingleton()->compute(newPos, newPos, dss::Fix32(g_TownPlayerActionInfo.walkCollR_), changePreR, changePreR, height);
        if (g_StageTemporary.returnGame_ == 2) {
            g_TownPlayerActionInfo.setAllMoveInfo();
        }
        if (height < fallH * -3 && TownStageManager::getSingleton()->coll_.floorPolygonNo_ != -1 &&
            TownStageManager::getSingleton()->getHitSurfaceIdByType(6) == -1) {
            type = START_POS_FALL_DOWN;
        } else if (TownStageManager::getSingleton()->getHitSurfaceIdByType(6) != -1) {
            type = START_POS_ROPE;
        } else {
            newPos.vy = newPos.vy + height - dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
        }
        pos = newPos;
        break;
    }
    cmn::g_cmnPartyInfo.position_ = pos;
    cmn::g_cmnPartyInfo.dirIdx_ = dirIdx;
    return type;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::getNextAction(TOWN_PLAYER_ACTION_TYPE type)
{
    switch (type) {
    case ACTION_TYPE_WALK:
        return walkNext();
    case ACTION_TYPE_ROPE:
        return ropeNext();
    case ACTION_TYPE_SUBE:
        return subeNext();
    case ACTION_TYPE_FALL:
        return fallNext();
    case ACTION_TYPE_KAIDAN:
        return kaidanNext();
    case ACTION_TYPE_SHIP:
        return shipNext();
    case ACTION_TYPE_IKADA:
        return ikadaNext();
    case ACTION_TYPE_DOOR:
        return doorNext();
    case ACTION_TYPE_RURA:
        return ruraNext();
    case ACTION_TYPE_RURA_FAILED:
        return rufaFailedNext();
    case ACTION_TYPE_ICE:
        return iceNext();
    case ACTION_TYPE_GIMMICK:
        return gimmickNext();
    case ACTION_TYPE_KAIFUKU:
        return ACTION_TYPE_NONE;
    case ACTION_TYPE_KAIDAN_DOWN:
        return kaidanDownNext();
    case ACTION_TYPE_CLIMB:
        return climbNext();
    case ACTION_TYPE_SPA:
        return ACTION_TYPE_NONE;
    case ACTION_TYPE_JUMP:
        return jumpNext();
    }
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::walkNext()
{
    if (g_TownPlayerActionCheck.isActionRuraSuccess()) {
        return ACTION_TYPE_RURA;
    }
    if (g_TownPlayerActionCheck.isRuraFailedAction()) {
        return ACTION_TYPE_RURA_FAILED;
    }
    if (g_TownPlayerActionCheck.isClimbAction()) {
        return ACTION_TYPE_CLIMB;
    }
    if (g_TownPlayerActionCheck.isFlallAction()) {
        return ACTION_TYPE_FALL;
    }
    if (g_TownPlayerActionCheck.isActionKaidanUp()) {
        return ACTION_TYPE_KAIDAN;
    }
    if (g_TownPlayerActionCheck.isSubeAction()) {
        return ACTION_TYPE_SUBE;
    }
    if (g_TownPlayerActionCheck.isRopeAction()) {
        return ACTION_TYPE_ROPE;
    }
    if (g_TownPlayerActionCheck.isShipAction()) {
        return ACTION_TYPE_SHIP;
    }
    if (g_TownPlayerActionCheck.isIkadaAction()) {
        return ACTION_TYPE_IKADA;
    }
    if (g_TownPlayerActionCheck.isDoorAction()) {
        return ACTION_TYPE_DOOR;
    }
    if (g_TownPlayerActionCheck.isActionIce()) {
        return ACTION_TYPE_ICE;
    }
    if (g_TownPlayerActionCheck.isKaifukuAction()) {
        return ACTION_TYPE_KAIFUKU;
    }
    if (g_TownPlayerActionCheck.isGimmick()) {
        return ACTION_TYPE_GIMMICK;
    }
    if (g_TownPlayerActionCheck.isSpa()) {
        return ACTION_TYPE_SPA;
    }
    if (g_TownPlayerActionCheck.isJump()) {
        return ACTION_TYPE_JUMP;
    }
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::ropeNext()
{
    if (g_TownPlayerActionCheck.isActionRuraSuccess()) {
        return ACTION_TYPE_RURA;
    }
    if (g_TownPlayerActionCheck.isRuraFailedAction()) {
        return ACTION_TYPE_RURA_FAILED;
    }
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::subeNext()
{
    if (g_TownPlayerActionCheck.isFlallAction()) {
        return ACTION_TYPE_FALL;
    }
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::fallNext()
{
    if (g_TownPlayerActionCheck.isClimbAction()) {
        return ACTION_TYPE_CLIMB;
    }
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::kaidanNext()
{
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::shipNext()
{
    if (g_TownPlayerActionCheck.isActionRuraSuccess()) {
        return ACTION_TYPE_RURA;
    }
    if (g_TownPlayerActionCheck.isRuraFailedAction()) {
        return ACTION_TYPE_RURA_FAILED;
    }
    if (g_TownPlayerActionCheck.isDoorAction()) {
        return ACTION_TYPE_DOOR;
    }
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::ikadaNext()
{
    if (g_TownPlayerActionCheck.isActionRuraSuccess()) {
        return ACTION_TYPE_RURA;
    }
    if (g_TownPlayerActionCheck.isRuraFailedAction()) {
        return ACTION_TYPE_RURA_FAILED;
    }
    if (g_TownPlayerActionCheck.isDoorAction()) {
        return ACTION_TYPE_DOOR;
    }
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::doorNext()
{
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::ruraNext()
{
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::rufaFailedNext()
{
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::iceNext()
{
    if (g_TownPlayerActionCheck.isFlallAction()) {
        return ACTION_TYPE_FALL;
    }
    if (g_TownPlayerActionCheck.isActionKaidanUp()) {
        return ACTION_TYPE_KAIDAN;
    }
    if (g_TownPlayerActionCheck.isDoorAction()) {
        return ACTION_TYPE_DOOR;
    }
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::gimmickNext()
{
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::kaidanDownNext()
{
    if (g_TownPlayerActionCheck.isActionRuraSuccess()) {
        return ACTION_TYPE_RURA;
    }
    if (g_TownPlayerActionCheck.isRuraFailedAction()) {
        return ACTION_TYPE_RURA_FAILED;
    }
    if (g_TownPlayerActionCheck.isActionKaidanUp()) {
        return ACTION_TYPE_KAIDAN;
    }
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::climbNext()
{
    if (g_TownPlayerActionCheck.isActionRuraSuccess()) {
        return ACTION_TYPE_RURA;
    }
    if (g_TownPlayerActionCheck.isFlallAction()) {
        g_TownPlayerActionInfo.fallFromAction_ = 1;
        return ACTION_TYPE_FALL;
    }
    return ACTION_TYPE_NONE;
}

twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerAction::jumpNext()
{
    if (g_TownPlayerActionCheck.isFlallAction()) {
        g_TownPlayerActionInfo.fallFromAction_ = 1;
        return ACTION_TYPE_FALL;
    }
    if (g_TownPlayerActionCheck.isJump()) {
        return ACTION_TYPE_JUMP;
    }
    return ACTION_TYPE_NONE;
}

void twn::TownPlayerAction::setVehicle()
{
    if (cmn::g_cmnPartyInfo.keepRideOn_ == 1) {
        cmn::g_cmnPartyInfo.keepRideOn_ = 0;
    } else if (g_Global.nextMapNameId == 0x4f7) {
        cmn::g_cmnPartyInfo.rideOnType_ = 2;
    }
}

void twn::TownPlayerAction::execCollision()
{
}

void twn::TownPlayerAction::execMove()
{
}

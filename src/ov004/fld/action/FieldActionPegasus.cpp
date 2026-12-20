#pragma ipa file
#include "ov004/fld/FieldAction.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/cmn/PartyMoveAction.hpp"
#include "main/sound/SoundManager.hpp"
#include "ov004/fld/FieldParty.hpp"
#include "ov004/fld/FieldPartyDraw.hpp"
#include "ov004/fld/FieldPlayerDoku.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldPlayerUtility.hpp"
#include "ov004/fld/FieldStage.hpp"
#include "ov004/fld/FieldSystem.hpp"
#include "ov004/fld/FieldVehicleManager.hpp"

#pragma thumb on

inline void cmn::PartyMoveAction::setSpeed(dss::Fix32 speed)
{
    memberSpeed_ = speed;
}

inline fld::FieldSystemScript& fld::FieldSystem::getScriptSystem()
{
    return *(FieldSystemScript*)((char*)this + 0x79C);
}

const dss::Fix32 fld::FieldActionPegasus::moveRateNormal(0x1800);
const dss::Fix32 fld::FieldActionPegasus::moveRateXY(0x14cd);

void fld::FieldActionPegasus::setupAction()
{
    state_ = PEGASUS_START;
    counter_ = 0;
    isActionEnd_ = 0;
    moveVec_.set(0, 0, 0);
    FieldVehiclePegasus* pegasus = FieldVehicleManager::getSingleton()->getPegasus();
    if (g_FieldPlayerInfo.isDefaultAction() == true) {
        state_ = PEGASUS_MOVE;
        pegasus->drawHeight_ = 0x30;
        pegasus->setDisplay(1);
        pegasus->setRideVehicle(true);
        pegasus->setupCartShadow();
        FieldStage::getSingleton()->fieldData.offset_ = 0x20;
        partyDraw_->setDrawNone();
        SoundManager::stopBgm(0);
        SoundManager::fieldPlay(0x19);
        party_->setSpeed(moveRateNormal * g_FieldPlayerInfo.getBalSpeed());
    } else if (g_FieldPlayerInfo.pegasusCall_ == 1) {
        pegasus->setRideVehicle(true);
        pegasus->setupCartShadow();
        pegasus->setDisplay(1);
        pegasus->setPosition(position_);
        pegasus->setDirection(dirIdx_);
        partyDraw_->setDrawNone();
        state_ = PEGASUS_LANDING_START;
        padInput_ = 1;
        party_->setSpeed(moveRateNormal);
    } else {
        state_ = PEGASUS_START;
        padInput_ = 1;
        party_->LRreset_ = 1;
        cmn::PartyMoveAction::state_ = cmn::PartyMoveAction::MOVE_TO_FIRST;
        SoundManager::stopBgm(0x14);
    }
    FieldPlayerDoku::getSingleton().resetMemberColor();
    FieldPlayerDoku::getSingleton().clear();
    FieldPlayerDoku::getSingleton().clearMove();
    cmn::g_cmnPartyInfo.menuAction_ = 0;
    cmn::g_cmnPartyInfo.rideOnType_ = 6;
    g_FieldPlayerInfo.rideType_ = 6;
    g_FieldPlayerInfo.getWalkR();
}

void fld::FieldActionPegasus::endAction()
{
    cmn::g_BasicMapLink.moveLink_ = 1;
    g_FieldPlayerInfo.vehicleSearchLock_ = 1;
    g_FieldPlayerInfo.getOnShipLock_ = 1;
    cmn::g_cmnPartyInfo.rideOnType_ = 0;
    FieldVehiclePegasus* pegasus = FieldVehicleManager::getSingleton()->getPegasus();
    if (pegasus->rideVehicle_ == 1) {
        pegasus->setRideVehicle(false);
        pegasus->cleanupCartShadow();
    }
    party_->setSpeed(g_FieldPlayerInfo.getSpeed());
}

void fld::FieldActionPegasus::execute()
{
    FieldVehiclePegasus* pegasus = FieldVehicleManager::getSingleton()->getPegasus();
    switch (state_) {
    case PEGASUS_START:
        if (FieldPlayerManager::getSingleton().getMoveToFirstFlag()) {
            break;
        }
        setCarrierPos(0L);
        pegasus->setDirection(dirIdx_);
        partyDraw_->setDrawNone();
        pegasus->setDisplay(1);
        pegasus->setRideVehicle(true);
        pegasus->setupCartShadow();
        state_ = PEGASUS_RISE_UP;
        counter_ = 0;
        SoundManager::fieldPlay(0x19);
        party_->setSpeed(moveRateNormal * g_FieldPlayerInfo.getBalSpeed());
        break;
    case PEGASUS_RISE_UP: {
        doragonMove(dirIdx_);
        pegasus->setDirection(dirIdx_);
        pegasus->drawHeight_ = counter_;
        setCarrierPos(0L);
        int offset = (counter_ << 5) / 0x30;
        FieldStage::getSingleton()->fieldData.offset_ = offset;
        counter_++;
        if (counter_ > 0x30) {
            padInput_ = 0;
            state_ = PEGASUS_MOVE;
        }
        break;
    }
    case PEGASUS_MOVE:
        if (cmn::g_cmnPartyInfo.menuAction_ == 0x14) {
            state_ = PEGASUS_WARP;
            cmn::g_cmnPartyInfo.menuAction_ = 0;
            pegasus->startWarpAnimation();
            party_->moveAllPlayerToFirst();
            dirIdx_ = 4;
            padInput_ = 1;
            setCarrierPos(0L);
            break;
        }
        if (cmn::g_cmnPartyInfo.menuAction_ == 0x16) {
            state_ = PEGASUS_GET_DOWN;
            counter_ = 0x30;
            padInput_ = 1;
            cmn::g_cmnPartyInfo.menuAction_ = 0;
            setCarrierPos(0L);
            SoundManager::stopBgm(0x14);
            break;
        }
        if (FieldSystem::getSingleton()->getScriptSystem().isEventLock() == false) {
            doragonMove(-1);
        }
        setCarrierPos(0L);
        pegasus->setDirection(dirIdx_);
        break;
    case PEGASUS_GET_DOWN: {
        pegasus->drawHeight_ = counter_;
        setCarrierPos(0L);
        FieldStage::getSingleton()->fieldData.offset_ = 0;
        int offset = (counter_ << 5) / 0x30;
        FieldStage::getSingleton()->fieldData.offset_ = offset;
        counter_--;
        if (counter_ <= 0) {
            state_ = PEGASUS_GET_OFF;
            party_->moveAllPlayerToFirst();
            party_->setSpeed(g_FieldPlayerInfo.getSpeed());
        }
        break;
    }
    case PEGASUS_GET_OFF:
        if (cmn::PartyMoveAction::state_ != cmn::PartyMoveAction::MOVE_TO_FIRST) {
            partyDraw_->resetDrawCount();
            party_->setAllPlayerAtFirst();
            pegasus->setDisplay(0);
            pegasus->setRideVehicle(false);
            pegasus->cleanupCartShadow();
            padInput_ = 0;
            isActionEnd_ = 1;
            nextActionType_ = 0;
            SoundManager::fieldPlay(FieldSystem::getFloorBgmIndex());
        }
        pegasus->setDirection(dirIdx_);
        setCarrierPos(0L);
        break;
    case PEGASUS_WARP:
        setCarrierPos(0L);
        party_->setMemberDir(2, 4);
        if (pegasus->isEndWarp() == true) {
            dss::Fix32Vector3 pos(0, 0, 0);
            cmn::g_BasicMapLink.setDirectFieldSymbol(0x120, pos);
            cmn::g_cmnPartyInfo.menuAction_ = 0x1c;
        }
        break;
    case PEGASUS_LANDING_START:
        dirIdx_ = 0;
        party_->setAllMemberPos(position_, dirIdx_);
        setCarrierPos(1L);
        counter_++;
        if (counter_ >= 2) {
            pegasus->startLandingAnimation();
            state_ = PEGASUS_LANDING;
            counter_ = 0;
        }
        break;
    case PEGASUS_LANDING:
        setCarrierPos(10L);
        if (pegasus->isEndWarp() == true) {
            if (counter_ >= 4) {
                state_ = PEGASUS_GET_OFF;
                party_->setAllPlayerAtFirst();
            }
            counter_++;
        }
        break;
    }
}

void fld::FieldActionPegasus::setCarrierPos(dss::Fix32 height)
{
    FieldVehiclePegasus* pegasus = FieldVehicleManager::getSingleton()->getPegasus();
    dss::Fix32Vector3 pos = position_;
    cmn::wrapFieldPosition(pos.vx, pos.vy);
    pegasus->setPosition(pos);
    dss::Fix32Vector3 cart = party_->getMemberPos(1);
    cart.vy += height;
    cmn::wrapFieldPosition(cart.vx, cart.vy);
    party_->setMemberPos(2, cart);
    pegasus->setCartPosition(cart);
    pegasus->cartDir_ = party_->getMemberDir(1);
}

void fld::FieldActionPegasus::doragonMove(short dir)
{
    endlessMove((dss::Fix32&)dss::Fix32(moveRateNormal), (dss::Fix32&)dss::Fix32(moveRateXY), dir);
    position_ = positionN_;
}

bool fld::FieldActionPegasus::isGetOff()
{
    return g_FieldPlayerUtility.isGetOffToWalk(position_);
}

int fld::FieldActionPegasus::search()
{
    return 0;
}

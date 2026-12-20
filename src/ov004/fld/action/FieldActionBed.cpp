#pragma ipa file
#include "ov004/fld/FieldAction.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonActionMoveToTarget.hpp"
#include "main/cmn/CommonParticleEmitter.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/Global.hpp"
#include "main/sound/SoundManager.hpp"
#include "ov004/fld/FieldCollMapManager.hpp"
#include "ov004/fld/FieldParty.hpp"
#include "ov004/fld/FieldPartyDraw.hpp"
#include "ov004/fld/FieldPlayerDoku.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"
#include "ov004/fld/FieldPlayerUtility.hpp"
#include "ov004/fld/FieldStage.hpp"
#include "ov004/fld/FieldSystem.hpp"
#include "ov004/fld/FieldVehicleManager.hpp"

#pragma thumb on

fld::FieldActionBed::FieldActionBed()
{
    bedHeight_ = 6;
    partyHeight_ = 12;
}

void fld::FieldActionBed::setupAction()
{
    vehicle_ = FieldVehicleManager::getSingleton()->getVehicle(0x3b0);
    state_ = BED_START;
    if (g_FieldPlayerInfo.isDefaultAction() == true) {
        state_ = BED_MOVE;
        partyDraw_->setDrawPartyOne();
        partyDraw_->height_ = partyHeight_;
        vehicle_->drawHeight_ = bedHeight_;
        vehicle_->setRideVehicle(true);
        partyDraw_->partyCharacter_[0].setFrame(0);
        partyDraw_->setAnimFlag(0);
        if (cmn::g_cmnPartyInfo.rideOnType_ != 4) {
            SoundManager::fieldPlay(0xd);
        }
    } else {
        isActionEnd_ = 0;
        padInput_ = 1;
        state_ = BED_START;
        party_->LRreset_ = 1;
        dss::Fix32Vector3 target = vehicle_->getPosition();
        cmn::gMoveToTarget.setAction(position_, target, g_FieldPlayerInfo.getSpeed(), 1, 0, 1);
        if (cmn::g_cmnPartyInfo.rideOnType_ != 4) {
            SoundManager::stopBgm(0x14);
        }
    }
    FieldCollMapManager::getSingleton()->setupMoveCollMap(6, g_Global.getFieldType());
    FieldPlayerDoku::getSingleton().resetMemberColor();
    FieldPlayerDoku::getSingleton().clear();
    FieldPlayerDoku::getSingleton().clearMove();
    cmn::g_cmnPartyInfo.menuAction_ = 0;
    cmn::g_cmnPartyInfo.rideOnType_ = 4;
    g_FieldPlayerInfo.rideType_ = 5;
    g_FieldPlayerInfo.getBedR();
    g_FieldPlayerInfo.getBedHeight();
}

void fld::FieldActionBed::endAction()
{
    cmn::g_BasicMapLink.moveLink_ = 1;
    g_FieldPlayerInfo.vehicleSearchLock_ = 1;
    g_FieldPlayerInfo.getOnShipLock_ = 1;
    cmn::g_cmnPartyInfo.rideOnType_ = 0;
    if (vehicle_->rideVehicle_ == 1) {
        vehicle_->setRideVehicle(false);
    }
}

void fld::FieldActionBed::execute()
{
    switch (state_) {
    case BED_START:
        cmn::g_BasicMapLink.moveLink_ = 1;
        cmn::gMoveToTarget.execute();
        if (cmn::gMoveToTarget.update() == true) {
            partyDraw_->setDrawPartyOne();
            vehicle_->setRideVehicle(true);
            state_ = BED_RISE_UP;
            counter_ = 0;
            partyDraw_->partyCharacter_[0].setFrame(0);
            partyDraw_->setAnimFlag(0);
            SoundManager::fieldPlay(0xd);
        }
        break;
    case BED_RISE_UP:
        vehicle_->drawHeight_ = bedHeight_ * counter_ / 8;
        partyDraw_->height_ = partyHeight_ * counter_ / 8;
        if (counter_ > 8) {
            FieldStage::getSingleton()->fieldData.pause_ = 0;
            cmn::CommonParticleEmitter::getSingleton()->stop_ = 0;
            state_ = BED_MOVE;
            padInput_ = 0;
        }
        counter_++;
        break;
    case BED_MOVE:
        if (cmn::g_cmnPartyInfo.menuAction_ == 0x16) {
            state_ = BED_GET_DOWN;
            counter_ = 8;
            padInput_ = 1;
            cmn::g_cmnPartyInfo.menuAction_ = 0;
            SoundManager::stopBgm(0x14);
            break;
        }
        bedMove();
        vehicle_->setPosition(position_);
        vehicle_->setDirection(dirIdx_);
        break;
    case BED_GET_DOWN:
        vehicle_->drawHeight_ = bedHeight_ * counter_ / 8;
        partyDraw_->height_ = partyHeight_ * counter_ / 8;
        if (counter_ <= 0) {
            partyDraw_->resetDrawCount();
            party_->setAllPlayerAtFirst();
            partyDraw_->setAnimFlag(1);
            state_ = BED_GET_OFF;
        }
        counter_--;
        break;
    case BED_GET_OFF:
        vehicle_->drawHeight_ = 0;
        partyDraw_->height_ = 0;
        isActionEnd_ = 1;
        padInput_ = 0;
        nextActionType_ = 0;
        cmn::g_cmnPartyInfo.rideOnType_ = 0;
        SoundManager::fieldPlay(FieldSystem::getFloorBgmIndex());
        break;
    }
}

void fld::FieldActionBed::bedMove()
{
    move_ = 0;
    dss::Fix32Vector3 prev = position_;
    moveNormal(g_FieldPlayerInfo.getCarpetSpeed(), g_FieldPlayerInfo.getCarpetXSpeed(), g_FieldPlayerInfo.getCarpetYSpeed());
    FieldCollMapManager::getSingleton()->stageColl(6, positionN_, prev, g_FieldPlayerInfo.getBedR(), true);
    dss::Fix32Vector3 vec = positionN_ - prev;
    if (prev != positionN_) {
        dirIdx_ = FieldActionCalculate::getDir8ByVector3(vec);
        collSE_ = 1;
    } else if (move_ == 1 && collSE_ == 1) {
        SoundManager::playSe(0x133, 0);
        collSE_ = 0;
    }
    position_ = positionN_;
}

bool fld::FieldActionBed::isGetOff()
{
    return g_FieldPlayerUtility.isBedGetOff();
}

int fld::FieldActionBed::search()
{
    return 0;
}

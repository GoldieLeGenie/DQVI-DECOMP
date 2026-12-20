#include "ov004/fld/FieldAction.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyMoveAction.hpp"
#include "main/sound/SoundManager.hpp"
#include "ov004/fld/FieldParty.hpp"
#include "ov004/fld/FieldPartyDraw.hpp"
#include "ov004/fld/FieldPlayerDoku.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"
#include "ov004/fld/FieldSystem.hpp"
#include "main/global/Global.hpp"
#include "ov004/fld/FieldCollMapManager.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldPlayerUtility.hpp"
#include "ov004/fld/FieldVehicleManager.hpp"

#pragma thumb on

void fld::FieldActionCarpet::setupAction()
{
    vehicle_ = FieldVehicleManager::getSingleton()->getCarpet();
    isActionEnd_ = 0;
    counter_ = 0;
    offset_.set(0, 0, 0);
    dss::Fix32 carpetHeight = g_FieldPlayerInfo.getCarpetHeight();
    offset_.vy -= carpetHeight;
    state_ = CARPET_START;
    padInput_ = 1;
    g_FieldPlayerInfo.rideType_ = 4;
    cmn::g_cmnPartyInfo.menuAction_ = 0;
    cmn::g_cmnPartyInfo.rideOnType_ = 3;
    party_->LRreset_ = 1;
    party_->moveAllPlayerToFirst();
    FieldPlayerDoku::getSingleton().resetMemberColor();
    FieldPlayerDoku::getSingleton().clear();
    FieldPlayerDoku::getSingleton().clearMove();
    vehicle_->setDisplay(1);
    vehicle_->setPosition(position_);
    vehicle_->setDirection(dirIdx_);
    FieldCollMapManager::getSingleton()->setupMoveCollMap(6, g_Global.getFieldType());
    SoundManager::stopBgm(0x14);
    dss::Fix32 r = g_FieldPlayerInfo.getCarpetR();
    dss::Fix32 height = g_FieldPlayerInfo.getCarpetHeight();
}

void fld::FieldActionCarpet::endAction()
{
    cmn::g_BasicMapLink.moveLink_ = 1;
    g_FieldPlayerInfo.vehicleSearchLock_ = 1;
    g_FieldPlayerInfo.getOnShipLock_ = 1;
    cmn::g_cmnPartyInfo.rideOnType_ = 0;
    if (vehicle_->rideVehicle_ == 1) {
        vehicle_->setRideVehicle(false);
    }
}

void fld::FieldActionCarpet::execute()
{
    switch (state_) {
    case CARPET_MOVE:
        if (cmn::g_cmnPartyInfo.menuAction_ == 0x16) {
            padInput_ = 1;
            state_ = CARPET_GET_DOWN;
            counter_ = 0;
            SoundManager::stopBgm(0x14);
            cmn::g_cmnPartyInfo.menuAction_ = 0;
            break;
        }
        carpetMove();
        vehicle_->setPosition(position_);
        vehicle_->setDirection(dirIdx_);
        break;
    case CARPET_START:
        vehicle_->setPosition(position_);
        vehicle_->setDirection(dirIdx_);
        if (cmn::PartyMoveAction::state_ == cmn::PartyMoveAction::MOVE_TO_FIRST) {
            break;
        }
        state_ = CARPET_RISE_UP;
        counter_ = 0;
        partyDraw_->setDrawPartyOne();
        partyDraw_->partyCharacter_[0].setShadowFlag(0);
        partyDraw_->setAnimFlag(0);
        partyDraw_->partyCharacter_[0].setFrame(0);
        SoundManager::fieldPlay(0xD);
        break;
    case CARPET_RISE_UP:
        vehicle_->drawHeight_ = carpetHeight_ * counter_ / 8;
        partyDraw_->height_ = partyHeight_ * counter_ / 8;
        counter_++;
        if (counter_ >= 8) {
            state_ = CARPET_RISE_UP_END;
            counter_ = 0;
        }
        break;
    case CARPET_RISE_UP_END:
        padInput_ = 0;
        state_ = CARPET_MOVE;
        vehicle_->setRideVehicle(true);
        break;
    case CARPET_GET_DOWN: {
        vehicle_->drawHeight_ = carpetHeight_ - carpetHeight_ * counter_ / 8;
        int height = partyHeight_ - partyHeight_ * counter_ / 8;
        FieldPlayerManager::getSingleton().getPartyDraw().height_ = height;
        counter_++;
        if (counter_ >= 8) {
            state_ = CARPET_GET_DOWN_END;
            counter_ = 0;
        }
        break;
    }
    case CARPET_GET_DOWN_END:
        partyDraw_->partyCharacter_[0].setShadowFlag(1);
        partyDraw_->setAnimFlag(1);
        vehicle_->setDisplay(0);
        state_ = CARPET_GET_OFF;
        counter_ = 0;
        break;
    case CARPET_GET_OFF:
        if (counter_ > 10) {
            isActionEnd_ = 1;
            nextActionType_ = 0;
            padInput_ = 0;
            party_->setAllPlayerAtFirst();
            party_->LRreset_ = 0;
            partyDraw_->resetDrawCount();
            SoundManager::fieldPlay(FieldSystem::getFloorBgmIndex());
        }
        counter_++;
        break;
    }
}

void fld::FieldActionCarpet::carpetMove()
{
    move_ = 0;
    dss::Fix32Vector3 prev = position_;
    moveNormal(g_FieldPlayerInfo.getCarpetSpeed(), g_FieldPlayerInfo.getCarpetXSpeed(), g_FieldPlayerInfo.getCarpetYSpeed());
    positionN_ += offset_;
    prev += offset_;
    FieldCollMapManager::getSingleton()->stageColl(6, positionN_, prev, g_FieldPlayerInfo.getCarpetR(), true);
    positionN_ -= offset_;
    prev -= offset_;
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

bool fld::FieldActionCarpet::isGetOn()
{
    return g_FieldPlayerUtility.isCarpetGetOn();
}

bool fld::FieldActionCarpet::isGetOff()
{
    return g_FieldPlayerUtility.isCarpetGetOff();
}

int fld::FieldActionCarpet::search()
{
    return 0;
}

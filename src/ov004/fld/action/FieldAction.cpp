#include "ov004/fld/FieldAction.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonActionMoveToTarget.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/StageAttribute.hpp"
#include "ov004/fld/FieldEffect.hpp"
#include "ov004/fld/FieldParty.hpp"
#include "ov004/fld/FieldPartyDraw.hpp"
#include "ov004/fld/FieldPlayerDoku.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"
#include "ov004/fld/FieldSystem.hpp"
#include "main/global/Global.hpp"
#include "main/cmn/CommonParticleEmitter.hpp"
#include "main/status/GameFlag.hpp"
#include "ov004/fld/FieldActionCalculate.hpp"
#include "ov004/fld/FieldCollMapManager.hpp"
#include "ov004/fld/FieldStage.hpp"
#include "ov004/fld/FieldSymbolManager.hpp"
#include "ov004/fld/FieldVehicleManager.hpp"

#pragma thumb on

const dss::Fix32 fld::FieldActionRura::ruraDownHeight(0x64000);
const dss::Fix32 fld::FieldActionRura::ruraUpHeight(0xC8000);
const dss::Fix32 fld::FieldActionRura::ruraDownOffset(0x7000);
const dss::Fix32 fld::FieldActionRura::downSpeed(0x3000);
const dss::Fix32 fld::FieldActionRura::upSpeed(0x4000);

int fld::FieldActionBase::collSE_;

void fld::FieldActionRura::setupAction()
{
    effectPos_.set(0, 0, 0);
    isActionEnd_ = 0;
    padInput_ = 1;
    effect_ = 0;
    count_ = 0;
    dss::Fix32Vector3 target;
    switch (cmn::g_cmnPartyInfo.menuAction_) {
    case RURA_UP: {
        mode_ = 0;
        target = position_;
        target.vy -= ruraUpHeight;
        short dir = dirIdx_;
        cmn::gMoveToTarget.setAction(position_, target, upSpeed, 1, 0, 0);
        dirIdx_ = dir;
        FieldSystem::getSingleton()->setLookAtPos(position_);
        party_->LRreset_ = 1;
        partyDraw_->ruraPos_ = position_;
        SoundManager::playSe(0x23B, 0);
        if (cmn::g_cmnPartyInfo.rideOnType_ != 2) {
            if (g_VramTransferManager.texVramFree_ >= 0x1000) {
                effect_ = 1;
            } else {
                effect_ = 0;
            }
        }
        break;
    }
    case RURA_DOWN:
        mode_ = 1;
        target = position_;
        target.vy += ruraDownOffset;
        position_.vy -= ruraDownHeight;
        cmn::gMoveToTarget.setAction(position_, target, downSpeed, 1, 0, 1);
        dirIdx_ = 4;
        party_->setAllPlayerAtFirst();
        party_->setBashaArray(false);
        partyDraw_->ruraPos_ = target;
        partyDraw_->setShadowFlagAll(0);
        FieldSystem::getSingleton()->setLookAtPos(target);
        break;
    }
    partyDraw_->drawNone_ = 1;
    FieldPlayerDoku::getSingleton().resetMemberColor();
    FieldPlayerDoku::getSingleton().clear();
    FieldPlayerDoku::getSingleton().clearMove();
    cmn::g_BasicMapLink.moveLink_ = 1;
    cmn::g_cmnPartyInfo.menuAction_ = 0;
    g_FieldPlayerInfo.setDefaultAction(false);
    FieldSystem::getSingleton()->cameraLock_ = 1;
}

void fld::FieldActionRura::execute()
{
    switch (mode_) {
    case 1:
        cmn::gMoveToTarget.execute();
        if (position_ == cmn::gMoveToTarget.target_) {
            partyDraw_->partyCharacter_[0].setShadowFlag(1);
        }
        if (cmn::gMoveToTarget.update() == 1) {
            mode_ = 2;
            count_ = 0;
        }
        break;
    case 0: {
        cmn::gMoveToTarget.execute();
        int count = partyDraw_->countReal_;
        for (int i = 0; i < count; i++) {
            dss::Fix32 len = (cmn::gMoveToTarget.moveVec_ * 2).lengthsq();
            if (len > (cmn::gMoveToTarget.startPos_ - party_->getMemberPos(i)).lengthsq()) {
                partyDraw_->partyCharacter_[i].setShadowFlag(0);
            }
        }
        if (effect_ != 0) {
            if (effectPos_.vy.value % 0x18000 == 0) {
                FieldEffectManager::getSingleton().setup(0x392, effectPos_);
            }
            effectPos_.vy.value -= 0x2000;
        }
        if (cmn::gMoveToTarget.update() == 0) {
            cmn::g_cmnPartyInfo.menuAction_ = 3;
            cmn::g_BasicMapLink.setRuraLink();
            cmn::g_cmnPartyInfo.rideOnType_ = 0;
            padInput_ = 0;
        }
        break;
    }
    case 2:
        if (count_ == 10) {
            party_->setBashaArray(status::g_StageAttribute.isCarriageEnable());
            party_->setAllMemberPos(position_, dirIdx_);
            partyDraw_->setShadowFlagAll(1);
            partyDraw_->drawNone_ = 0;
            FieldSystem::getSingleton()->cameraLock_ = 0;
            padInput_ = 0;
            isActionEnd_ = 1;
            nextActionType_ = 0;
        }
        count_++;
        break;
    }
    cmn::g_BasicMapLink.moveLink_ = 1;
}

int fld::FieldActionRura::search()
{
    return 0;
}

void fld::FieldActionShip::setupAction()
{
    isActionEnd_ = 0;
    getOffCount_ = 0;
    prevRemote_ = 0;
    bgm_ = 0xE;
    dss::Fix32 collR = g_FieldPlayerInfo.getShipR();
    dss::Fix32 height = g_FieldPlayerInfo.getShipHeight();
    if (cmn::g_cmnPartyInfo.menuAction_ == 0x1B) {
        vehicle_ = FieldVehicleManager::getSingleton()->getVehicleBF4();
        dss::Fix32 shipHeight = g_FieldPlayerInfo.getShipHeight();
        height_ = shipHeight;
        g_FieldPlayerInfo.rideType_ = 1;
        FieldCollMapManager::getSingleton()->setupMoveCollMap(2, g_Global.getFieldType());
        dss::Fix32 collR2 = g_FieldPlayerInfo.getShipR();
        dss::Fix32 height2 = g_FieldPlayerInfo.getShipHeight();
    } else {
        switch (g_Global.getFieldType()) {
        case 0: {
            vehicle_ = FieldVehicleManager::getSingleton()->getVehicle2C4();
            dss::Fix32 shipHeight = g_FieldPlayerInfo.getIslandHeight();
        height_ = shipHeight;
            g_FieldPlayerInfo.rideType_ = 2;
            FieldCollMapManager::getSingleton()->setupMoveCollMap(3, g_Global.getFieldType());
            dss::Fix32 collR2 = g_FieldPlayerInfo.getIslandR();
            dss::Fix32 height2 = g_FieldPlayerInfo.getIslandHeight();
            vehicleParam_ = 0xB;
            break;
        }
        case 1: {
            vehicle_ = FieldVehicleManager::getSingleton()->getShip();
            dss::Fix32 shipHeight = g_FieldPlayerInfo.getShipHeight();
        height_ = shipHeight;
            g_FieldPlayerInfo.rideType_ = 1;
            FieldCollMapManager::getSingleton()->setupMoveCollMap(2, g_Global.getFieldType());
            dss::Fix32 collR2 = g_FieldPlayerInfo.getShipR();
            dss::Fix32 height2 = g_FieldPlayerInfo.getShipHeight();
            vehicleParam_ = 7;
            break;
        }
        case 2: {
            vehicle_ = FieldVehicleManager::getSingleton()->getVehicle578();
            dss::Fix32 shipHeight = g_FieldPlayerInfo.getBubbleHeight();
        height_ = shipHeight;
            g_FieldPlayerInfo.rideType_ = 3;
            FieldCollMapManager::getSingleton()->setupMoveCollMap(5, g_Global.getFieldType());
            dss::Fix32 collR2 = g_FieldPlayerInfo.getBubbleR();
            dss::Fix32 height2 = g_FieldPlayerInfo.getBubbleHeight();
            break;
        }
        default:
            vehicle_ = FieldVehicleManager::getSingleton()->getShip();
            dss::Fix32 shipHeight = g_FieldPlayerInfo.getShipHeight();
        height_ = shipHeight;
            g_FieldPlayerInfo.rideType_ = 1;
            FieldCollMapManager::getSingleton()->setupMoveCollMap(2, g_Global.getFieldType());
            break;
        }
    }
    if (g_FieldPlayerInfo.isDefaultAction() == true) {
        state_ = SHIP_MOVE;
        vehicle_->setRideVehicle(true);
        partyDraw_->setDrawNone();
        setShipPosition();
    } else {
        state_ = SHIP_GET_ON;
        padInput_ = 1;
        dss::Fix32Vector3 target = vehicle_->getPosition();
        party_->LRreset_ = 1;
        cmn::gMoveToTarget.setAction(position_, target, g_FieldPlayerInfo.getSpeed(), 1, 0, 3);
        dss::Fix32Vector3 vec = target - position_;
        dirIdx_ = FieldActionCalculate::getDir8ByVector3(vec);
        SoundManager::stopBgm(0);
        if (g_AreaFlag.check(0xF1) == true && g_Global.getFieldType() == 1) {
            g_AreaFlag.set(0x1EF);
        }
    }
    g_FieldPlayerInfo.setDefaultAction(false);
    g_FieldPlayerInfo.getOffShip_ = 0;
    cmn::g_cmnPartyInfo.rideOnType_ = 2;
    FieldPlayerDoku::getSingleton().resetMemberColor();
    FieldPlayerDoku::getSingleton().clear();
    FieldPlayerDoku::getSingleton().clearMove();
}

void fld::FieldActionShip::endAction()
{
    cmn::g_BasicMapLink.moveLink_ = 1;
    g_FieldPlayerInfo.vehicleSearchLock_ = 1;
}

void fld::FieldActionShip::execute()
{
    switch (state_) {
    case SHIP_GET_ON:
        cmn::gMoveToTarget.execute();
        if (cmn::gMoveToTarget.update() == 3) {
            padInput_ = 0;
            partyDraw_->setDrawNone();
            state_ = SHIP_MOVE;
            FieldStage::getSingleton()->fieldData.pause_ = 0;
            cmn::CommonParticleEmitter::getSingleton()->stop_ = 0;
            SoundManager::playBgm(bgm_, 0);
            vehicle_->setRideVehicle(true);
        }
        cmn::g_BasicMapLink.moveLink_ = 1;
        break;
    case SHIP_GET_OFF:
        cmn::gMoveToTarget.execute();
        if (cmn::gMoveToTarget.update() == 0) {
            padInput_ = 0;
            isActionEnd_ = 1;
            nextActionType_ = 0;
            party_->setBashaArray(true);
            FieldStage::getSingleton()->fieldData.pause_ = 0;
            cmn::CommonParticleEmitter::getSingleton()->stop_ = 0;
            cmn::g_cmnPartyInfo.rideOnType_ = 0;
            SoundManager::fieldPlay(FieldSystem::getFloorBgmIndex());
        }
        cmn::g_BasicMapLink.moveLink_ = 1;
        break;
    case SHIP_MOVE:
        shipMove();
        if (isGetOff() == true) {
            dss::Fix32Vector3 vec = getOffPos_ - position_;
            vec.vz = 0L;
            dirIdx_ = FieldActionCalculate::getDir8ByVector3(vec);
            cmn::gMoveToTarget.setAction(position_, getOffPos_, g_FieldPlayerInfo.getSpeed(), 1, 0, 0);
            padInput_ = 1;
            state_ = SHIP_GET_OFF;
            FieldStage::getSingleton()->fieldData.pause_ = 1;
            cmn::CommonParticleEmitter::getSingleton()->stop_ = 1;
            SoundManager::stopBgm(bgm_);
            partyDraw_->resetDrawCount();
            party_->setAllPlayerAtFirst();
            party_->setBashaArray(false);
            vehicle_->setRideVehicle(false);
            g_FieldPlayerInfo.getOffShip_ = 1;
        }
        prevRemote_ = remote_;
        break;
    }
}

void fld::FieldActionShip::shipMove()
{
    moveNormal(g_FieldPlayerInfo.getSpeed(), g_FieldPlayerInfo.getXSpeed(), g_FieldPlayerInfo.getYSpeed());
    positionN_.vy -= height_;
    position_.vy -= height_;
    switch (g_Global.getFieldType()) {
    case 0:
        FieldCollMapManager::getSingleton()->stageColl(3, positionN_, position_, g_FieldPlayerInfo.getIslandR(), false);
        break;
    case 1:
        FieldCollMapManager::getSingleton()->stageColl(2, positionN_, position_, g_FieldPlayerInfo.getShipR(), false);
        break;
    case 2:
        FieldCollMapManager::getSingleton()->stageColl(5, positionN_, position_, g_FieldPlayerInfo.getBubbleR(), false);
        break;
    }
    int attr = FieldStage::getSingleton()->getAttr(positionN_.vx.value / 0x10000, positionN_.vy.value / 0x10000);
    FieldPlayerDoku::getSingleton().setBlockAttr(attr);
    FieldPlayerDoku::getSingleton().setWalkInfo(position_, positionN_);
    positionN_.vy += height_;
    position_.vy += height_;
    position_ = positionN_;
    setShipPosition();
}

bool fld::FieldActionShip::isGetOff()
{
    if (g_Global.getFieldType() == 2) {
        return false;
    }
    if (dirIdx_ % 2 != 0) {
        getOffCount_ = 0;
        return false;
    }
    const dss::Fix32& r = getCollR();
    dss::Fix32Vector3 pos = positionN_ + getMoveVec(r);
    bool enable = false;
    if (FieldCollMapManager::getSingleton()->isEnable(1, g_Global.getFieldType(), pos, g_FieldPlayerInfo.getWalkR()) == true) {
        enable = true;
    }
    if (enable == false) {
        if (dirIdx_ == 6 || dirIdx_ == 2) {
            pos.vy -= height_;
        }
    }
    if (enable == false) {
        dss::Fix32Vector3 side = FieldActionCalculate::getVector3ByDir8(FieldActionCalculate::getDir8RotIdx(dirIdx_, -2));
        dss::Fix32Vector3 sidePos = pos + side * g_FieldPlayerInfo.getWalkR();
        if (FieldCollMapManager::getSingleton()->isEnable(1, g_Global.getFieldType(), sidePos, g_FieldPlayerInfo.getWalkR()) == true) {
            pos = sidePos;
            enable = true;
        }
    }
    if (enable == false) {
        dss::Fix32Vector3 side = FieldActionCalculate::getVector3ByDir8(FieldActionCalculate::getDir8RotIdx(dirIdx_, 2));
        dss::Fix32Vector3 sidePos = pos + side * g_FieldPlayerInfo.getWalkR();
        if (FieldCollMapManager::getSingleton()->isEnable(1, g_Global.getFieldType(), sidePos, g_FieldPlayerInfo.getWalkR()) == true) {
            pos = sidePos;
            enable = true;
        }
    }
    if (enable == true) {
        if (dirInput_ == 0 || remote_ != prevRemote_) {
            getOffCount_ = 0;
        } else {
            getOffCount_++;
        }
        if (getOffCount_ <= 20) {
            return false;
        }
        getOffPos_ = pos;
        return true;
    }
    getOffCount_ = 0;
    return false;
}

void fld::FieldActionShip::setShipPosition()
{
    dss::Fix32Vector3 pos = position_;
    vehicle_->setPosition(pos);
    vehicle_->setDirection(dirIdx_);
}

dss::Fix32 fld::FieldActionShip::getCollR()
{
    switch (g_Global.getFieldType()) {
    case 0:
        return g_FieldPlayerInfo.getIslandR();
    case 1:
        return g_FieldPlayerInfo.getShipR();
    case 2:
        return g_FieldPlayerInfo.getBubbleR();
    }
    return g_FieldPlayerInfo.getIslandR();
}

dss::Fix32Vector3 fld::FieldActionShip::getMoveVec(dss::Fix32 r)
{
    dss::Fix32Vector3 vec = FieldActionCalculate::getVector3ByDir8(dirIdx_);
    switch (dirIdx_) {
    case 0:
        return vec * (g_FieldPlayerInfo.getWalkR() + r + height_ + 1);
    case 4:
        return vec * (g_FieldPlayerInfo.getWalkR() + r - height_ + 1);
    case 2:
    case 6:
        return vec * (g_FieldPlayerInfo.getWalkR() + r + 1);
    }
    return vec * (g_FieldPlayerInfo.getWalkR() + r + height_ + 1);
}

int fld::FieldActionShip::search()
{
    return 0;
}

void fld::FieldActionWalk::setupAction()
{
    isActionEnd_ = 0;
    g_FieldPlayerInfo.rideType_ = 0;
    cmn::g_cmnPartyInfo.rideOnType_ = 0;
    g_FieldPlayerInfo.vehicleSearchLock_ = 1;
    g_FieldPlayerInfo.getOnShipLock_ = 1;
    FieldCollMapManager::getSingleton()->setupMoveCollMap(1, g_Global.getFieldType());
    dss::Fix32 r = g_FieldPlayerInfo.getWalkR();
    FieldPlayerDoku::getSingleton().clearMove();
}

void fld::FieldActionWalk::execute()
{
    move_ = 0;
    dss::Fix32Vector3 prev = position_;
    moveNormal(g_FieldPlayerInfo.getSpeed(), g_FieldPlayerInfo.getXSpeed(), g_FieldPlayerInfo.getYSpeed());
    FieldCollMapManager::getSingleton()->stageColl(1, positionN_, prev, g_FieldPlayerInfo.getWalkR(), false);
    if (dirInput_ != 0) {
        g_FieldPlayerInfo.getOnShipLock_ = 0;
    }
    if (prev != positionN_) {
        dss::Fix32Vector3 vec = positionN_ - prev;
        dirIdx_ = FieldActionCalculate::getDir8ByVector3(vec);
        collSE_ = 1;
    } else if (move_ == 1 && collSE_ == 1) {
        SoundManager::playSe(0x133, 0);
        collSE_ = 0;
    }
    int attr = FieldStage::getSingleton()->getAttr(positionN_.vx.value / 0x10000, positionN_.vy.value / 0x10000);
    FieldPlayerDoku::getSingleton().setBlockAttr(attr);
    position_ = positionN_;
    FieldPlayerDoku::getSingleton().setWalkInfo(prev, position_);
}

int fld::FieldActionWalk::search()
{
    bool up;
    dss::Fix32Vector3 pos = position_ + FieldActionCalculate::getVector3ByDir8(dirIdx_) * 16;
    FieldSymbolData* symbol = FieldStage::getSingleton()->fieldData.getSearchSymbolAttach(FieldPlayerInfo::SEARCH_LEFT, FieldPlayerInfo::SEARCH_TOP,
                                                                                           FieldPlayerInfo::SEARCH_RIGHT, FieldPlayerInfo::SEARCH_BOTTOM, pos);
    if (symbol == 0) {
        return 0;
    }
    if (symbol->type_ != 0xB) {
        return 0;
    }
    if (symbol->uid_ != -1) {
        up = false;
        if (position_.vy < pos.vy) {
            up = true;
        }
        if (FieldSymbolManager::getSingleton().checkSymbol(symbol->uid_, up) == true) {
            return 1;
        }
    }
    return 0;
}

fld::FieldActionCarpet::FieldActionCarpet()
{
    partyHeight_ = 8;
    carpetHeight_ = 8;
}


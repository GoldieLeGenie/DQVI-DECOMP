#include "ov004/fld/FieldAction.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"
#include "ov004/fld/FieldVehicleManager.hpp"

#pragma thumb on

void fld::FieldActionGoToDown::setupAction()
{
    isActionEnd_ = 0;
    end_ = 0;
    padInput_ = 1;
    counter_ = 0;
    FieldVehicleManager::getSingleton()->getVehicle578()->setRideVehicle(true);
    cmn::g_cmnPartyInfo.rideOnType_ = 2;
}

void fld::FieldActionGoToDown::endAction()
{
    FieldVehicleManager::getSingleton()->getVehicle578()->setRideVehicle(false);
}

void fld::FieldActionGoToDown::execute()
{
    if (end_ != 1) {
        if (isAnimEnd() == true) {
            end_ = 1;
            cmn::g_BasicMapLink.setDirectFieldPosition(1, position_, dirIdx_);
            cmn::g_cmnPartyInfo.keepRideOn_ = 1;
        } else {
            FieldVehicleBase* vehicle = FieldVehicleManager::getSingleton()->getVehicle578();
            dss::Fix32Vector3 pos = vehicle->getPosition();
            dss::Fix32 speed = g_FieldPlayerInfo.getSpeed() * cmn::CommonCalculate::getCosValueBy15(counter_ + 0xb4, 0xf0);
            speed.value = dss::clamp<int>(0, speed.value, g_FieldPlayerInfo.getSpeed().value);
            pos.vy -= speed;
            vehicle->setPosition(pos);
        }
    }
    counter_++;
}

bool fld::FieldActionGoToDown::isAnimEnd()
{
    if (counter_ > 60) {
        return true;
    }
    return false;
}

#include "ov004/fld/FieldVehicleManager.hpp"

#pragma thumb on

fld::FieldVehicleBase::FieldVehicleBase()
{
}

fld::FieldVehicleBase::~FieldVehicleBase()
{
}

void fld::FieldVehicleBase::setup()
{
    VehicleBase::setup();
    setDirection(getDirection());
    setDepth(4);
    rideVehicle_ = 0;
    drawHeight_ = 0;
}

void fld::FieldVehicleBase::cleanup()
{
    VehicleBase::cleanup();
}

void fld::FieldVehicleBase::setRideVehicle(bool flag)
{
    rideVehicle_ = flag;
    if (flag) {
        setDepth(5);
    } else {
        setDepth(4);
    }
}

void fld::FieldVehicleBase::setCameraHeight(int height)
{
}

void fld::FieldVehicleBase::setShadowAlpha(unsigned char alpha)
{
}

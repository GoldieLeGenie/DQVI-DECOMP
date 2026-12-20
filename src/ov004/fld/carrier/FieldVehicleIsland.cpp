#include "ov004/fld/FieldVehicleManager.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

fld::FieldVehicleIsland::FieldVehicleIsland()
{
    setInstance(3);
}

fld::FieldVehicleIsland::~FieldVehicleIsland()
{
}

void fld::FieldVehicleIsland::setup()
{
    sprite_.setup(0x133, 0, 0);
    FieldVehicleBase::setup();
    sprite_.setAnimFlag(0);
    sprite_.setShadowFlag(0);
}

void fld::FieldVehicleIsland::cleanup()
{
    FieldVehicleBase::cleanup();
    sprite_.cleanup();
}

void fld::FieldVehicleIsland::draw()
{
    dss::Vector2<int> pos = FieldStage::getSingleton()->calcDrawPosition(getPosition());
    sprite_.setPosition(pos.vx, pos.vy);
    if (FieldStage::getSingleton()->fieldData.flat_ != 0) {
        sprite_.draw();
    } else {
        sprite_.drawFlat();
    }
}

void fld::FieldVehicleIsland::setDirection(unsigned short dir)
{
    VehicleBase::setDirection(dir);
    sprite_.setDirection(dir);
}

void fld::FieldVehicleIsland::setDisplay(int flag)
{
    sprite_.setDisplayEnable(flag);
}

int fld::FieldVehicleIsland::isDisplay()
{
    return sprite_.isDisplayEnable();
}

void fld::FieldVehicleIsland::setDepth(int depth)
{
    sprite_.depth_ = depth;
}

void fld::FieldVehicleIsland::setRideVehicle(bool flag)
{
    FieldVehicleBase::setRideVehicle(flag);
    if (rideVehicle_ != 0) {
        sprite_.setAnimFlag(1);
    } else {
        sprite_.setAnimFlag(0);
    }
}

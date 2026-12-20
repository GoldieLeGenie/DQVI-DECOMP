#include "ov004/fld/FieldVehicleManager.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

fld::FieldVehicleBed::FieldVehicleBed()
{
    setInstance(4);
}

fld::FieldVehicleBed::~FieldVehicleBed()
{
}

void fld::FieldVehicleBed::setup()
{
    sprite_.setup(0x135, 3, 3);
    shadow_.setup(0x136, 3, 3);
    FieldVehicleBase::setup();
    sprite_.setPingPong(0);
    sprite_.setAnimFlag(0);
    sprite_.setShadowFlag(0);
    shadow_.setPingPong(0);
    shadow_.setAlpha(0x10);
    shadow_.setShadowFlag(0);
    shadow_.setPolygonID(0x1f);
}

void fld::FieldVehicleBed::cleanup()
{
    FieldVehicleBase::cleanup();
    sprite_.cleanup();
    shadow_.cleanup();
}

void fld::FieldVehicleBed::draw()
{
    dss::Fix32Vector3 pos = getPosition();
    pos.vy.value += 0x8000;
    dss::Vector2<int> draw = FieldStage::getSingleton()->calcDrawPosition(pos);
    sprite_.setPosition(draw.vx, draw.vy - drawHeight_);
    shadow_.setPosition(draw.vx, draw.vy);
    if (rideVehicle_ != 0) {
        sprite_.draw();
        shadow_.draw();
        return;
    }
    if (FieldStage::getSingleton()->fieldData.flat_ != 0) {
        sprite_.draw();
    } else {
        sprite_.drawFlat();
    }
}

void fld::FieldVehicleBed::setDirection(unsigned short dir)
{
    VehicleBase::setDirection(dir);
    sprite_.setDirection(dir);
    shadow_.setDirection(dir);
}

void fld::FieldVehicleBed::setDisplay(int flag)
{
    sprite_.setDisplayEnable(flag);
    shadow_.setDisplayEnable(flag);
}

int fld::FieldVehicleBed::isDisplay()
{
    return sprite_.isDisplayEnable();
}

void fld::FieldVehicleBed::setDepth(int depth)
{
    sprite_.depth_ = depth;
    shadow_.depth_ = depth - 1;
}

void fld::FieldVehicleBed::setRideVehicle(bool flag)
{
    FieldVehicleBase::setRideVehicle(flag);
    if (rideVehicle_ != 0) {
        sprite_.setAnimFlag(2);
    } else {
        sprite_.setAnimFlag(0);
    }
}

#include "ov004/fld/FieldVehicleManager.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

fld::FieldVehicleBubble::FieldVehicleBubble()
{
    setInstance(5);
}

fld::FieldVehicleBubble::~FieldVehicleBubble()
{
}

void fld::FieldVehicleBubble::setup()
{
    sprite_.setup(0x13a, 0, 0);
    shadow_.setup(0x137, 4, 4);
    FieldVehicleBase::setup();
    sprite_.setAnimFlag(0);
    sprite_.setShadowFlag(0);
    shadow_.setShadowFlag(0);
    shadow_.setPingPong(0);
    shadow_.setPolygonID(0x1f);
    setDisplay(1);
}

void fld::FieldVehicleBubble::cleanup()
{
    FieldVehicleBase::cleanup();
    sprite_.cleanup();
    shadow_.cleanup();
}

void fld::FieldVehicleBubble::draw()
{
    dss::Vector2<int> pos = FieldStage::getSingleton()->calcDrawPosition(getPosition());
    sprite_.setPosition(pos.vx, pos.vy - drawHeight_ + 6);
    if (getDirection() == 2) {
        shadow_.setPosition(pos.vx + 2, pos.vy - drawHeight_ + 9);
    } else if (getDirection() == 6) {
        shadow_.setPosition(pos.vx - 1, pos.vy - drawHeight_ + 9);
    } else {
        shadow_.setPosition(pos.vx, pos.vy - drawHeight_ + 9);
    }
    sprite_.draw();
    shadow_.draw();
}

void fld::FieldVehicleBubble::setDirection(unsigned short dir)
{
    VehicleBase::setDirection(dir);
    sprite_.setDirection(dir);
}

void fld::FieldVehicleBubble::setDisplay(int flag)
{
    sprite_.setDisplayEnable(flag);
    shadow_.setDisplayEnable(flag);
}

int fld::FieldVehicleBubble::isDisplay()
{
    return sprite_.isDisplayEnable();
}

void fld::FieldVehicleBubble::setDepth(int depth)
{
    sprite_.depth_ = depth;
    shadow_.depth_ = depth + 2;
}
